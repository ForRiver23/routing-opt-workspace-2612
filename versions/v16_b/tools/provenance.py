
"""Record the immutable inputs and dedicated machine configuration, without including credentials."""
import hashlib,json,datetime
from pathlib import Path
from link import HOME,connect
known=["solver_v15_backup.cpp","solver_submit_v15_backup.cpp","solver.cpp","solver_submit.cpp",
       "pack_submit.py","PROGRESS.md","online_403120788.json","v15/README.md","v15/pack_submit.py",
       "v15/prior_inputs.json","v15/holdouts/original.json","gen_realistic_25.py","v14/varied.py"]
def local():
    return {k:hashlib.sha256((HOME.parent/k).read_bytes()).hexdigest() for k in known if (HOME.parent/k).is_file()}
def remote():
    code=r'''
import json,subprocess,hashlib,platform,pathlib
from pathlib import Path
def first(cmd):
    return subprocess.check_output(cmd,text=True).splitlines()[0]
cpus={str(i):Path(f"/sys/devices/system/cpu/cpu{i}/topology/thread_siblings_list").read_text().strip() for i in range(6)}
model=next(s.split(":",1)[1].strip()for s in Path("/proc/cpuinfo").read_text().splitlines() if s.startswith("model name"))
files={k:hashlib.sha256(Path(k).read_bytes()).hexdigest() for k in ("local_scorer","gen_realistic_25.py","v14/varied.py","solver_v15_backup.cpp","solver_submit_v15_backup.cpp")}
print(json.dumps(dict(host="192.168.1.240",cpu=model,logical_siblings=cpus,kernel=platform.release(),os=platform.freedesktop_os_release()["PRETTY_NAME"],compiler=first(["/usr/bin/g++","--version"]),python=platform.python_version(),sha256=files)))
'''
    return json.loads(connect("taskset -c 0 python3 -B -",data=code.encode(),capture=True))
def main():
    path=HOME/"results"/"environment.json"
    info=dict(at=datetime.datetime.now(datetime.timezone.utc).isoformat(),remote=remote(),local=local())
    assert info["remote"]["logical_siblings"]=={str(c):str(c)+","+str(c+6) for c in range(6)}
    for k in ("solver_v15_backup.cpp","solver_submit_v15_backup.cpp"):assert info["local"][k]==info["remote"]["sha256"][k]
    if path.exists():
        old=json.loads(path.read_bytes())
        delta=[k for k,v in old["local"].items() if info["local"].get(k)!=v]
        print("local tracked file changes",delta)
        assert not (set(delta)&{"solver_v15_backup.cpp","solver_submit_v15_backup.cpp","v15/pack_submit.py"})
        assert info["remote"]==old["remote"]
        return
    path.write_bytes((json.dumps(info,indent=1)+"\n").encode())
    print(info["remote"]["cpu"],info["remote"]["os"],info["remote"]["compiler"])
if __name__=="__main__":main()
