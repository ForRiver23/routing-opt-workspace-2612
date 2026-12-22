"""Read-only final release check. Does not execute the solver or contact any host."""
from pathlib import Path
import csv, json, hashlib, re, datetime, math, collections
from link import HOME
from ledger import digest, fopen
from seal import verify
from analyze import read, summary, subgroups
from pool import load_pairs
from compose import apply, sha
from make import baseline
from readme import full_document

def files():
    current=baseline()
    whole=fopen(HOME/"modules"/"modules.json")
    for unit in whole["ordered"]+[whole["annotations"]]:
        piece=(HOME/"modules"/unit["file"]).read_text("ascii")
        assert sha(piece)==unit["sha256"]
        if "original_sha256" in unit:assert sha(current)==unit["original_sha256"]
        current=apply(current,piece)
        if "applied_sha256" in unit:assert sha(current)==unit["applied_sha256"]
    assert current.encode("ascii")==Path("solver.cpp").read_bytes()
    assert apply(baseline(),Path("track_b.patch").read_text("ascii"))==current
    for p in fopen(HOME/"modules"/"independent.json").values():
        text=(HOME/"modules"/p["file"]).read_text("ascii")
        assert sha(text)==p["sha256"] and sha(apply(baseline(),text))==p["target"]
    links=set()
    for md in HOME.glob("*.md"):
        txt=md.read_text(encoding="utf8")
        assert txt.count(chr(96)*3)%2==0 and "\ufffd" not in txt
        for rel in re.findall(r"\]\(([^)]+)\)",txt):
            target=(md.parent/rel).resolve()
            assert target.is_relative_to(HOME) and target.is_file(),(md,rel)
            links.add(target)
    return len(links)
def timings(ledger):
    seconds=[0.]*6
    used=0
    count=0
    for label,meta in ledger["batches"].items():
        record=read(label)
        assert digest(HOME/"results"/(label+".json"))==meta["sha256"]
        begin=datetime.datetime.fromisoformat(record["started"]).timestamp()
        end=datetime.datetime.fromisoformat(record["finished"]).timestamp()
        span=collections.defaultdict(list)
        for r in record["rows"]:
            core=r["core"]
            for run in r["runs"]:
                assert run["core"]==core and run["valid"] and 0<=core<6
                start=datetime.datetime.fromisoformat(run["started"]).timestamp()
                duration=run["wall"]
                stop=start+duration
                assert duration>0 and start>=begin and stop<=end+.00001
                span[core].append((start,stop))
                seconds[core]+=duration
                count+=1
        assert len(span)==6
        for c,pairs in span.items():
            pairs.sort()
            assert all(b[0]>=a[1]-.00001 for a,b in zip(pairs,pairs[1:])),(c,label)
        assert begin>=used
        used=end
    return count
def check():
    seal=verify()
    d=fopen(HOME/"release.json")
    assert not d["submitted"] and d["release"]==seal
    assert all(digest(HOME/k)==v for k,v in d["artifacts"].items())
    assert digest(HOME/"pack_submit.py")==digest(HOME.parent/"v15"/"pack_submit.py")==seal["packer"]
    assert d["pooled"]==read("combined_evidence")
    assert (HOME/"README.md").read_bytes()==full_document(d).encode("utf8")
    n=files()
    ledger=read("ledger")
    count=timings(ledger)
    assert sum(ledger["totals"].values())==count
    stats=d["holdout"]
    assert stats["scores"]==read("holdout_stats")["pairs"]["frozen-v15"]
    rows=load_pairs("holdout","frozen")
    assert len(rows)==252 and collections.Counter(r["suite"] for r in rows)=={"fresh":100,"alternate":96,"original":56}
    assert all(summary(v)==stats["scores"]["groups"][k] for k,v in subgroups(rows,True).items())
    with open(HOME/"results"/"holdout_frozen_v15.csv",encoding="ascii",newline="") as stream:
        export=list(csv.DictReader(stream))
    assert len(export)==len(rows)
    for a,b in zip(rows,export,strict=True):
        assert all(a[k]==b[k] for k in ("suite","template","sha256","tier","name"))
        assert all(a[k]==float(b[k]) for k in ("base","test","delta"))
    duration=datetime.datetime.fromisoformat(stats["finished"])-datetime.datetime.fromisoformat(stats["started"])
    assert 0<duration.total_seconds()<3600
    assert datetime.datetime.fromisoformat(stats["finished"])<datetime.datetime(2026,12,22,5,45,tzinfo=datetime.timezone.utc)
    print("Verified",n,"document links,",count,"non-overlapping pinned runs,",
          len(export),"holdout rows, all groups, CIs, patches and file hashes.")
    for p in ("solver.cpp","solver_submit.cpp","track_b.patch","README.md","release.json"):
        print(p,Path(p).stat().st_size,digest(HOME/p))
if __name__=="__main__":check()
