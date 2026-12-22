"""Fixed-clock, three-compiler, sanitizer and independent optimality checks."""
from bench import *
from stats import raw
def change(s,a,b):
    assert s.count(a)==1,a
    return s.replace(a,b)
SAN=['-O1','-gline-tables-only','-fsanitize=address,undefined','-fno-sanitize-recover=all','-fno-omit-frame-pointer']
def fixed(step=10000000):
    path=Path('src')/f'fixed_{step}.hpp'
    code='''#include <ctime>
#include <chrono>
static int simulated_ticks_for_checks(timespec* ts){
    static long long ticks=0;
    ticks+=@RATE@;
    ts->tv_sec=ticks/1000000000;
    ts->tv_nsec=long(ticks%1000000000);
    return 0;
}
#define clock_gettime(id,ts) simulated_ticks_for_checks(ts)
#define now() time_point()
'''.replace('@RATE@',str(step))
    if path.exists():assert path.read_bytes()==code.encode('ascii')
    else:write(path,code)
    return ['-include',str(path)]
def expired(s,always=False):
    text='return std::max(cpu, wall * 0.60);'
    s=change(s,text,'return 5. + 0. * std::max(cpu, wall * 0.60);')
    marker='            if (timer.elapsed() - start_pool_t > 0.14 && !pool.empty()) break;'
    s=change(s,marker,'            if (!pool.empty() || (timer.elapsed() - start_pool_t > 0.14 && !pool.empty())) break;')
    r='        if (!out_st.valid) emergency_schedule(out_st);'
    before='        out_st.valid = false;\n' if always else ''
    return change(s,r,before+'        bool rescued = !out_st.valid;\n'+r+'\n        std::fprintf(stderr, "pool %d rescue %d feasible %d\\n", int(pool.size()), int(rescued), int(out_st.valid));')
def small_cases():
    dest=Path("inputs/small")
    dest.mkdir(exist_ok=True)
    p=dest/'cases.json'
    if p.exists():return read(p)
    paths=oldlab.files(dest.resolve(),'small')
    one=dest/'smallN1.in'
    write(one,'1 50 1000\n0 0 5 3\n0\n0\n0\n1 1\n')
    result=[case(q,template=q.stem,suite='small',family='small',locked=0)for q in [one,*paths]]
    assert len(result)==113
    save(p,result,True)
    return result
def exact_small(tests):
    clock_check('small reference',30)
    ref=build('refSmall',ROOT/'v14/small_ref.cpp')
    data=[(ROOT/r['path']).read_bytes()for r in tests]
    assert all(sha(t)==r['sha256']for t,r in zip(data,tests))
    run=sp.run([str(HOME/'bin'/(ref+'.exe'))],input=b'\n'.join(data),capture_output=True,timeout=180,env=env('gcc14'))
    assert not run.returncode and not run.stderr
    out=[]
    for x,t,y in zip(tests,data,run.stdout.decode('ascii').splitlines(),strict=True):
        n=int(t.split()[0]);perms,legal,score=y.split()
        assert int(perms)==math.factorial(n) and int(legal)>0
        out.append(dict(sha256=x['sha256'],name=x['name'],n=n,permutations=int(perms),legal=int(legal),optimum=float(score)))
    report=dict(reference=read(f'bin/{ref}.json'),cases=out,total_permutations=sum(r['permutations']for r in out),
                feasible_permutations=sum(r['legal']for r in out))
    save('check/exact_small.json',report)
    return report
def verify_small(label):
    p,rows=raw(label)
    q=read('check/exact_small.json')
    assert len(rows)==len(q['cases'])==113
    errors={}
    for i,r in enumerate(q['cases']):
        assert p['cases'][i]['sha256']==r['sha256']
        for arm,result in rows[i][1].items():
            error=abs(result['points']-r['optimum'])
            assert error<1.e-8,(arm,i,error)
            errors[arm]=max(error,errors.get(arm,0.))
    z={k:q[k]for k in ['total_permutations','feasible_permutations']}
    z.update(n=113,error=errors)
    save(f'check/{label}_accuracy.json',z)
    print(z,flush=True)
    return z
def resources(label):
    plan,rows=raw(label)
    for i,x in enumerate(plan['cases']):
        path=ROOT/x['path']
        assert sha(path)==x['sha256']
        audit.check(path,[r for pairs in rows[i].values() for r in pairs.values()])
    data={name:[z[name]for v in rows.values()for z in v.values()]for name in plan['names']}
    ans={}
    for name,q in data.items():
        assert all(r['valid']for r in q)
        info=ans[name]=dict(records=len(q),official_ok=True,independent_ok=True,stderr=sum(bool(r['trace'])for r in q),
                     peak_bytes=max(r['peak_bytes']for r in q),peak_mib=max(r['peak_bytes'] for r in q)/1048576,
                     mean_cpu_s=statistics.fmean(r['cpu_s']for r in q),max_cpu_s=max(r['cpu_s']for r in q),
                     max_wall_s=max(r['time_s']for r in q),cpu_ge5=sum(r['cpu_s']>=5 for r in q),
                     wall_ge5=sum(r['time_s']>=5 for r in q),cpu_lt462=sum(r['cpu_s']<4.62 for r in q))
        if label.startswith('expire'):
            events=[re.fullmatch(r'pool (\d+) rescue ([01]) feasible ([01])',r['trace'].strip())for r in q]
            assert all(m and m[3]=='1' for m in events)
            info['emergency']=sum(int(m[2])for m in events)
        print(label,name,info,flush=True)
    save('check/'+label+'_resources.json',ans)
    return ans
