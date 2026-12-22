
"""Assemble the machine-readable record. Refuse mismatched hashes, panels or QA results."""
import hashlib,datetime,statistics,json,sys
from pathlib import Path
from link import HOME
from ledger import verify_all,digest,fopen
from analyze import read,audit,save,RESULTS
from seal import verify,stat
from pool import final as sensitivity
from compose import write_modules

def write(name,obj):
    (HOME/name).write_bytes((json.dumps(obj,ensure_ascii=True,indent=1,allow_nan=False)+"\n").encode("ascii"))
def collect():
    seal=verify()
    write_modules(seal)
    selection=fopen(HOME/"decision.json")
    assert selection["arm"]==seal["arm"] and selection["recipe"]==seal["recipe"]
    ledger=verify_all(True)
    sensitivity()
    env=read("environment")
    assert env["remote"]["sha256"]["solver_submit_v15_backup.cpp"]==seal["v15"]["sha256"]
    qualified=read("holdout_stats")
    assert qualified["n"]==252 and qualified["answers"]==504
    pair=qualified["pairs"]["frozen-v15"]
    checks={}
    for label in ("exact","emergency","sanitizer","parity","assembly","geometry","scan_replay","rescore","crlf"):
        result=read(label)
        assert result["seal"]==seal["sha256"]
        checks[label]={k:v for k,v in result.items() if k not in ("rows","source","seal")}
        if "rows" in result and label not in ("rescore","geometry"):
            assert all(x["valid"]for row in result["rows"]for x in row["runs"])
    assert checks["exact"]["totals"]["cases"]==116 and checks["exact"]["totals"]["max_error"]<=5.1e-11
    assert checks["emergency"]["calls"]>0 and checks["emergency"]["checks"]==12
    assert checks["sanitizer"]["checks"]>=18
    assert not checks["parity"]["mismatches"]
    assert checks["assembly"]["packed"]["assembly"]==checks["assembly"]["unphrased"]["assembly"]
    assert checks["assembly"]["packed"]["tokens"]==checks["assembly"]["unphrased"]["tokens"]
    assert checks["crlf"]["crlf"]["sha256"]==seal["packed"]["sha256_crlf"]
    for field in ("assembly","tokens"):
        assert checks["crlf"]["crlf"][field]==checks["assembly"]["packed"][field]
    assert checks["rescore"]["max_error"]<=5.01e-11
    assert checks["geometry"]["totals"]["cases"]>=196
    assert checks["geometry"]["totals"]["max_address"]<512*512
    assert checks["scan_replay"]["totals"]["boundaries"]==checks["geometry"]["totals"]["boundary"]["graphs"]
    assert checks["scan_replay"]["totals"]["missing"]==checks["scan_replay"]["totals"]["extra"]==0
    if not selection["search"]:assert not checks["parity"]["v15_diff"]
    reference={(r["input"],r["arm"])for r in read("rescore")["rows"]}
    assert all((x["case"]["sha256"],y["name"])in reference for x in read("holdout")["rows"] for y in x["runs"])
    assert read("cc_san")["source_sha"]==read("cc_frozen")["source_sha"]==seal["sha256"]
    checks["linux"]={k:read("cc_"+k) for k in ("raw","frozen","san","fraw","fpack","fbase")}
    win=read("windows")
    assert len(win["checks"])==3 and win["serial"]
    assert all(len(c["rows"])>=6 and c["diagnostics"]==0 and c["source_sha256"]==seal["sha256"] and c["raw_syntax_sha256"]==seal["readable"]["sha256"] for c in win["checks"])
    assert all("valid: yes" in t["judge"] for c in win["checks"] for t in c["rows"])
    assert all(sum(t["linux_exact_match"] is True for t in c["rows"])==5 for c in win["checks"])
    win_raw=read("windows_readable")
    assert win_raw["seal"]==seal["sha256"] and win_raw["source_sha256"]==seal["readable"]["sha256"]
    assert win_raw["serial"] and win_raw["packed_record_sha256"]==digest(RESULTS/"windows.json")
    assert win_raw["started"]>win["finished"]
    for build,ref in zip(win_raw["builds"],win["checks"],strict=True):
        assert build["version"]==ref["version"] and not build["diagnostics"]
        assert len(build["rows"])==5 and all(r["matched"] for r in build["rows"])
    checks["windows"]=dict(serial=True,scorer_sha256=win["scorer_sha256"],
       builds=[dict(version=c["version"],tests=len(c["rows"]),diagnostics=c["diagnostics"],linux_exact_matches=5,
                    exe_sha256=c["exe_sha256"])for c in win["checks"]])
    checks["windows"]["readable_builds"]=[dict(version=c["version"],tests=len(c["rows"]),
        diagnostics=c["diagnostics"],exe_sha256=c["exe"])for c in win_raw["builds"]]
    checks["audited_state"]=read(selection["audit"]+"_signals")
    checks["trace"]=read(selection["audit"]+"_trace")
    assert not checks["trace"]["mismatches"]
    assert any(ledger["variants"][k]["recipe"]==seal["recipe"]+"+audit+trace" for k in checks["trace"]["arms"])
    mode={}
    for tag in ("matched","live"):
        label,ident=selection[tag].split(":")
        m=read(label+"_stats")["pairs"][ident]
        assert m["mode"]==("match" if tag=="matched" else "rate")
        if tag=="matched":assert not m["mismatches"]
        assert ledger["variants"][m["test"]]["recipe"]==seal["recipe"]
        mode[tag]=dict(label=label,**m)
    split=read("speed09_stats")
    assert split["n"]==98 and split["mode"]=="match"
    assert set(split["pairs"])=={"uP-u0","uT-u0","u2-u0","u2-uP","u2-uT"}
    assert all(not p["mismatches"] and not p["no_main"] for p in split["pairs"].values())
    mode["factorial"]=dict(label="speed09",comparisons=split["pairs"])
    hold=read("holdout")
    controls=[(r["control"],r["test"])for r in qualified["pairs"].values()]
    assert controls==[("v15","frozen")]
    sensitivity_info=read("holdout_sensitivity")
    cluster={k:v for k,v in sensitivity_info.items()if k not in ["templates","logical_cores"]}
    holdout=dict(panel=ledger["panels"]["finalsets"],started=hold["started"],finished=hold["finished"],
                 order_seed=hold["seed"],scored=qualified["answers"],valid=qualified["answers"],
                 scores=pair,resources=qualified["resources"],sensitivity=cluster)
    dev={}
    for label in selection["confirmations"]:
        out=read(label+"_stats")
        assert out["n"] in (147,196)
        dev[label]=dict(panel=ledger["panels"][ledger["batches"][label]["panel"]],
                        n=out["n"],answers=out["answers"],comparisons=ledger["batches"][label]["comparisons"])
    evidence={k:ledger["batches"][k]["comparisons"] for k in ledger["batches"] if ledger["batches"][k]["mode"] in ("score","match") and k!="holdout"}
    elapsed=(datetime.datetime.now(datetime.timezone.utc)-datetime.datetime.fromisoformat(seal["at"])).total_seconds()
    assert elapsed>0
    pilot=read("pilot_"+seal["arm"])
    assert pilot["package_sha"]==seal["sha256"] and pilot["source_sha"]==seal["dev_sha256"]
    checks["pilot"]=pilot
    files={k:digest(HOME/k)for k in ("solver.cpp","solver_submit.cpp","pack_submit.py","track_b.patch","freeze.json",
            "phase2_policy.json","selection_policy.json","confirmation_policy.json","stable_validation.json","tail_validation.json",
            "decision.json","modules/modules.json","modules/independent.json",
            "ENGINE.md","PROTOCOL.md","SEARCH.md","TRIALS.md","results/combined_evidence.json",
            "results/holdout.json","results/holdout_stats.json","results/ledger.json","results/holdout_sensitivity.json")}
    for item in sorted((HOME/"tools").iterdir()):
        if item.is_file():files[item.relative_to(HOME).as_posix()]=digest(item)
    for label in ("windows","windows_readable","assembly","crlf","scan_replay","geometry","sanitizer","rescore","emergency","parity","exact",
                  "same_work","stable_live","environment","speed09_stats","finalsets",selection["audit"]+"_trace",selection["audit"]+"_signals"):
        rel="results/"+label+".json"
        files[rel]=digest(HOME/rel)
    files["results/holdout_frozen_v15.csv"]=digest(HOME/"results"/"holdout_frozen_v15.csv")
    report=dict(solver="Codeforces 2291A, v16 Track B",submitted=False,version=16,
        generated=datetime.datetime.now(datetime.timezone.utc).isoformat(),environment=env["remote"],release=seal,
        baseline_readable=stat((HOME.parent/"solver_v15_backup.cpp").read_bytes()),
        selection=selection,protocol=fopen(HOME/"selection_policy.json"),components=fopen(HOME/"modules"/"modules.json"),
        development=dev,pooled=read("combined_evidence"),throughput=mode,holdout=holdout,checks=checks,screening=evidence,
        artifacts=files,counts=dict(all_scored_batches=ledger["totals"],new_inputs=ledger["generated"]))
    write("release.json",report)
    print("release",digest(HOME/"release.json"),seal["sha256"],pair["groups"]["all"])
    return report
if __name__=="__main__":collect()
