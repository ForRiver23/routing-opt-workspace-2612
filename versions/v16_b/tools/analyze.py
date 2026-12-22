"""Audit paired records, distribution summaries and stratified template-cluster bootstrap."""
import os
for key in ("OPENBLAS_NUM_THREADS","OMP_NUM_THREADS","MKL_NUM_THREADS"):os.environ[key]="1"
import collections, csv, hashlib, json, math, statistics, sys
import numpy as np
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
RESULTS=ROOT/"results"
REPS=20000
SEED=22911602
def read(file):return json.loads((RESULTS/(file+".json")).read_bytes())
def save(label,obj):
    (RESULTS/(label+".json")).write_bytes((json.dumps(obj,indent=1,ensure_ascii=True)+"\n").encode())
def passes(run):
    return [line.split()[1:] for line in run["stderr"].splitlines() if line.startswith("PASS ")]
def audit(d):
    names=d["names"]
    base=names[0]
    rows=d["rows"]
    n=len(rows)//d["repeats"]
    assert len(rows)==n*d["repeats"]
    orders=collections.Counter()
    score={}
    for i,x in enumerate(rows):
        assert x["index"]==i and x["core"] in range(6)
        details=x["case"]
        assert details==rows[i%n]["case"]
        arm=[z["name"] for z in x["runs"]]
        t=details["template"] if details["suite"]!="original" else "original"
        orders[t,x["core"],tuple(arm)]+=1
        assert sorted(arm)==sorted(names)
        for z in x["runs"]:
            assert z["valid"] and z["core"]==x["core"] and z["cost"]<=z["budget"]
            assert z["sha256"]==hashlib.sha256(z["answer"].encode("ascii")).hexdigest()
            assert 0<=z["points"]<=100 and z["cpu"]>0
            score[i,z["name"]]=z
    if not n%49 or n==252:
        for (t,core,arms),q in orders.items():
            if d["repeats"]*len({x["case"]["name"] for x in rows if x["case"]["template"]==t})%2==0:
                assert q==orders[t,core,arms[::-1]],(t,core,arms,q)
    for key,meta in d["meta"].items():
        assert not meta["diagnostics"] and meta["name"]==key
        if key=="v15":assert meta["source_sha"]=="aea5c859b38d089ce9be65668855bbefff67a8a07ce947751732193ce379d267"
    assert len(set(x["case"]["sha256"] for x in rows))==n
    return score
def group(rows):
    # Group names are suite-qualified. Repeated runs stay with their input.
    domains=collections.defaultdict(lambda:collections.defaultdict(list))
    for row in rows:domains[row["suite"]][row["template"]].append(row["delta"])
    return domains
def summary(rows,ratio=False):
    n=len(rows)
    if not n:return None
    clusters=group(rows)
    summed=np.zeros(REPS)
    sizes=np.zeros(REPS)
    rng=np.random.default_rng(SEED)
    for suite,block in sorted(clusters.items()):
        by_t=[block[t] for t in sorted(block)]
        k=len(by_t)
        totals=np.array([sum(a) for a in by_t],dtype=float)
        counts=np.array([len(a) for a in by_t],dtype=int)
        index=rng.integers(k,size=(REPS,k),dtype=np.int32)
        summed+=totals[index].sum(axis=1)
        sizes+=counts[index].sum(axis=1)
    val=[v["delta"] for v in rows]
    net=math.fsum(val)
    mu=net/n
    interval=np.quantile(summed/sizes,[.025,.975]).tolist()
    w=sum(d>1e-10 for d in val)
    l=sum(d< -1e-10 for d in val)
    result=dict(n=n,clusters=sum(len(d) for d in clusters.values()),wins=w,losses=l,ties=n-w-l,
                mean=mu,mean_ci95=interval,net=net,net_ci95=[v*n for v in interval],
                median=statistics.median(val),base_mean=statistics.mean(r["base"] for r in rows),
                test_mean=statistics.mean(r["test"] for r in rows))
    if ratio:
        result.update(geo=math.exp(mu),geo_ci95=list(map(math.exp,interval)))
    return result
def subgroups(rows,detail):
    groups={"all":rows}
    for t in ("low","mid","high"):groups[t]=[r for r in rows if r["tier"]==t]
    for suite in sorted({r["suite"] for r in rows}):
        sub=groups[suite]=[r for r in rows if r["suite"]==suite]
        if detail:
            for t in ("low","mid","high"):groups[suite+"_"+t]=[r for r in sub if r["tier"]==t]
    return {k:v for k,v in groups.items() if v}
def pair(d,z,control,test,mode,detail):
    speed=mode in ("match","rate")
    n=len(d["rows"])//d["repeats"]
    rows=[]
    diffs=[]
    no_main=[]
    for i,row in enumerate(d["rows"][:n]):
        x=row["case"]
        changes=[]
        rx=[]
        ry=[]
        for j in range(d["repeats"]):
            a,b=[z[i+j*n,k] for k in (control,test)]
            if speed:
                u,v=passes(a),passes(b)
                if mode=="match" and (a["sha256"]!=b["sha256"] or [p[:2]+p[3:] for p in u]!=[p[:2]+p[3:] for p in v]):
                    diffs.append(dict(index=i,rep=j,template=x["template"],same_answer=a["sha256"]==b["sha256"]))
                runs=[]
                for ps in (u,v):
                    main=max(ps,key=lambda t:float(t[1]),default=None)
                    if main is None or float(main[1])<=1 or int(main[8])==0 or float(main[2])<=0:break
                    runs.append(int(main[8])/float(main[2]))
                if len(runs)!=2:
                    no_main.append([i,j])
                    continue
                l,r=runs
                changes.append(math.log(r/l))
            else:
                l,r=a["points"],b["points"]
                changes.append(r-l)
            rx.append(l)
            ry.append(r)
        if not changes:continue
        base_score=statistics.mean(z[i+j*n,d["names"][0]]["points"] for j in range(d["repeats"]))
        tier="low" if base_score<30 else "high" if base_score>48 else "mid"
        rows.append(dict(suite=x["suite"],template=x["template"],name=x["name"],sha256=x["sha256"],tier=tier,
                         base=statistics.mean(rx),test=statistics.mean(ry),delta=statistics.mean(changes)))
    groups=subgroups(rows,detail)
    data={k:summary(g,speed) for k,g in groups.items()}
    report=dict(control=control,test=test,mode=mode,groups=data)
    if speed:report.update(mismatches=diffs,no_main=no_main)
    line=[]
    for t in (["all","low","mid","high","fresh","alternate","original"] if not speed else ["all","low","mid","high"]):
        if t not in data:continue
        q=data[t]
        m=q["geo"] if speed else q["mean"]
        lo,hi=q["geo_ci95"] if speed else q["mean_ci95"]
        line.append(f"{t} {m:+.5f}"+(f" [{lo:+.5f}, {hi:+.5f}] {q['wins']}-{q['losses']}-{q['ties']}" if t=="all" else ""))
    print(test,"vs",control,*(line+[f"mismatch {len(diffs)} excluded {len(no_main)}"] if speed else line),flush=True)
    if rows:
        with (RESULTS/(d["label"]+"_"+test+"_"+control+".csv")).open("w",newline="",encoding="ascii") as f:
            w=csv.DictWriter(f,fieldnames=list(rows[0]))
            w.writeheader()
            w.writerows(rows)
    return report
def analyze(label,mode="score",*extra):
    d=read(label)
    z=audit(d)
    names=d["names"]
    pairs=[(names[0],test) for test in names[1:]]+[tuple(e.split(":")) for e in extra]
    stats={test+"-"+control:pair(d,z,control,test,mode,label=="holdout") for control,test in pairs}
    resources={}
    for name in names:
        a=[r for (i,k),r in z.items() if k==name]
        resources[name]=dict(n=len(a),max_cpu=max(t["cpu"] for t in a),max_wall=max(t["wall"] for t in a),
                             wall_p95=float(np.quantile([t["wall"] for t in a],.95)),max_rss_kib=max(t["rss_kib"] for t in a),
                             cpu_5=sum(t["cpu"]>=5 for t in a),wall_5=sum(t["wall"]>=5 for t in a),
                             short_cpu=sum(t["cpu"]<4.62 for t in a),stderr=sum(bool(t["stderr"]) for t in a))
    result=dict(label=label,mode=mode,bootstrap=REPS,seed=SEED,pairs=stats,resources=resources,n=len(d["rows"]),answers=len(z))
    save(label+"_stats",result)
    return result
if __name__=="__main__":analyze(*sys.argv[1:])
