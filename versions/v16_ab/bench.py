"""v16-AB offline driver, adapted from v16_a/tracka.py. Child processes inherit only the authorized worker CPUs.
Simulation runs, input generation and compiler intermediates stay in this project.
"""
import concurrent.futures as cf
import ctypes as ct
import datetime as dt
import hashlib, json, math, os, random, re, statistics, sys, threading, time
from collections import defaultdict
from pathlib import Path
import subprocess as sp
import psutil
from contextlib import ExitStack

HOME = Path(__file__).resolve().parent
ROOT = HOME.parent
V15 = ROOT / "v15"
os.chdir(HOME)
sys.dont_write_bytecode = True
for d in ["bin", "tmp", "log", "inputs", "runs", "src", "check"]:
    (HOME/d).mkdir(exist_ok=True)
for k in ["TEMP", "TMP", "TMPDIR"]:
    os.environ[k] = str(HOME/"tmp")
for k in ["OPENBLAS_NUM_THREADS","MKL_NUM_THREADS","OMP_NUM_THREADS","NUMEXPR_NUM_THREADS"]:
    os.environ[k] = "1"
os.environ["PYTHONDONTWRITEBYTECODE"] = "1"
CORES = [2,3,4,5,6,7,8,9,14,15,16,17]
psutil.Process().cpu_affinity(CORES)
psutil.Process().nice(psutil.NORMAL_PRIORITY_CLASS)
# v14.audit imports lab. Keep that name reserved for v14's original lab.py.
sys.path.insert(0,str(ROOT/"v14"))
sys.path.insert(0,str(ROOT))
from run_bench import parse_official_scorer_output
import importlib.util
def _module(name,p):
    spec=importlib.util.spec_from_file_location(name,p)
    mod=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod
oldlab=_module('lab14',ROOT/'v14/lab.py')
sys.modules['lab']=oldlab
audit=_module('audit14',ROOT/'v14/audit.py')
sys.path.insert(0,str(HOME))

def now(): return dt.datetime.now(dt.timezone.utc).isoformat()
def clock_check(label,estimate=0):
    stamp=dt.datetime.now(dt.timezone.utc)
    end=dt.datetime(2026,12,22,7,0,tzinfo=dt.timezone.utc)
    rem=(end-stamp).total_seconds()
    print(f"{stamp.isoformat()} {label}: {rem/60:.2f} min left, estimated {estimate:.1f} s",flush=True)
    if rem < estimate+60: raise RuntimeError("hard deadline too close")
def sha(x):
    if isinstance(x,Path): x=x.read_bytes()
    if isinstance(x,str): x=x.encode()
    return hashlib.sha256(x).hexdigest()
def read(path):return json.loads(Path(path).read_bytes())
def save(path,obj,exclusive=False):
    path=Path(path).resolve()
    assert HOME in path.parents
    data=(json.dumps(obj,ensure_ascii=False,indent=1)+"\n").encode()
    with path.open("xb" if exclusive else "wb") as f:f.write(data)
def write(path,s):
    path=Path(path).resolve()
    assert HOME in path.parents
    path.write_bytes(s.encode('ascii') if isinstance(s,str) else s)
def statbytes(data):
    if isinstance(data,Path):data=data.read_bytes()
    if isinstance(data,str):data=data.encode("ascii")
    assert data.isascii() and b'\r' not in data and data.endswith(b'\n')
    crlf=data.replace(b'\n',b'\r\n')
    return dict(bytes_lf=len(data),bytes_crlf=len(crlf),sha256=sha(data),sha256_crlf=sha(crlf))
TOOLS={k:Path(p) for k,p in read(V15/'start.json')['tools'].items()}
FLAGS=["-std=c++23","-O2","-Wall","-Wextra","-Werror","-Wpedantic","-pipe"]
SCORER=ROOT/'official_scorer.exe'
BASE=ROOT/'solver_v15_backup.cpp'
PACKED=ROOT/'solver_submit_v15_backup.cpp'
assert sha(BASE)=='ea7a932326bb0c89c3045f0ebb3c951eceb7b565ab41591e24ad6d97d9ff31c4'
assert sha(PACKED)=='aea5c859b38d089ce9be65668855bbefff67a8a07ce947751732193ce379d267'
def env(cc):
    return dict(os.environ, PATH=str(TOOLS[cc].parent)+os.pathsep+os.environ["PATH"])
def build(name,code=None,cc="gcc14",extra=()):
    assert re.fullmatch("[a-zA-Z0-9_]+",name)
    if code is None:code=Path(f"src/{name}.cpp").read_bytes()
    if isinstance(code,Path):code=code.read_bytes()
    if isinstance(code,str):code=code.encode("ascii")
    src = Path(f"src/{name}.cpp")
    exe = Path(f"bin/{name}.exe")
    rec = exe.with_suffix(".json")
    if src.exists() and src.read_bytes()!=code:
        assert not any(name in read(p)['names'] for p in Path("runs").glob("*/plan.json")), ("cannot overwrite a tested arm",name)
    if not src.exists() or src.read_bytes()!=code:write(src,code)
    t=time.monotonic()
    compiler=TOOLS[cc]
    v=sp.check_output([compiler,"--version"],env=env(cc)).decode(errors="replace").splitlines()[0]
    opts=FLAGS+list(extra)
    link=["-lwinpthread"] if cc=="clang" else ["-static","-s"]
    meta=dict(compiler=str(compiler),version=v,cc=cc,source=sha(src),flags=opts+link)
    if rec.exists() and exe.exists():
        m=read(rec)
        if m['exe']==sha(exe) and all(m[k]==v for k,v in meta.items()):return name
    jobs=[[*opts,src,*link,"-o",exe]]
    if cc=="gcc15":
        obj=Path(f"tmp/{name}.o")
        jobs=[[*opts,"-c",src,"-o",obj],[obj,*link,"-o",exe]]
    for j in jobs:
        r=sp.run([compiler,*j],env=env(cc),capture_output=True,timeout=180)
        if r.returncode or r.stderr:
            write(f"log/{name}_build.txt",r.stdout+r.stderr)
            raise RuntimeError((name,r.returncode,r.stderr[:3500].decode(errors='replace')))
    save(rec,dict(**meta,exe=sha(exe),time=now(),build_seconds=time.monotonic()-t,diagnostics=0))
    print("built",name,cc,len(code),flush=True)
    return name
def build_many(jobs,workers=3):
    with cf.ThreadPoolExecutor(workers) as pool:return list(pool.map(lambda job:build(*job),jobs))
def case(path,**kwargs):
    path=Path(path).resolve()
    return dict(name=path.stem,path=path.relative_to(ROOT).as_posix(),sha256=sha(path),**kwargs)
def original():
    o=read(V15/"holdouts/original.json")
    assert len(o)==56 and sum(x["locked"] for x in o)==18
    return o
def scorer(path,ans):
    proc=sp.run([str(SCORER),os.path.relpath(path,HOME),str(ans)],capture_output=True,timeout=12,env=env('gcc14'))
    row=parse_official_scorer_output(proc.stdout.decode("utf8"))
    if proc.returncode or not row['valid']:raise RuntimeError((path,ans,proc.returncode,proc.stdout[:800],proc.stderr[:800]))
    return row
def pin_before_start(p,core):
    # A short exact solve may otherwise finish between CreateProcess and
    # SetProcessAffinityMask. The new process is still suspended here.
    api=ct.windll.kernel32
    try:
        if not api.SetProcessAffinityMask(ct.c_void_p(int(p._handle)),ct.c_size_t(1<<core)):raise ct.WinError()
        worker=psutil.Process(p.pid)
        assert worker.cpu_affinity()==[core]
        threads=worker.threads()
        assert len(threads)==1,threads
        api.OpenThread.restype=ct.c_void_p
        thread=api.OpenThread(2,False,threads[0].id)
        if not thread:raise ct.WinError()
        try:
            previous=api.ResumeThread(ct.c_void_p(thread))
            if previous!=1:raise RuntimeError(("cannot start pinned worker",previous))
        finally:api.CloseHandle(ct.c_void_p(thread))
    except BaseException:
        p.kill();p.communicate()
        raise
def execute(name,path,core,ans,cc="gcc14",trace=False,timeout=18):
    app=Path(f"bin/{name}.exe")
    with path.open("rb") as src,ans.open("wb") as out:
        t0=time.perf_counter()
        with sp.Popen([str(app)],stdin=src,stdout=out,stderr=sp.PIPE,env=env(cc),creationflags=sp.NORMAL_PRIORITY_CLASS|4) as p:
            pin_before_start(p,core)
            try:_,e=p.communicate(timeout=timeout)
            except sp.TimeoutExpired:
                p.kill();p.communicate();raise
            wall=time.perf_counter()-t0
            mt=oldlab.process_cpu(p)
            if p.returncode or (e and not trace):
                write(f"log/{name}_{path.stem}_error.txt",e)
                raise RuntimeError((name,path,p.returncode,e.decode('utf8','replace')[:3000]))
    return dict(version=name,core=core,time_s=wall,**mt,trace=e.decode('utf8','replace'))


def orders(cases,names,repeats,seed):
    # For the four arms, a balanced Williams square balances order and
    # first-order carryover inside each template. The six-arm screen takes
    # two mirrored pairs per template and cycles the omitted pair.
    rng=random.Random(seed)
    names=rng.sample(names,len(names))
    n=len(names)
    groups=defaultdict(list)
    for i,x in enumerate(cases):groups[x['template']].append(i)
    index=list(groups);rng.shuffle(index)
    seq={}
    if n in (4,6) and len(cases)==196 and all(len(v)==4 for v in groups.values()):
        williams=[0,1,3,2] if n==4 else [0,1,5,2,4,3]
        for j,k in enumerate(index):
            g=groups[k];rng.shuffle(g)
            shifts=[r for r in range(n) if n==4 or r%3!=j%3]
            for i,a in zip(g,shifts,strict=True):
                seq[i]=[names[(a+t)%n] for t in williams]
    elif n==4 and len(cases)==56 and repeats==2:
        # Fourteen copies of each row and its reverse in repeat two.
        g=list(range(56));rng.shuffle(g)
        for i,a in enumerate(g):
            seq[a]=[names[(i+t)%4] for t in [0,1,3,2]]
    else:
        g=list(range(len(cases)));rng.shuffle(g)
        for i,a in enumerate(g):
            r=i%n
            seq[a]=names[r:]+names[:r]
    jobs=[]
    for rep in range(repeats):
        idx=list(range(len(cases)));rng.shuffle(idx)
        jobs.extend((i,rep+1,seq[i][::-1] if rep&1 else seq[i]) for i in idx)
    return jobs

def trial(label,names,cases,repeats=1,seed=22911601,cores=CORES,trace=False,check_clock=False,timeout=18,estimate=None):
    assert re.fullmatch("[a-zA-Z0-9_]+",label) and len(set(names))==len(names)>0
    assert len(cases)==len({x['sha256'] for x in cases}) and set(cores)<=set(CORES)
    clock_check(label,estimate if estimate is not None else math.ceil(len(cases)*repeats/len(cores))*len(names)*(5.4 if not check_clock else 1.5))
    d=Path('runs')/label
    d.mkdir(exist_ok=True)
    meta={n:read(f"bin/{n}.json") for n in names}
    assert all(sha(Path(f"bin/{n}.exe"))==m["exe"] and sha(Path(f"src/{n}.cpp"))==m["source"] for n,m in meta.items())
    jobs=orders(cases,names,repeats,seed)
    plan=dict(names=names,cases=cases,repeats=repeats,cores=cores,normal_priority=True,seed=seed,scorer=sha(SCORER),meta=meta,jobs=jobs)
    if repeats>1:
        # A one-thread queue per core keeps both original replicates on
        # the very same CPU, separated by other inputs in the queue.
        idx=[i for i,r,_ in jobs if r==1]
        idx.sort(key=lambda i:cases[i].get('locked',0))
        mapping={i:cores[j%len(cores)] for j,i in enumerate(idx)}
        plan['case_cores']=[mapping[i]for i in range(len(cases))]
    todo=jobs
    if (d/"plan.json").exists():
        old=read(d/"plan.json")
        assert not (d/"complete.json").exists()
        assert all(old[k]==json.loads(json.dumps(val)) for k,val in plan.items())
        entries=[json.loads(s) for s in (d/"rows.jsonl").open()]
        done={(q[0]["case"],q[0]["repeat"]) for q in entries}
        assert all(len(q)==len(names) and len({x["core"] for x in q})==1 for q in entries)
        todo=[j for j in jobs if (j[0],j[1]) not in done]
    else:save(d/"plan.json",dict(**plan,started=now()),True)
    workers=threading.local(); affinity=iter(cores)
    def init(core=None):workers.core=next(affinity) if core is None else core
    def run(job):
        i,rep,order=job
        info=cases[i];p=ROOT/info["path"]
        assert sha(p)==info["sha256"]
        rows=[];ans=Path(f"tmp/answer_{os.getpid()}_{workers.core}.txt")
        for j,n in enumerate(order,1):
            row=execute(n,p,workers.core,ans,meta[n]["cc"],trace,timeout)
            raw=ans.read_bytes()
            row.update(case=i,repeat=rep,order=j,answer=raw.decode("ascii"),raw_sha256=sha(raw))
            try:row.update(scorer(p,ans))
            except Exception as exc:
                save(d/f"failed_{i}_{rep}_{n}.json",dict(row=row,why=str(exc),at=now()))
                raise
            rows.append(row)
        audit.check(p,rows)
        if check_clock:assert len({r['raw_sha256'] for r in rows})==1,(p,order)
        return rows
    print("trial",label,len(cases),names,repeats,cores,flush=True)
    with (d/"rows.jsonl").open("a",encoding="ascii") as log,ExitStack() as stack:
        if repeats>1:
            queues={c:stack.enter_context(cf.ThreadPoolExecutor(1,initializer=init,initargs=(c,))) for c in cores}
            pending=[queues[mapping[j[0]]].submit(run,j) for j in todo]
        else:
            pool=stack.enter_context(cf.ThreadPoolExecutor(len(cores),initializer=init))
            pending=[pool.submit(run,j) for j in todo]
        sums=defaultdict(float)
        try:
            for j,f in enumerate(cf.as_completed(pending),1):
                rows=f.result()
                log.write(json.dumps(rows,separators=(",",":"))+"\n");log.flush()
                for r in rows:sums[r["version"]]+=r["points"]
                if j%24==0 or j==len(todo):
                    print(now()[11:19],label,j,"/",len(todo),{n:round(sums[n]-sums[names[0]],5) for n in names[1:]},flush=True)
        except BaseException:
            for f in pending:f.cancel()
            raise
    assert sum(1 for line in (d/'rows.jsonl').open())==len(jobs)
    save(d/"complete.json",dict(finished=now(),plan=sha(d/"plan.json"),records=sha(d/"rows.jsonl"),cases=len(cases),answers=len(jobs)*len(names),independent=True),True)

