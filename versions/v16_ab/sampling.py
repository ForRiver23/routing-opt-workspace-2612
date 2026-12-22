"""Diagnostic-only Linux copies record the last cooling checkpoint of retained parents."""
from linux import *
from freeze_ab import validate_frozen
from tests_build import code

def instrument(n):
    s=code(n)
    s=change(s,'    XorShift64 sample_rng{42590419};','''    XorShift64 sample_rng{42590419};
    double last_progress = 0, samples_kept[mix_cap]{};''')
    s=change(s,'            index = keep_best + j;','''            index = keep_best + j;
            samples_kept[index] = last_progress;''')
    s=change(s,'                    // Decrease the target acceptance rate geometrically.',
        '''                    last_progress = prog;
                    // Decrease the target acceptance rate geometrically.''')
    s=change(s,'    NOINL void finish_mix() {',r'''    NOINL void finish_mix() {
        double lower=1.,upper=0.;
        int parts[10]{};
        for (int i=0;i<live_size;++i) {
            double v=samples_kept[keep_best+i];
            lower=std::min(lower,v);
            upper=std::max(upper,v);
            ++parts[std::clamp(int((v-.18)*10/.82),0,9)];
        }
        std::fprintf(stderr,"%d %d %d %.8f %.8f", observed,live_size,rec_count,lower,upper);
        for (int i:parts) std::fprintf(stderr," %d",i);
        std::fprintf(stderr,"\n");''')
    return s.encode('ascii')
def remote_data():
    f=validate_frozen()
    assert f['winner']=='ab_fast_exact'
    versions=['ab_fast256','ab_fast_exact']
    files={f'sample{i}.cpp':instrument(n)for i,n in enumerate(versions)}
    send(files)
    src=r'''import json,sys,hashlib,subprocess as sp,concurrent.futures as cf,os
from pathlib import Path
def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def build(i):
    src='sample'+str(i)+'.cpp'
    exe='sample'+str(i)
    command=['taskset','-c',str(i),'/usr/bin/g++','-std=c++23','-O2','-Wall','-Wextra','-Werror','-Wpedantic','-Wno-psabi',src,'-o',exe]
    p=sp.run(command,capture_output=True,timeout=100)
    assert not p.returncode and not p.stderr,p.stderr
    return dict(cmd=command,source=digest(src),exe=digest(exe))
def work(c):
    os.sched_setaffinity(0,{c})
    data=[]
    indices=[*range(25),*range(100,124)]
    for j in range(c,len(indices),6):
        i=indices[j]
        test=Path('dev',str(i)+'.in')
        block=[]
        for k in ([0,1] if j%2==0 else [1,0]):
            with test.open('rb') as fp:
                p=sp.run(['./sample'+str(k)],stdin=fp,capture_output=True,timeout=16)
            z=p.stderr.split()
            assert not p.returncode and len(z)==15,(i,k,p.returncode,p.stderr)
            block.append(dict(arm=k,core=c,observed=int(z[0]),live=int(z[1]),records=int(z[2]),low=float(z[3]),high=float(z[4]),
                bins=list(map(int,z[5:])),answer=p.stdout.decode()))
        data.append(dict(id=i,sha256=digest(test),runs=block))
    return data
with cf.ThreadPoolExecutor(2)as pool:builds=list(pool.map(build,[0,1]))
with cf.ProcessPoolExecutor(6)as pool:rows=sum(pool.map(work,range(6)),[])
print(json.dumps(dict(builds=builds,rows=rows)))
'''
    z=json.loads(remote('taskset -c 0-5 python3 -B -',src.encode(),timeout=250))
    assert [x['source'] for x in z['builds']]==[sha(v)for v in files.values()]
    z['arms']=versions
    save('check/sampling_raw.json',z)
    print('Diagnostic runs received',len(z['rows'])*2,flush=True)
def score():
    z=read('check/sampling_raw.json')
    tests=read('inputs/dev/cases.json')
    assert len({tests[x['id']]['template']for x in z['rows']})==len(z['rows'])==49
    groups=defaultdict(list)
    for x in z['rows']:
        t=tests[x['id']]
        path=ROOT/t['path']
        assert sha(path)==x['sha256']==t['sha256']
        assert len({b['core']for b in x['runs']})==1
        for b in x['runs']:
            ans=Path('tmp/sampling.out')
            write(ans,b['answer'])
            assert sum(b['bins'])==b['live']==min(1791,b['observed'])
            b.update(version=z['arms'][b['arm']],**scorer(path,ans))
            groups[b['version']].append(b)
        audit.check(path,x['runs'])
    summary={}
    for n,a in groups.items():
        summary[n]=dict(n=len(a),median_observed=statistics.median(r['observed']for r in a),
            min_observed=min(r['observed']for r in a),full=sum(r['live']==1791 for r in a),
            all_bins=sum(min(r['bins'])>0 for r in a),latest_first=max(r['low']for r in a),
            earliest_last=min(r['high'] for r in a),
            parts=[sum(r['bins'][i]for r in a)for i in range(10)])
    print('Coverage',summary,flush=True)
    save('check/sampling.json',dict(utc=now(),validated=98,summary=summary,**z))
if __name__=='__main__':
    if not Path('check/sampling_raw.json').exists():remote_data()
    if 'defer' not in sys.argv:score()
