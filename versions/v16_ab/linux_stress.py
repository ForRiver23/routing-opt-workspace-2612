"""Target-compiler smoke tests on existing stress and certified inputs only."""
from linux import *
from freeze_ab import validate_frozen
def execute_linux():
    f=validate_frozen()
    n=f['winner']+'_submit'
    checks=read('check/linux_builds.json')[n]
    assert checks['source']==f['packed']['sha256']
    cases=[x for x in original()if x['locked']]+read(A/'inputs/stress/cases.json')
    assert len(cases)==36
    send({f'cert/{i}.in':ROOT/z['path']for i,z in enumerate(cases)})
    script='''from pathlib import Path
import sys,json,hashlib,subprocess as sp,concurrent.futures as cf,time,resource,os
def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def worker(c):
    os.sched_setaffinity(0,{c})
    data=[]
    for j in range(c,54,6):
        i=j if j<36 else j-36
        src=Path("cert",str(i)+".in")
        t=time.monotonic()
        before=resource.getrusage(resource.RUSAGE_CHILDREN)
        with src.open("rb") as fp:
            proc=sp.run(["./"+sys.argv[1]],stdin=fp,capture_output=True,timeout=18)
        elapsed=time.monotonic()-t
        assert proc.returncode==0 and not proc.stderr
        after=resource.getrusage(resource.RUSAGE_CHILDREN)
        data.append(dict(input_id=i,repeat=1+(j>=36),core=c,sha256=digest(src),answer=proc.stdout.decode(),wall=elapsed,
            cpu=after.ru_stime+after.ru_utime-before.ru_stime-before.ru_utime,peak_kib=after.ru_maxrss))
    return data
with cf.ProcessPoolExecutor(6) as pool:
    print(json.dumps(dict(binary=digest(sys.argv[1]),rows=sum(pool.map(worker,range(6)),[]))))
'''
    out=json.loads(remote('taskset -c 0-5 python3 -B - '+n,script.encode(),timeout=180))
    assert out['binary']==checks['exe']
    out.update(tested=f['packed']['sha256'],cases=cases,utc=now())
    save('check/linux_stress_raw.json',out)
    print('Linux target tests',len(out['rows']),max(r['cpu'] for r in out['rows']),flush=True)
def rescore_linux():
    z=read('check/linux_stress_raw.json')
    proof={x['sha256']:x for x in read(V15/'certification/independent.json')['proofs']}
    hits=planted=0
    assert len({(row['input_id'],row['repeat'])for row in z['rows']})==54
    for row in z['rows']:
        inp=z['cases'][row['input_id']]
        path=ROOT/inp['path']
        assert sha(path)==row['sha256']==inp['sha256']
        ans=Path('tmp/linux_stress.out')
        write(ans,row['answer'])
        v=scorer(path,ans)
        row.update(version='linux_frozen',**v)
        audit.check(path,[row])
        if inp['locked']:
            ref=proof[inp['sha256']]
            exact=(round(v['G']*1000),round(v['E']*1000),v['cost'])==(ref['gain'],ref['risk'],ref['cost'])
            hits+=int(exact)
        else:
            assert row['repeat']==1
            exact=abs(v['points']-inp['optimum'])<1e-9
            planted+=int(exact)
        row.update(optimal=exact)
    z.update(certified=hits,planted=planted,verified=len(z['rows']),max_cpu=max(r['cpu']for r in z['rows']),
        max_rss_kib=max(r['peak_kib']for r in z['rows']),max_wall=max(r['wall']for r in z['rows']))
    save('check/linux_stress.json',z)
    print('Linux target scored',hits,planted,z['max_cpu'],z['max_rss_kib'])
if __name__=='__main__':
    if not Path('check/linux_stress_raw.json').exists():execute_linux()
    if 'defer' not in sys.argv:rescore_linux()
