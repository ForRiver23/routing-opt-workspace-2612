
"""Recheck pre-freeze evidence, pairing, compiler hashes and template overlap for the ledger."""
import json,sys,hashlib,datetime,statistics,collections
from pathlib import Path
from analyze import read,audit,save,RESULTS
from link import HOME
from make import baseline,materialize,clocked,probe
from seal import verify,stat
def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def fopen(p):return json.loads(Path(p).read_bytes())
def describe(name):
    if name=="v15":return "v15 packed"
    if name=="frozen":return "v16-B packed"
    return fopen(HOME/"src"/(name+".json"))["recipe"]
def short(q,speed):
    key="geo" if speed else "mean"
    return dict(n=q["n"],clusters=q["clusters"],estimate=q[key],ci95=q[key+"_ci95"],
                wlt=[q[x] for x in ("wins","losses","ties")])
def pairinfo(pair,speed):
    def take(g):return short(pair["groups"][g],speed)
    info=take("all")
    info["tiers"]={k:take(k)["estimate"]for k in ("low","mid","high")if k in pair["groups"]}
    info["suites"]={k:take(k)["estimate"]for k in ("fresh","alternate","original")if k in pair["groups"]}
    if speed:
        info.update(mismatches=len(pair["mismatches"]),no_main=len(pair["no_main"]))
    return info
def verify_all(final=False):
    windows=sorted([path.stem.removesuffix("_stats") for path in RESULTS.glob("*_stats.json")])
    diagnostics=sorted([p.stem.removesuffix("_signals")for p in RESULTS.glob("*_signals.json")])
    prior=set((HOME/"tmp"/"history.txt").read_text().splitlines())
    assert len(prior)>=30000
    panels={}
    issues=[]
    seen=set()
    allcases=collections.Counter()
    executions={}
    known={}
    for label in (windows+diagnostics):
        d=read(label)
        if label=="holdout" and not final:continue
        n=0
        z=audit(d)
        name=d["panel"]
        if name not in panels:
            panel=read(name)
            qty=panel["qty"]
            base=panel["first"]
            assert panel["new"]==49*qty
            assert len(panel["cases"])==49*qty+56*int(base>=350001)
            assert panel["overlap"]==0
            if label=="holdout":assert base>=350001 and qty==4
            else:assert 300001<=base and base+qty-1<350001
            realcases=set()
            for rec in panel["cases"]:
                if rec["suite"]=="original":continue
                key=rec["sha256"]
                assert key not in prior and key not in seen
                seen.add(key)
                allcases[rec["suite"]]+=1
                realcases.add((rec["template"],rec["batch"]))
            assert len(realcases)==qty*49
            panels[name]=dict(start=base,qty=qty,n=len(panel["cases"]),created=panel["finished"],prior_hashes=panel["history"],
                              overlap=panel["overlap"],file_sha256=digest(RESULTS/(name+".json")))
        panel=read(name)
        assert [x["case"] for x in d["rows"]]==panel["cases"]*d["repeats"]
        assert datetime.datetime.fromisoformat(panel["finished"])<=datetime.datetime.fromisoformat(d["started"])
        assert (datetime.datetime.fromisoformat(d["finished"])<=datetime.datetime(2026,12,22,5,45,tzinfo=datetime.timezone.utc))
        for variant,cc in d["meta"].items():
            if variant=="v15":src=HOME.parent/"solver_submit_v15_backup.cpp"
            elif variant=="frozen":src=HOME/"solver_submit.cpp"
            else:src=HOME/"src"/(variant+".cpp")
            if variant not in known:
                assert digest(src)==cc["source_sha"]
                known[variant]=dict(sha256=cc["source_sha"],recipe=describe(variant))
            assert known[variant]["sha256"]==cc["source_sha"]
            assert cc["compiler"]=="g++ (Debian 14.2.0-19) 14.2.0"
            assert cc["command"][0:2]==["taskset","-c"] and int(cc["command"][2]) in range(6)
            assert cc["command"][3:11]=="/usr/bin/g++ -std=c++23 -O2 -Wall -Wextra -Werror -Wpedantic -Wno-psabi".split()
            assert cc["diagnostics"]==""
        by_core=collections.Counter(x["core"] for x in d["rows"])
        assert set(by_core)==set(range(6))
        info=dict(panel=name,n=len(d["rows"]),outputs=len(z),started=d["started"],finished=d["finished"],
                  duration_sec=(datetime.datetime.fromisoformat(d["finished"])-datetime.datetime.fromisoformat(d["started"])).total_seconds(),
                  cores=dict(by_core),order_seed=d["seed"],arms=d["names"],sha256=digest(RESULTS/(label+".json")))
        if label in diagnostics:
            info["mode"]="diagnostic"
        else:
            metrics=read(label+"_stats")
            assert metrics["answers"]==len(z) and metrics["n"]==len(d["rows"])
            mode=metrics["mode"]
            info["mode"]=mode
            speed=mode in ("match","rate")
            if not speed:
                assert d["names"][0]=="v15"
                assert all(not v["stderr"] for v in z.values())
                if any(r["cpu_5"] for r in metrics["resources"].values()):issues.append([label,"CPU exceeded 5 s"])
            info["comparisons"]={k:pairinfo(p,speed) for k,p in metrics["pairs"].items()}
        executions[label]=info
    ordered=dict(sorted(executions.items(),key=lambda kv:kv[1]["started"]))
    times=[(row["started"],row["finished"]) for row in ordered.values()]
    assert all(x[1]<=y[0] for x,y in zip(times,times[1:]))
    totals={mode:sum(x["outputs"]for x in ordered.values()if x["mode"]==mode)for mode in ("match","score","rate","diagnostic")}
    answer=dict(panels=panels,generated=dict(allcases),historical_hashes=len(prior),totals=totals,issues=issues,
                variants=known,batches=ordered)
    if final:
        seal=verify()
        assert seal["at"]<read("finalsets")["started"]<read("holdout")["started"]
        assert read("finalsets")["first"]==seal["seed"]
        assert sorted(x["sha256"] for x in read("finalsets")["cases"] if x["suite"]=="original")==sorted(x["sha256"]for x in fopen(HOME/"tmp"/"original.json"))
        assert read("holdout")["meta"]["frozen"]["source_sha"]==seal["sha256"]
        assert read("holdout")["seed"]==seal["holdout"]["order_seed"]
        assert all(x["finished"]<seal["at"] for k,x in ordered.items() if x["mode"]=="score" and k!="holdout")
        save("ledger",answer)
    print(len(panels),"panels",dict(allcases),len(known),"variants",len(ordered),"batches",totals,issues)
    return answer
def reproduce():
    n=0
    for p in sorted((HOME/"src").glob("*.json")):
        meta=fopen(p)
        assert not meta["packed"]
        s=materialize(meta["recipe"])
        if meta["clock"]:s=clocked(s,meta["clock"])
        if meta["probe"]:s=probe(s)
        assert hashlib.sha256(s.encode("ascii")).hexdigest()==meta["sha256"]==digest(p.with_suffix(".cpp")),p
        n+=1
    print(n,"recipes reproduced exactly")
if __name__=="__main__":
    if "reproduce" in sys.argv:reproduce()
    else:verify_all("final" in sys.argv)
