"""Local transport. Run with python -B from v16_b. Only the Track B roots are used."""
import datetime, io, json, os, pathlib, shlex, subprocess, sys, tarfile
from pathlib import Path

HOME = Path(__file__).resolve().parents[1]
os.chdir(HOME)
SSH = ["ssh", "-i", "~/.ssh/id_ed25519",
       "-o", "BatchMode=yes", "-o", "StrictHostKeyChecking=yes", "-o", "UpdateHostKeys=no",
       "-o", "ServerAliveInterval=15", "-o", "ServerAliveCountMax=20", "huaerye@192.168.1.240"]
BASE = "/home/huaerye/cf2291a_v16b"
RAM = "/tmp/cf2291a_v16b"
PREFIX = f"cd {BASE} && export TMPDIR={RAM} PYTHONDONTWRITEBYTECODE=1 LC_ALL=C.UTF-8 && "
def connect(command, data=None, capture=False):
    return subprocess.run(SSH+[PREFIX+command], input=data, stdout=subprocess.PIPE if capture else None, check=True).stdout
def sync(*files):
    buf=io.BytesIO()
    with tarfile.open(mode="w:gz",fileobj=buf) as archive:
        for file in files:
            path=Path(file).resolve()
            assert path.is_relative_to(HOME) and path.is_file()
            archive.add(path,arcname=path.relative_to(HOME).as_posix())
    connect("mkdir -p b16 && tar -xzf - -C b16",buf.getvalue())
def download(name):
    path=Path(name).resolve()
    assert path.is_relative_to(HOME/"results") or path.is_relative_to(HOME/"tmp")
    path.parent.mkdir(parents=True,exist_ok=True)
    contents=connect("cat "+shlex.quote(RAM+"/b16/"+path.relative_to(HOME).as_posix()),capture=True)
    if path.suffix==".json":json.loads(contents)
    if path.is_file() and path.read_bytes()==contents:return
    path.write_bytes(contents)
    print("received",name,len(contents),flush=True)
def main(args):
    command,*rest=args
    if command=="sync":sync(*rest)
    elif command=="get":
        for name in rest:download(name)
    elif command=="to":
        v15=HOME.parent/"v15"
        history=set(json.loads((v15/"prior_inputs.json").read_bytes())["sha256"])
        for label in ["fresh","alternate","weak","historical","original"]:
            history.update(x["sha256"] for x in json.loads((v15/"holdouts"/(label+".json")).read_bytes()))
        (HOME/"tmp"/"history.txt").write_bytes(("\n".join(sorted(history))+"\n").encode())
        (HOME/"tmp"/"original.json").write_bytes((v15/"holdouts"/"original.json").read_bytes())
        sync("tmp/history.txt","tmp/original.json","pack_submit.py","solver.cpp",*[p for p in Path("tools").glob("*.py")])
    else:
        print(datetime.datetime.now(datetime.timezone.utc).isoformat(),shlex.join(args),flush=True)
        connect("taskset -c 0-5 python3 -Bu b16/tools/jobs.py "+shlex.join(args))
        if command in ("run","gen","exact","rescore","audit","emergency","parity","sanitizer","assembly","geometry","scan_replay","independent_build","crlf"):
            download("results/"+rest[0]+".json")
        elif command=="build":
            for name in rest:download("results/cc_"+name+".json")
if __name__=="__main__":main(sys.argv[1:])
