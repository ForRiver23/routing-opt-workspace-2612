"""Final Windows checks only. Each compiler and solver runs sequentially."""
import subprocess, hashlib, json, os, datetime, time
from pathlib import Path
HOME=Path(__file__).resolve().parents[1]
os.chdir(HOME)
TMP=HOME/"tmp"
def h(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def now():return datetime.datetime.now(datetime.timezone.utc).isoformat()
def main():
    start=now()
    seal=json.loads(Path("freeze.json").read_bytes())
    assert h("solver_submit.cpp")==seal["sha256"]
    assert h("solver.cpp")==seal["readable"]["sha256"]
    source=Path("solver_submit.cpp").read_bytes()
    assert source.isascii() and not b"\r" in source and len(source)+source.count(b"\n")<65535
    paths=json.loads((HOME.parent/"v15"/"start.json").read_bytes())["tools"]
    flags=["-std=c++23","-O2","-Wall","-Wextra","-Werror","-Wpedantic","-pipe"]
    scorer=HOME.parent/"official_scorer.exe"
    checkers=[]
    linux={v["sha256"]:v["runs"][0]["answer"].split() for v in json.loads((HOME/"results"/"exact.json").read_bytes())["rows"]}
    for compiler,version in (("gcc14","14.2.0"),("gcc15","15.2.0"),("clang","clang version")):
        path=Path(paths[compiler])
        env=dict(os.environ)
        env.update(PATH=str(path.parent)+os.pathsep+env["PATH"],TMP="tmp",TEMP="tmp",TMPDIR="tmp")
        def checked(argv,stdin=None):
            p=subprocess.run(list(map(str,argv)),input=stdin,cwd=HOME,env=env,capture_output=True,timeout=180)
            if p.stderr or p.returncode:raise RuntimeError((argv,p.returncode,p.stdout[-400:],p.stderr[:1800]))
            return p.stdout
        identity=checked([path,"--version"]).decode("utf8","replace").splitlines()[0]
        assert version.lower() in identity.lower(),identity
        exe=Path("tmp")/(compiler+"_release.exe")
        obj=Path("tmp")/(compiler+"_release.o")
        print(now(),identity,flush=True)
        link=["-lwinpthread"] if compiler=="clang" else ["-static","-s"]
        raw_syntax=[path,*flags[:-1],"-fsyntax-only","solver.cpp"]
        assert not checked(raw_syntax)
        if compiler=="gcc15":
            commands=[[path,*flags,"-c","solver_submit.cpp","-o",obj],[path,obj,*link,"-o",exe]]
        else:
            commands=[[path,*flags,"solver_submit.cpp",*link,"-o",exe]]
        for args in commands:
            assert not checked(args)
        rows=[]
        cases=[HOME.parent/"tests"/"bench01_tiny_n1_zeroQ.in",HOME.parent/"tests"/"sample1.in",
               HOME.parent/"tests"/"sample2.in",HOME.parent/"tests"/"spec06_n5_vnd_counterexample.in",
               TMP/"small"/"small104_n10.in",next((HOME.parent/"tests_real").glob("real07_*.in"))]
        for inp in cases:
            result=Path("tmp")/(compiler+"_"+inp.stem+".out")
            t=time.perf_counter()
            raw=checked([exe],inp.read_bytes())
            dur=time.perf_counter()-t
            result.write_bytes(raw)
            text=checked([scorer,os.path.relpath(inp,HOME),result]).decode("ascii")
            assert "valid: yes" in text,text
            fixed=int(inp.read_bytes().split(None,1)[0])<=10
            if fixed:assert raw.decode("ascii").split()==linux[h(inp)]
            rows.append(dict(name=inp.name,sha256=h(inp),answer_sha256=h(result),wall=dur,
                             answer=raw.decode("ascii"),judge=text,linux_exact_match=True if fixed else None))
        assert sum(r["linux_exact_match"] is True for r in rows)==5
        print(compiler,len(rows),"valid",flush=True)
        checkers.append(dict(cc=compiler,version=identity,commands=[list(map(str,c)) for c in [raw_syntax,*commands]],
                             raw_syntax_sha256=h("solver.cpp"),
                             source_sha256=h("solver_submit.cpp"),exe_sha256=h(exe),diagnostics=0,rows=rows))
    output=dict(started=start,finished=now(),serial=True,scorer_sha256=h(scorer),checks=checkers)
    (HOME/"results"/"windows.json").write_bytes((json.dumps(output,indent=1)+"\n").encode())
if __name__=="__main__":main()
