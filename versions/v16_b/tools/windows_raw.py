"""Compile the readable Windows source in series and compare the five exact small cases."""
import json,os,subprocess
from pathlib import Path
from windows import HOME,TMP,now,h

def main():
    packed=json.loads((HOME/"results"/"windows.json").read_bytes())
    seal=json.loads((HOME/"freeze.json").read_bytes())
    source=HOME/"solver.cpp"
    assert h(source)==seal["readable"]["sha256"]
    scorer=HOME.parent/"official_scorer.exe"
    assert h(scorer)==packed["scorer_sha256"]
    tools=json.loads((HOME.parent/"v15"/"start.json").read_bytes())["tools"]
    start=now()
    records=[]
    for original in packed["checks"]:
        kind=original["cc"]
        assert kind in ("gcc14","gcc15","clang")
        cc=Path(tools[kind])
        env={**os.environ,"PATH":str(cc.parent)+os.pathsep+os.environ["PATH"],"TMP":"tmp","TEMP":"tmp","TMPDIR":"tmp"}
        def checked(cmd,data=None):
            r=subprocess.run([str(x) for x in cmd],input=data,cwd=HOME,env=env,capture_output=True,timeout=150)
            assert not r.returncode and not r.stderr,(r.returncode,r.stderr[:1600])
            return r.stdout
        flags="-std=c++23 -O2 -Wall -Wextra -Werror -Wpedantic -pipe".split()
        exe=Path("tmp")/(kind+"_raw.exe")
        obj=Path("tmp")/(kind+"_raw.o")
        extra=["-lwinpthread"] if kind=="clang" else ["-static","-s"]
        if kind=="gcc15":
            jobs=[[cc,*flags,"-c",source.name,"-o",obj],[cc,obj,*extra,"-o",exe]]
        else:jobs=[[cc,*flags,source.name,*extra,"-o",exe]]
        version=checked([cc,"--version"]).decode("utf8","replace").splitlines()[0]
        assert version==original["version"]
        for cmd in jobs:assert not checked(cmd)
        rows=[]
        for expected in original["rows"]:
            if not expected["linux_exact_match"]:continue
            name=expected["name"]
            assert Path(name).name==name
            inp=(TMP/"small" if name.startswith("small") else HOME.parent/"tests")/name
            assert h(inp)==expected["sha256"]
            data=checked([exe],inp.read_bytes())
            assert data.decode("ascii").split()==expected["answer"].split()
            out=Path("tmp")/(kind+"_raw_"+inp.stem+".out")
            out.write_bytes(data)
            verdict=checked([scorer,os.path.relpath(inp,HOME),out]).decode("ascii")
            assert verdict==expected["judge"]
            rows.append(dict(input=h(inp),output=h(out),matched=True,judge=verdict))
        assert len(rows)==5
        records.append(dict(compiler=kind,version=version,diagnostics=0,exe=h(exe),
                            commands=[[str(x)for x in c]for c in jobs],rows=rows))
        print(kind,"raw",len(rows),"identical exact outputs and scores",flush=True)
    result=dict(started=start,finished=now(),serial=True,source_sha256=h(source),seal=seal["sha256"],
                packed_record_sha256=h(HOME/"results"/"windows.json"),builds=records)
    (HOME/"results"/"windows_readable.json").write_bytes((json.dumps(result,indent=1)+"\n").encode("ascii"))
if __name__=="__main__":main()
