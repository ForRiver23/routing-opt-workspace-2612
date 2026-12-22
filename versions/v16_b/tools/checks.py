"""Independent remote correctness and packaging checks, serialized by jobs.py's worker lock."""
import json, os, math, random, time, signal, subprocess, hashlib, decimal, statistics
from pathlib import Path
from jobs import BASE,WORK,RAM,CC,STRICT,load,save,digest,check,now,judge,solve,alarm,cf

def independent_build(label,arm):
    import runpy
    check(60)
    assert not (WORK/"freeze.json").exists()
    os.sched_setaffinity(0,{0})
    pkg=runpy.run_path(str(WORK/"pack_submit.py"))["pack_cpp"]
    path=WORK/"src"/(arm+".cpp")
    assert load("cc_"+arm)["source_sha"]==digest(path)
    raw=path.read_text("ascii")
    data=pkg(raw).encode("ascii")
    ncrlf=len(data)+data.count(b"\n")
    assert b"\r" not in data and ncrlf<65535
    out=RAM/"tmp"/(label+".cpp")
    out.write_bytes(data)
    binary=RAM/"bin"/label
    result=subprocess.run(["taskset","-c","0",CC,*STRICT,str(out),"-o",str(binary)],capture_output=True,timeout=100)
    if result.returncode or result.stderr:
        print(result.stderr[:2000])
        raise RuntimeError("packed candidate diagnostics")
    print(label,arm,len(data),ncrlf,digest(out))
    save(label,dict(at=now().isoformat(),arm=arm,source_sha=digest(path),package_sha=digest(out),bytes_lf=len(data),
                    bytes_crlf=ncrlf,executable_sha=digest(binary),diagnostics=""))
def scan_replay(label,dev=None):
    from scans import compose
    check(90)
    if dev:
        assert not (WORK/"freeze.json").exists() and dev=="tc" and label=="dev_replay"
        input_path=WORK/"src"/(dev+".cpp")
        assert digest(input_path)==load("cc_"+dev)["source_sha"]
        tag={"dev_sha256":digest(input_path)}
    else:
        tag={"seal":sealed()["sha256"]}
        input_path=WORK/"solver.cpp"
    work_src=input_path.read_text("ascii")
    reference=BASE/"solver_v15_backup.cpp"
    assert digest(reference)=="ea7a932326bb0c89c3045f0ebb3c951eceb7b565ab41591e24ad6d97d9ff31c4"
    text=compose(reference.read_text("ascii"),work_src,(WORK/"tools"/"scan_replay.cpp.in").read_text("ascii"))
    text=text.replace('#include "solver.cpp"','#include "' + str(input_path) + '"')
    exe=RAM/"bin"/("scans_"+label)
    cmd=["taskset","-c","0",CC,*STRICT,"-I",str(WORK),"-x","c++","-","-o",str(exe)]
    result=subprocess.run(cmd,input=text.encode("ascii"),capture_output=True,timeout=90)
    assert not result.returncode and not result.stderr,result.stderr[:2000]
    run=subprocess.run(["taskset","-c","0",str(exe)],capture_output=True,timeout=90)
    assert not run.returncode and not run.stderr,run.stderr[:1000]
    fields="boundaries random joins locals shifts swaps local_shifts brute_force missing extra".split()
    totals=dict(zip(fields,map(int,run.stdout.split()),strict=True))
    assert totals["missing"]==totals["extra"]==0
    assert totals["random"]==1024 and totals["brute_force"]>100000
    print(label,totals)
    save(label,dict(finished=now().isoformat(),**tag,baseline=digest(reference),totals=totals,
                    source=text,sha256=hashlib.sha256(text.encode("ascii")).hexdigest()))
def kernel_worker(job):
    core,exe,items=job
    os.sched_setaffinity(0,{core})
    rows=[]
    fields="n arcs kept equal zero_out one_out max_out".split()
    for rec in items:
        p=Path(rec["path"])
        with p.open("rb") as fp:
            result=subprocess.run(["taskset","-c",str(core),str(exe)],stdin=fp,capture_output=True,timeout=30)
        assert not result.stderr and result.returncode==0,(p,result.stderr)
        vals=list(map(int,result.stdout.split()))
        rows.append(dict(name=rec["name"],template=rec["template"],core=core,**dict(zip(fields,vals,strict=True))))
    return rows
def geometry(label):
    import re
    check(90)
    seal=sealed()
    text=(WORK/"solver.cpp").read_text("ascii")
    source=(WORK/"tools"/"kernel_tests.cpp.in").read_text("ascii")
    source=source.replace('#include "solver.cpp"', '#include "' + str(WORK/"solver.cpp") + '"')
    if "int edge_pitch =" in text:
        definition=re.search(r"^        edge_pitch = ([^;\n]+);",text,re.M)[1]
        source=source.replace("@PITCH@","s.edge_pitch = "+re.sub(r"\bN\b","n",definition)+";").replace("@STRIDE@","s.edge_pitch")
    else:
        source=source.replace("@PITCH@","").replace("@STRIDE@","512")
    for tag,d,u in [("I","in","v"),("O","out","u")]:
        part=("scan_"+d+"_end") in text
        name="red_"+d if part else "scan_"+d
        beg="s."+name+"_beg["+u+"]"
        end="s.scan_"+d+"_end["+u+"]" if part else "s."+name+"_beg["+u+" + 1]"
        array=name if name+"_csr" in text else "red_"+d
        value="s."+array+"_csr[i]"
        for token,s in zip(("B","E","V"),(beg,end,value)):
            source=source.replace("@"+tag+token+"@",s)
    source=source.replace("@CMP@",">=" if "strictpart" in seal["recipe"] else ">")
    source=source.replace("@SET_EDGE_PITCH@", "s.edge_pitch = 24;" if "int edge_pitch =" in text else "")
    if part:
        switch="""for (int u=1; u<=n; ++u) {
                    s.scan_in_end[u]=s.red_in_beg[u]+int(full && u==y);
                    s.scan_out_end[u]=s.red_out_beg[u]+int(full && u==x);
                }"""
    else:
        switch="""for (int u=1; u<=n+1; ++u) {
                    s.scan_in_beg[u]=1+int(full && u>y);
                    s.scan_out_beg[u]=1+int(full && u>x);
                }"""
        if "scan_in_csr" in text:switch+="\n                s.scan_in_csr[1]=x; s.scan_out_csr[1]=y;"
    source=source.replace("@SWITCH_GRAPH@",switch)
    ordered=""
    if "tailcsr" in seal["recipe"]:
        ordered="""for (int u=1; u<=s.N; ++u) {
        insist(std::is_sorted(s.red_in_csr+s.red_in_beg[u], s.red_in_csr+s.red_in_beg[u+1]));
        insist(std::is_sorted(s.red_out_csr+s.red_out_beg[u], s.red_out_csr+s.red_out_beg[u+1]));
        insist(std::is_sorted(s.red_in_csr+s.scan_in_beg[u], s.red_in_csr+s.scan_in_beg[u+1]));
        insist(std::is_sorted(s.red_out_csr+s.scan_out_beg[u], s.red_out_csr+s.scan_out_beg[u+1]));
    }
    insist(s.scan_in_beg[1]==s.red_in_beg[s.N+1] && s.scan_out_beg[1]==s.red_out_beg[s.N+1]);
    insist(s.scan_in_beg[s.N+1]<=s.N*(s.N-1) && s.scan_out_beg[s.N+1]<=s.N*(s.N-1));"""
    source=source.replace("@ORDER_TEST@",ordered)
    assert "@" not in source
    exe=RAM/"bin"/"kernel"
    cmd=["taskset","-c","0",CC,*STRICT,"-I",str(WORK),"-x","c++","-","-o",str(exe)]
    result=subprocess.run(cmd,input=source.encode("ascii"),capture_output=True,timeout=90)
    assert not result.returncode and not result.stderr,result.stderr[:1000]
    run=subprocess.run(["taskset","-c","0",str(exe),"numeric"],capture_output=True,timeout=60,check=True)
    assert not run.stderr
    addresses,max_index,sums=map(int,run.stdout.split())
    test=subprocess.run(["taskset","-c","0",str(exe),"verify","boundary"],capture_output=True,timeout=60,check=True)
    assert not test.stderr
    boundary=dict(zip("graphs single pair block offset flip".split(),map(int,test.stdout.split()),strict=True))
    cases=load("dev01")["cases"]+load("dev02")["cases"]
    with cf.ProcessPoolExecutor(6) as pool:rows=sum(pool.map(kernel_worker,[(c,exe,cases[c::6]) for c in range(6)]),[])
    fields="n arcs kept equal zero_out one_out".split()
    counts={k:sum(x[k]for x in rows)for k in fields}
    counts.update(boundary=boundary,max_out=max(x["max_out"] for x in rows),cases=len(rows),address_checks=addresses,
                  max_address=max_index,signed_delta_checks=sums,removed=counts["arcs"]-counts["kept"])
    print(label,counts)
    save(label,dict(finished=now().isoformat(),seal=seal["sha256"],totals=counts,source=source,rows=rows))
def package():
    import runpy
    check(45)
    assert not (WORK/"freeze.json").exists()
    os.sched_setaffinity(0,{0})
    pack=runpy.run_path(str(WORK/"pack_submit.py"))["pack_cpp"]
    text=(WORK/"solver.cpp").read_text("ascii")
    data=pack(text).encode("ascii")
    assert b"\r" not in data and len(data)+data.count(b"\n")<65535
    (RAM/"tmp"/"package.cpp").write_bytes(data)
    print("package",len(data),len(data)+data.count(b"\n"),hashlib.sha256(data).hexdigest())
def expanded(job):
    core,source,tokens=job
    info=dict(bytes=len(source),sha256=hashlib.sha256(source).hexdigest())
    for key,flags in (("assembly",["-S"]),("tokens",["-E","-P"])):
        cc=["taskset","-c",str(core),CC,*STRICT,"-frandom-seed=229116","-x","c++",*flags,"-o","-","-"]
        result=subprocess.run(cc,input=source,capture_output=True,check=True,timeout=100)
        assert not result.stderr,result.stderr[:500]
        data=result.stdout
        if key=="tokens":data="\n".join(tokens.findall(data.decode("utf8"))).encode()
        info[key]=hashlib.sha256(data).hexdigest()
    return info
def assembly(label):
    import runpy
    seal=sealed()
    check(85)
    os.sched_setaffinity(0,{0})
    pack=runpy.run_path(str(WORK/"pack_submit.py"))
    raw=(WORK/"solver.cpp").read_text("ascii")
    clean=pack["pack_cpp"](raw,threshold=10**9).encode("ascii")
    full=pack["pack_cpp"](raw).encode("ascii")
    assert full==(WORK/"solver_submit.cpp").read_bytes()
    jobs=[(0,clean,pack["TOKEN_RE"]),(1,full,pack["TOKEN_RE"])]
    with cf.ThreadPoolExecutor(2) as pool:a,b=pool.map(expanded,jobs)
    assert a["assembly"]==b["assembly"] and a["tokens"]==b["tokens"]
    print("assembly & preprocessed tokens equivalent",a["assembly"],flush=True)
    save(label,dict(finished=now().isoformat(),seal=seal["sha256"],unphrased=a,packed=b))
def crlf(label):
    import runpy
    check(45)
    seal=sealed()
    assert load("assembly")["seal"]==seal["sha256"]
    text=(WORK/"solver_submit.cpp").read_bytes()
    crlf_version=text.replace(b"\n",b"\r\n")
    tokens=runpy.run_path(str(WORK/"pack_submit.py"))["TOKEN_RE"]
    details=expanded((0,crlf_version,tokens))
    packed=load("assembly")["packed"]
    assert details["sha256"]==seal["packed"]["sha256_crlf"]
    assert details["bytes"]==seal["packed"]["bytes_crlf"]<65535
    assert details["tokens"]==packed["tokens"] and details["assembly"]==packed["assembly"]
    print("CRLF compile, tokens and assembly verified",details)
    save(label,dict(finished=now().isoformat(),seal=seal["sha256"],crlf=details))
def sealed():
    seal=json.loads((WORK/"freeze.json").read_bytes())
    assert digest(WORK/"solver_submit.cpp")==seal["sha256"]==load("cc_frozen")["source_sha"]
    assert digest(WORK/"solver.cpp")==seal["readable"]["sha256"]==load("cc_raw")["source_sha"]
    return seal
def on_core(c):
    os.sched_setaffinity(0,{c})
    signal.signal(signal.SIGALRM,alarm)
def task(payload):
    core,folder,items=payload
    on_core(core)
    rows=[]
    for j,(path,variants,arg) in items:
        out=folder/str(j)
        out.mkdir(exist_ok=True,parents=True)
        runs=[]
        for name in variants:
            tool=[str(RAM/"bin"/name),str(arg)] if arg else None
            r=solve(core,name,path,out,timeout=90,tool=tool)
            if name.startswith("san") or name in ("raw","frozen","fraw","fpack","fbase"):assert not r["stderr"],r["stderr"][:800]
            runs.append(r)
        rows.append(dict(index=j,case=path.stem,sha256=digest(path),core=core,arg=arg,runs=runs))
    return rows
def multi(label,items):
    folder=RAM/"out"/label
    folder.mkdir(exist_ok=True)
    shards=[(core,folder,list(enumerate(items))[core::6]) for core in range(6)]
    with cf.ProcessPoolExecutor(6) as pool:rows=sum(pool.map(task,shards),[])
    rows.sort(key=lambda r:r["index"])
    assert len(rows)==len(items)
    return rows
def exact(label):
    check(180)
    seal=sealed()
    start=now()
    files=sorted((WORK/"tmp"/"small").glob("*.in"))+[BASE/"tests"/p for p in
           ("bench01_tiny_n1_zeroQ.in","sample1.in","sample2.in","spec06_n5_vnd_counterexample.in")]
    assert len(files)==116
    assert set(int(f.read_bytes().split()[0]) for f in files)==set(range(1,11))
    assert digest(WORK/"src"/"oracle.cpp")==load("cc_oracle")["source_sha"]
    cmd=["taskset","-c","0",str(RAM/"bin"/"oracle")]
    ref=subprocess.run(cmd,input=b"\n".join(p.read_bytes() for p in files),capture_output=True,check=True,timeout=130)
    vals=ref.stdout.decode().splitlines()
    assert not ref.stderr and len(vals)==len(files)
    rows=multi(label,[(p,["raw","frozen","san"],None) for p in files])
    for p,row,value in zip(files,rows,vals):
        perms,legal,opt=value.split()
        n=int(p.read_bytes().split()[0])
        assert int(perms)==math.factorial(n) and int(legal)>0
        error=max(abs(a["points"]-float(opt)) for a in row["runs"])
        assert error<=5.1e-11 and len({a["sha256"] for a in row["runs"]})==1
        row.update(n=n,permutations=int(perms),feasible=int(legal),optimum=opt,error=error)
    totals=dict(cases=len(rows),outputs=sum(len(r["runs"]) for r in rows),max_error=max(r["error"] for r in rows),
                permutations=sum(r["permutations"] for r in rows),feasible=sum(r["feasible"] for r in rows))
    print(label,totals,flush=True)
    save(label,dict(started=start.isoformat(),finished=now().isoformat(),seal=seal["sha256"],totals=totals,rows=rows))
def emergency(label):
    check(50)
    seal=sealed()
    items=[(WORK/"tmp"/f"cut{case}.in",["forced"],k) for case in (19,21) for k in (1,2,3,4,6,12)]
    rows=multi(label,items)
    calls=sum("EMERGENCY" in r["runs"][0]["stderr"] for r in rows)
    assert calls>0
    print(label,len(rows),"valid",calls,"entered emergency scheduling",flush=True)
    save(label,dict(finished=now().isoformat(),seal=seal["sha256"],checks=len(rows),calls=calls,rows=rows))
def sanitizer(label):
    check(140)
    seal=sealed()
    assert seal["sha256"]==load("cc_san")["source_sha"]
    cases=load("dev01")["cases"]
    picks=["real01","real07","real09","real12","real18","real20","real21","real24","real25","alt03","alt04","alt22"]
    paths=[Path(next(x["path"] for x in cases if x["template"]==t)) for t in picks]
    paths+=[next((BASE/"tests").glob(k+"*.in")) for k in ("bench02","bench16","bench20","bench25","spec03","spec05")]
    results=multi(label,[(p,["san"],None) for p in paths])
    print(label,len(results),"valid, no diagnostics",flush=True)
    save(label,dict(seal=seal["sha256"],finished=now().isoformat(),checks=len(results),rows=results))
def parity(label):
    check(180)
    seal=sealed()
    cases=load("dev01")["cases"]
    paths=[Path(p["path"]) for p in cases]+sorted((BASE/"tests").glob("spec*.in"))
    for a,b in (("fraw","raw"),("fpack","frozen"),("fbase","v15")):
        assert load("cc_"+a)["source_sha"]==load("cc_"+b)["source_sha"]
    rows=multi(label,[(p,["fraw","fpack","fbase"],None) for p in paths])
    mismatches=[q["index"] for q in rows if q["runs"][0]["sha256"]!=q["runs"][1]["sha256"]]
    base_diff=[q["index"] for q in rows if q["runs"][1]["sha256"]!=q["runs"][2]["sha256"]]
    save(label,dict(finished=now().isoformat(),seal=seal["sha256"],checks=len(rows),mismatches=mismatches,v15_diff=base_diff,rows=rows))
    print(label,len(rows),"packing differences",mismatches,"v15 differences",len(base_diff),flush=True)
    assert not mismatches
def auditor(payload):
    c,rows=payload
    on_core(c)
    decimal.getcontext().prec=45
    D=decimal.Decimal
    def milli(v):
        a,_,b=v.partition(b".")
        assert len(b)<=3
        return int(a)*1000+int(b.ljust(3,b"0"))
    checked=[]
    for row in rows:
        path=Path(row["case"]["path"])
        assert digest(path)==row["case"]["sha256"]
        t=path.read_bytes().split()
        n,l0,b=map(int,t[:3])
        q=sum(milli(t[3+4*i]) for i in range(n))
        nodes=[tuple(map(int,t[4+4*i:7+4*i])) for i in range(n)]
        start=3+4*n
        k=start+2*n*n
        m=int(t[k])
        arcs=[(int(t[k+1+2*i])-1,int(t[k+2+2*i])-1) for i in range(m)]
        k+=1+2*m
        w=[(int(t[k+2*i]),int(t[k+2*i+1])) for i in range(n)]
        assert len(t)==k+2*n
        for r in row["runs"]:
            seq=[int(x)-1 for x in r["answer"].split()]
            assert sorted(seq)==list(range(n))
            pos={x:i for i,x in enumerate(seq,1)}
            assert all(w[x][0]<=pos[x]<=w[x][1] for x in seq)
            assert all(pos[x]<pos[y] for x,y in arcs)
            suffix=cost=gain=risk=0
            for v in reversed(seq):
                length,pp,po=nodes[v]
                cost+=length*(po+suffix)
                suffix+=pp
            cost+=l0*suffix
            for x,y in zip(seq,seq[1:]):
                p=start+x*n+y
                gain+=milli(t[p])
                risk+=milli(t[p+n*n])
            assert cost==r["cost"]<=b==r["budget"] and gain==round(r["G"]*1000) and risk==round(r["E"]*1000)
            den=q+100000*(n-1)
            points=D(100)*(D(q+gain)/den if den else D(1))*(-D(cost)/b-D(risk)/500000).exp()
            error=abs(points-D(str(r["points"])))
            assert error<=D("5.01e-11")
            checked.append(dict(input=row["case"]["sha256"],arm=r["name"],points=str(points),err=float(error)))
    return checked
def rescore(label,*other):
    check(90)
    seal=sealed()
    rows=sum([load(v)["rows"] for v in (other or ["holdout"])],[])
    with cf.ProcessPoolExecutor(6) as pool:
        checked=sum(pool.map(auditor,[(i,rows[i::6]) for i in range(6)]),[])
    assert len(checked)==sum(len(row["runs"]) for row in rows)
    top=max(v["err"] for v in checked)
    print(label,len(checked),"maximum difference",top,flush=True)
    save(label,dict(finished=now().isoformat(),seal=seal["sha256"],max_error=top,checks=len(checked),rows=checked))
