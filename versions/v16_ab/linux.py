"""Remote Linux GCC check in the assigned, private temporary directory."""
from compose import *
from safety import fixed, small_cases
import io,tarfile
SSH=['ssh','-i','~/.ssh/id_ed25519','-o','BatchMode=yes','-o','StrictHostKeyChecking=yes','-o','UpdateHostKeys=no','-o','ConnectTimeout=8','huaerye@192.168.1.240']
WD='/tmp/cf2291a_v16ab'
def remote(cmd,data=b'',timeout=240):
    p=sp.run([*SSH,'cd '+WD+' && export TMPDIR="$PWD/tmp" TMP="$PWD/tmp" TEMP="$PWD/tmp" PYTHONDONTWRITEBYTECODE=1 && '+cmd],capture_output=True,input=data,timeout=timeout)
    if p.returncode or p.stderr:raise RuntimeError((p.returncode,p.stderr.decode('utf8','replace')[-4000:],p.stdout.decode('utf8','replace')[-1000:]))
    return p.stdout
def send(files):
    buf=io.BytesIO()
    with tarfile.open(fileobj=buf,mode='w:gz',compresslevel=2) as tar:
        for name,p in files.items():
            assert re.fullmatch(r'[a-zA-Z0-9_./-]+',name) and '..' not in name and not name.startswith('/')
            b=p.read_bytes() if isinstance(p,Path) else p
            rec=tarfile.TarInfo(name);rec.size=len(b);rec.mtime=int(time.time())
            tar.addfile(rec,io.BytesIO(b))
    remote('tar -xzf -',buf.getvalue())
def linux_build():
    files={n+suffix+'.cpp':Path('variants',n+suffix+'.cpp')for n in ARMS for suffix in ['', '_submit']}
    files['ab_fast256_submit.cpp']=Path('variants/ab_fast256_submit.cpp')
    files['fixed.hpp']=Path(fixed(7500000)[1])
    entries=[(n,n+'.cpp',[])for n in (p[:-4]for p in files if p.endswith('.cpp'))]
    entries+=[(n+'_fix'+str(i),n+suffix+'.cpp',['-include','fixed.hpp']) for n in ARMS for i,suffix in enumerate(['','_submit'])]
    send(files)
    script='''from pathlib import Path
import subprocess as sp, json, hashlib, time, concurrent.futures as cf, os, datetime
def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
version=sp.check_output(['/usr/bin/g++','--version']).decode().splitlines()[0]
def build(job):
    i,(name,path,extra)=job
    cmd=['taskset','-c',str(i%6),'/usr/bin/g++','-std=c++23','-O2','-Wall','-Wextra','-Werror','-Wpedantic','-pipe',*extra,path,'-o',name]
    result=sp.run(cmd,capture_output=True,timeout=120)
    assert not result.returncode,(cmd,result.stderr[:500])
    msg=result.stderr.decode()
    assert 'warning:' not in msg and 'error:' not in msg, msg
    return name,dict(version=version,command=cmd,source=digest(path),exe=digest(name),diagnostics=msg,utc=datetime.datetime.now(datetime.timezone.utc).isoformat())
with cf.ThreadPoolExecutor(6) as pool:
    print(json.dumps(dict(pool.map(build,enumerate('''+repr(entries)+''')))))
'''
    data=json.loads(remote('taskset -c 0-5 python3 -B -',script.encode()))
    for n,src,opt in entries:
        z=data[n]
        assert '14.2.0' in z['version'] and z['source']==sha(files[src])
        print(n,z['version'],z['diagnostics'][:180])
    save('check/linux_builds.json',data)
def linux_validate():
    small=small_cases()
    extra=read('inputs/dev/cases.json')[::20]+read(A/'inputs/narrow0/cases.json')[::20]+read(A/'inputs/load0/cases.json')[::40]
    tests=small+extra
    send({f'tests/{i}.in':ROOT/x['path'] for i,x in enumerate(tests)})
    binaries=read('check/linux_builds.json')
    script='''from pathlib import Path
import hashlib,json,subprocess as sp,concurrent.futures as cf,os
def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
arms='''+repr(ARMS)+'''
def test(i):
    p=Path(f'tests/{i}.in')
    def run(s):
        q=sp.run(['taskset','-c',str(i%6),'./'+s],input=p.read_bytes(),capture_output=True,timeout=60)
        assert not q.stderr and not q.returncode,(s,i,q.stderr)
        return dict(exe=digest(s),answer=q.stdout.decode('ascii'))
    if i<113:
        names=[n+k for n in arms for k in ['','_submit']]
    else:
        names=[n+'_fix'+k for n in arms for k in '01']
    return dict(case=i,sha256=digest(p),runs={s:run(s)for s in names})
with cf.ThreadPoolExecutor(6) as pool:
    print(json.dumps(list(pool.map(test,range('''+str(len(tests))+''')))))
'''
    results=json.loads(remote('taskset -c 0-5 python3 -B -',script.encode()))
    oracle=read('check/exact_small.json')['cases']
    maxerr=0;cnt=0
    for i,x in enumerate(results):
        assert x['case']==i and x['sha256']==tests[i]['sha256']
        src=ROOT/tests[i]['path']
        rows=[]
        for k,z in x['runs'].items():
            assert z['exe']==binaries[k]['exe']
            ans=Path('tmp/linux_answer.txt')
            write(ans,z['answer'])
            q=scorer(src,ans)
            q.update(version=k,answer=z['answer'])
            if i<113:
                assert oracle[i]['sha256']==x['sha256']
                maxerr=max(maxerr,abs(q['points']-oracle[i]['optimum']))
            rows.append(q)
            cnt+=1
        audit.check(src,rows)
        for j in range(0,len(rows),2):assert rows[j]['answer']==rows[j+1]['answer']
    assert maxerr<1e-8
    save('check/linux_validation.json',dict(cases=tests,answers=cnt,small=113,fixed=len(extra),max_error=maxerr,results=results,utc=now()))
    print('Linux checks',cnt,'answers',maxerr,flush=True)
if __name__=='__main__':
    if 'validate' not in sys.argv:linux_build()
    linux_validate()
