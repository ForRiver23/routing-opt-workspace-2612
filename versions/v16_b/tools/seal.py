"""Freeze the selected development source, then derive new holdout IDs from its package hash."""
import datetime, difflib, json, hashlib, sys
from pathlib import Path
from make import baseline, materialize
from link import HOME, sync, connect, download

def stat(data):
    assert data.isascii() and data.endswith(b"\n") and b"\r" not in data
    crlf=data.replace(b"\n",b"\r\n")
    return dict(bytes_lf=len(data),bytes_crlf=len(crlf),sha256=hashlib.sha256(data).hexdigest(),
                sha256_crlf=hashlib.sha256(crlf).hexdigest(),headroom=65535-len(crlf))
def read(p):return json.loads(Path(p).read_bytes())
def source(recipe):
    text=materialize(recipe)
    old="// CF 2291A | Multi-Agent Collaboration Routing | v15\n"
    assert text.startswith(old)
    text=text.replace(old,old.replace("v15","v16 Track B"),1)
    if "odd" in recipe.split("+"):
        m="        edge_pitch = ((N + 8) & ~15) + 8;"
        assert text.count(m)==1
        text=text.replace(m,"""        // Keep the sentinel column. Use an odd number of 64-byte lines
        // per row to spread column accesses across cache sets (N <= 500).
"""+m)
    if "csr" in recipe.split("+"):
        m="                            int16_t slack[MAXN];"
        assert text.count(m)==1
        text=text.replace(m,"                            // Each suffix minimum is between 0 and N.\n"+m)
    text=text.replace("\n\n\n        // Retain the full DAG", "\n\n        // Retain the full DAG")
    return text
def verify():
    entry=read("freeze.json")
    raw=Path("solver.cpp").read_bytes()
    pkg=Path("solver_submit.cpp").read_bytes()
    assert raw==source(entry["recipe"]).encode("ascii")
    assert stat(raw)==entry["readable"] and stat(pkg)==entry["packed"]
    assert entry["sha256"]==entry["packed"]["sha256"]
    assert entry["seed"]==350001+int(entry["sha256"][:8],16)%10000
    assert entry["packed"]["headroom"]>0
    return entry
def freeze(arm):
    assert not Path("freeze.json").exists()
    spec=read("src/"+arm+".json")
    assert not spec["clock"] and not spec["probe"] and not spec["packed"]
    recipe=spec["recipe"]
    old=baseline()
    original=materialize(recipe).encode("ascii")
    assert hashlib.sha256(original).hexdigest()==spec["sha256"]==read("results/cc_"+arm+".json")["source_sha"]
    raw=source(recipe).encode("ascii")
    assert raw.count(b"constexpr double HARD_DEADLINE_SEC = 4.68;")==1
    assert not any(key in raw for key in [b"fprintf(stderr",b"local_scorer",b"std::abort",b"fake_us",b"argv",b"test_id"])
    Path("solver.cpp").write_bytes(raw)
    patch="".join(difflib.unified_diff(old.splitlines(keepends=True),raw.decode().splitlines(keepends=True),
                                       fromfile="a/solver.cpp",tofile="b/solver.cpp",n=4))
    Path("track_b.patch").write_bytes(patch.encode())
    sync("solver.cpp","pack_submit.py","tools/checks.py","tools/jobs.py","tools/kernel_tests.cpp.in",
         "tools/scan_replay.cpp.in","tools/scans.py","src/fixed.hpp","src/oracle.cpp")
    connect("taskset -c 0-5 python3 -Bu b16/tools/jobs.py package")
    download("tmp/package.cpp")
    pkg=Path("tmp/package.cpp").read_bytes()
    packed=stat(pkg)
    assert packed["headroom"]>0
    Path("solver_submit.cpp").write_bytes(pkg)
    seed=350001+int(packed["sha256"][:8],16)%10000
    record=dict(at=datetime.datetime.now(datetime.timezone.utc).isoformat(),arm=arm,recipe=recipe,dev_sha256=spec["sha256"],
                readable=stat(raw),packed=packed,sha256=packed["sha256"],seed=seed,
                v15=stat((HOME.parent/"solver_submit_v15_backup.cpp").read_bytes()),
                patch=hashlib.sha256(Path("track_b.patch").read_bytes()).hexdigest(),
                packer=hashlib.sha256(Path("pack_submit.py").read_bytes()).hexdigest(),
                holdout=dict(fresh=100,alternate=96,original=56,order_seed=160199,replicates=1,bootstrap=20000,bootstrap_seed=22911602))
    with Path("freeze.json").open("xb") as fo:fo.write((json.dumps(record,indent=1)+"\n").encode())
    sync("solver_submit.cpp","freeze.json")
    assert verify()==record
    print(json.dumps(record,indent=1))
if __name__=="__main__":
    if sys.argv[1]=="check":print(json.dumps(verify(),indent=1))
    else:freeze(sys.argv[1])
