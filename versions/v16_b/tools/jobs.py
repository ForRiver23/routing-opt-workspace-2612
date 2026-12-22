"""Pinned Debian worker harness. Uses six physical cores and the system C++23 compiler."""
import argparse, concurrent.futures as cf, dataclasses, datetime, fcntl, hashlib, json, math, os, random, re, signal, statistics, subprocess, sys, time
from pathlib import Path
BASE=Path("/home/huaerye/cf2291a_v16b")
WORK=BASE/"b16"
RAM=Path("/tmp/cf2291a_v16b/b16")
CC="/usr/bin/g++"
STRICT="-std=c++23 -O2 -Wall -Wextra -Werror -Wpedantic -Wno-psabi".split()
DEADLINE=datetime.datetime(2026,12,22,5,45,tzinfo=datetime.timezone.utc)
assert Path.cwd()==BASE
sys.path[:0]=[str(BASE),str(BASE/"v14"),str(WORK)]
from gen_realistic_25 import REAL_SPECS,gen_one
from varied import generate_case
for path in ("inputs","results","out","bin","tmp"):
    (RAM/path).mkdir(exist_ok=True,parents=True)
def now():
    return datetime.datetime.now(datetime.timezone.utc)
def check(sec=0):
    t=now()
    print("UTC",t.isoformat(),"estimated/guard",sec,"s","remaining",int((DEADLINE-t).total_seconds()),flush=True)
    if (DEADLINE-t).total_seconds()<sec:raise RuntimeError("insufficient remaining time")
def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
def dest(label):
    assert re.fullmatch("[a-zA-Z0-9_-]+",label)
    return RAM/"results"/(label+".json")
def save(label,obj,replace=False):
    path=dest(label)
    if not replace:assert not path.exists(),path
    tmp=path.with_suffix(".part")
    tmp.write_text(json.dumps(obj,ensure_ascii=True,indent=1)+"\n")
    tmp.replace(path)
def load(label):
    return json.loads(dest(label).read_bytes())
def build_one(spec):
    core,name=spec
    src={"v15":BASE/"solver_submit_v15_backup.cpp","v15raw":BASE/"solver_v15_backup.cpp",
         "frozen":WORK/"solver_submit.cpp","raw":WORK/"solver.cpp","san":WORK/"solver_submit.cpp",
         "sanraw":WORK/"solver.cpp","fraw":WORK/"solver.cpp","fpack":WORK/"solver_submit.cpp",
         "fbase":BASE/"solver_submit_v15_backup.cpp"}.get(name,WORK/"src"/(name+".cpp"))
    if name in ("v15","fbase"):assert digest(src)=="aea5c859b38d089ce9be65668855bbefff67a8a07ce947751732193ce379d267"
    flags=STRICT.copy()
    if name in ("fraw","fpack","fbase"):flags+=["-include",str(WORK/"src"/"fixed.hpp")]
    if name.startswith("san"):flags+=["-O1","-g","-fsanitize=address,undefined","-fno-sanitize-recover=all","-fno-omit-frame-pointer","-no-pie"]
    path=RAM/"bin"/name
    compiler=subprocess.check_output([CC,"--version"],text=True).splitlines()[0]
    assert "14.2.0" in compiler and src.exists(),src
    cc=["taskset","-c",str(core),CC,*flags,str(src),"-o",str(path)]
    start=now()
    result=subprocess.run(cc,capture_output=True,text=True,timeout=200)
    log=result.stdout+result.stderr
    if result.returncode or (log and not name.startswith("san")):
        print(log,flush=True)
        raise RuntimeError(f"compiler diagnostics in {name}")
    info=dict(name=name,compiler=compiler,command=cc,source=str(src),source_sha=digest(src),binary_sha=digest(path),
              diagnostics=log,started=start.isoformat(),finished=now().isoformat())
    save("cc_"+name,info,replace=True)
    print("compiled",name,info["source_sha"][:12],info["binary_sha"][:12],"time",(now()-start).total_seconds(),flush=True)
def build(*names):
    assert len(set(names))==len(names)
    check(12+8*math.ceil(len(names)/6))
    for i in range(0,len(names),6):
        with cf.ThreadPoolExecutor(6) as pool:
            list(pool.map(build_one,enumerate(names[i:i+6])))
def gen_jobs(job):
    core,folder,items=job
    os.sched_setaffinity(0,{core})
    rows=[]
    for suite,batch,i in items:
        if suite=="fresh":
            spec=REAL_SPECS[i]
            path=Path(gen_one(dataclasses.replace(spec,idx=spec.idx+batch*100),str(folder)))
            template=f"real{i+1:02d}"
        else:
            path=generate_case(folder,batch,i)
            template=f"alt{i+1:02d}"
        rows.append(dict(name=path.stem,path=str(path),suite=suite,template=template,batch=batch,sha256=digest(path)))
    return rows
def gen(label,first,qty,*extras):
    first,qty=int(first),int(qty)
    check(12+9*qty)
    assert 300001<=first and 1<=qty<=4
    hold=bool(extras)
    if hold:
        assert extras==("original",) and first>=350001 and qty==4 and (WORK/"freeze.json").exists()
        freeze=json.loads((WORK/"freeze.json").read_bytes())
        assert freeze["seed"]==first and freeze["sha256"]==digest(WORK/"solver_submit.cpp")==load("cc_frozen")["source_sha"]
        assert now()>datetime.datetime.fromisoformat(freeze["at"])
    else:assert first+qty<350001
    folder=RAM/"inputs"/label
    assert not dest(label).exists()
    folder.mkdir(exist_ok=True)
    start=now()
    old=set((WORK/"tmp"/"history.txt").read_text().splitlines())
    for p in (RAM/"inputs").iterdir():
        if dest(p.name).is_file():old.update(x["sha256"] for x in load(p.name)["cases"])
    plan=[(suite,b,i) for b in range(first,first+qty) for suite,n in (("fresh",25),("alternate",24)) for i in range(n)]
    random.Random(2154+first).shuffle(plan)
    jobs=[(c,folder,plan[c::6]) for c in range(6)]
    with cf.ProcessPoolExecutor(6) as pool:
        cases=sum(pool.map(gen_jobs,jobs),[])
    cases.sort(key=lambda x:(x["suite"],x["template"],x["batch"]))
    fresh={x["sha256"] for x in cases}
    assert not fresh&old and len(fresh)==len(cases)==49*qty
    if hold:
        originals=json.loads((WORK/"tmp"/"original.json").read_bytes())
        assert len(originals)==56
        for x in originals:
            path=BASE/x["path"]
            assert digest(path)==x["sha256"],path
            cases.append(dict(name=path.stem,path=str(path),suite="original",template="o_"+path.stem,batch=0,sha256=digest(path)))
    assert len(cases)==len({x["sha256"] for x in cases})
    save(label,dict(started=start.isoformat(),finished=now().isoformat(),first=first,qty=qty,label=label,
                    history=len(old),new=len(fresh),overlap=len(old&fresh),cases=cases))
    print("panel",label,len(cases),len(fresh),"new",len(old),"prior",now().isoformat(),flush=True)
def judge(core,inp,out):
    result=subprocess.run(["taskset","-c",str(core),str(BASE/"local_scorer"),str(inp),str(out)],
                          capture_output=True,text=True,timeout=12)
    info=dict(line.split(": ",1) for line in result.stdout.splitlines() if ": " in line)
    if result.returncode or info.get("valid")!="yes":raise RuntimeError((str(inp),str(out),info,result.stderr))
    cost,budget=map(int,info["cost"].split(" / "))
    return dict(valid=True,cost=cost,budget=budget,G=float(info["gain"]),E=float(info["risk"]),points=float(info["points"]))
def solve(core,name,inp,folder,timeout=24,tool=None):
    exe=RAM/"bin"/name
    out,err=folder/(name+".out"),folder/(name+".err")
    start=now()
    with inp.open("rb") as fi,out.open("wb") as fo,err.open("wb") as fe:
        args=["taskset","-c",str(core),str(exe)] if tool is None else ["taskset","-c",str(core),*tool]
        proc=subprocess.Popen(args,stdin=fi,stdout=fo,stderr=fe)
        try:
            signal.alarm(timeout)
            pid,status,usage=os.wait4(proc.pid,0)
            assert pid==proc.pid
            proc.returncode=os.waitstatus_to_exitcode(status)
        except BaseException:
            proc.kill()
            proc.wait()
            raise
        finally:signal.alarm(0)
    wall=(now()-start).total_seconds()
    stderr=err.read_text(errors="replace")
    if proc.returncode!=0:
        raise RuntimeError((name,str(inp),proc.returncode,stderr[:3000]))
    score=judge(core,inp,out)
    if not score.get("valid"):raise RuntimeError((name,str(inp),str(out),score))
    return dict(name=name,core=core,started=start.isoformat(),wall=wall,cpu=usage.ru_utime+usage.ru_stime,
                rss_kib=usage.ru_maxrss,answer=out.read_text(),sha256=digest(out),stderr=stderr,**score)
def alarm(s,f):raise TimeoutError("solver timeout")
def worker(job):
    core,label,tasks=job
    os.sched_setaffinity(0,{core})
    assert os.sched_getaffinity(0)=={core}
    signal.signal(signal.SIGALRM,alarm)
    saved=[]
    for index,case,seq in tasks:
        checkleft=(DEADLINE-now()).total_seconds()
        if checkleft<20+6*len(seq):raise RuntimeError("safety cutoff")
        folder=RAM/"out"/label/str(index)
        folder.mkdir(exist_ok=True,parents=True)
        fp=folder/"row.json"
        inp=Path(case["path"])
        assert digest(inp)==case["sha256"]
        if fp.exists():
            row=json.loads(fp.read_bytes())
            assert row["case"]==case and [r["name"] for r in row["runs"]]==seq and row["core"]==core
        else:
            row=dict(index=index,case=case,core=core,runs=[solve(core,n,inp,folder) for n in seq])
            fp.write_text(json.dumps(row))
        saved.append(row)
        if len(saved)%5==0 or len(saved)==len(tasks):
            print(label,now().isoformat(),core,len(saved),"/",len(tasks),flush=True)
    return saved
def assignments(cases,names,seed,rep):
    # Each pair of batch IDs shares a template and a core, with exact reversal of the full arm list.
    # For singleton templates, mirror adjacent templates in shuffled order.
    rng=random.Random(seed)
    groups={}
    for index,x in enumerate(cases):
        groups.setdefault(x["template"],[]).extend((rep_id*len(cases)+index,x) for rep_id in range(rep))
    order=list(groups)
    rng.shuffle(order)
    jobs=[[] for _ in range(6)]
    odd=[]
    for template in order:
        members=groups[template]
        rng.shuffle(members)
        if len(members)&1:odd.append(members.pop())
        for j in range(0,len(members),2):
            arm=list(names)
            rng.shuffle(arm)
            core=min(range(6),key=lambda c:len(jobs[c]))
            for k in (0,1):jobs[core].append((*members[j+k],arm[::1-2*k]))
    for i in range(0,len(odd),2):
        arm=list(names)
        rng.shuffle(arm)
        core=min(range(6),key=lambda c:len(jobs[c]))
        for k,x in enumerate(odd[i:i+2]):jobs[core].append((*x,arm[::1-2*k]))
    for j in jobs:rng.shuffle(j)
    return jobs
def run(label,panel,seed,*args):
    seed=int(seed)
    names=list(args)
    rep=1
    if names[0].isdigit():rep=int(names.pop(0))
    assert 1<=len(names)<=9 and len(set(names))==len(names)
    cases=load(panel)["cases"]
    assert len(cases)*rep<=504 and not dest(label).exists()
    if load(panel).get("first",0)>=350001:assert names==["v15","frozen"] and rep==1
    jobs=assignments(cases,names,seed,rep)
    meta={n:load("cc_"+n) for n in names}
    assert all(digest(RAM/"bin"/n)==meta[n]["binary_sha"] for n in names)
    check(15+math.ceil(max(map(len,jobs))*len(names)*5.2))
    start=now()
    print("begin",label,panel,len(cases),names,rep,[len(j) for j in jobs],flush=True)
    runfolder=RAM/"out"/label
    runfolder.mkdir(exist_ok=True)
    desc=runfolder/"settings.json"
    settings=dict(label=label,panel=panel,seed=seed,repeats=rep,names=names,meta=meta,jobs=jobs)
    if desc.exists():assert desc.read_text()==json.dumps(settings)
    else:desc.write_text(json.dumps(settings))
    with cf.ProcessPoolExecutor(6) as pool:
        rows=sum(pool.map(worker,[(c,label,t) for c,t in enumerate(jobs)]),[])
    rows.sort(key=lambda x:x["index"])
    assert [x["index"] for x in rows]==list(range(len(cases)*rep))
    assert all(all(t["valid"] and t["core"]==x["core"] for t in x["runs"]) for x in rows)
    settings.pop("jobs")
    save(label,dict(**settings,started=start.isoformat(),finished=now().isoformat(),rows=rows))
    for name in names:
        scores=[next(t for t in x["runs"] if t["name"]==name)["points"] for x in rows]
        if name==names[0]:base=scores
        diffs=[a-b for a,b in zip(scores,base)]
        print(name,len(scores),sum(scores),sum(diffs),statistics.mean(diffs),sum(d>0 for d in diffs),flush=True)
    print("finish",label,now().isoformat(),(now()-start).total_seconds(),flush=True)
def main():
    op,*args=sys.argv[1:]
    with (RAM/"job.lock").open("w") as lock:
        fcntl.flock(lock,fcntl.LOCK_EX)
        if op in ("gen","build","run"):globals()[op](*args)
        else:
            import checks
            getattr(checks,op)(*args)
if __name__=="__main__":main()
