"""Separate same-architecture Linux replication on DEV only. Never reads the holdout."""
from linux import *
from stats import estimate
NAMES=['ab_full','ab_arch','ab_fast256','ab_fast_exact']
DIR=Path('runs/linux_dev')
DIR.mkdir(exist_ok=True)
def start():
    cases=read('inputs/dev/cases.json')
    assert len(cases)==196 and not Path('freeze.json').exists()
    jobs=orders(cases,NAMES,1,22911630)
    builds=read('check/linux_builds.json')
    plan=dict(arms=NAMES,seed=22911630,cores=list(range(6)),cases=cases,jobs=jobs,
              binaries={n:builds[n+'_submit']['exe'] for n in NAMES})
    if (DIR/'plan.json').exists():
        assert read(DIR/'plan.json')==json.loads(json.dumps(plan))
    else:save(DIR/'plan.json',plan,True)
    plan=read(DIR/'plan.json')
    print(now(),'copying dev',flush=True)
    for i in range(0,196,28):
        send({f'dev/{j}.in':ROOT/cases[j]['path']for j in range(i,i+28)})
    send({'dev/plan.json':DIR/'plan.json','dev/driver.py':Path('tools/linux_worker.py')})
    print(now(),'running dev comparisons',flush=True)
    data=remote('taskset -c 0-5 python3 -B dev/driver.py',timeout=1200)
    result=json.loads(data)
    assert len(result['rows'])==len(cases)
    save(DIR/'raw.json',result)
    print(now(),'received',len(result['rows']),'cases',flush=True)
def rescore():
    result=read(DIR/'raw.json')
    plan=read(DIR/'plan.json')
    assert result['plan']==sha(DIR/'plan.json')
    jobs={i:seq for i,r,seq in plan['jobs']}
    assert len(jobs)==len(result['rows'])==len(plan['cases'])
    def process(x):
        i=x['id']
        assert [q['name']for q in x['runs']]==jobs[i] and x['core'] in range(6)
        p=ROOT/plan['cases'][i]['path']
        assert sha(p)==plan['cases'][i]['sha256']==x['sha256']
        ans=Path('tmp',f'linux_d_{i}.txt')
        for row in x['runs']:
            assert row['binary']==plan['binaries'][row['name']]
            assert row['answer_sha']==sha(row['answer'])
            write(ans,row['answer'])
            row.update(version=row['name'],**scorer(p,ans))
        audit.check(p,x['runs'])
        return x
    with cf.ThreadPoolExecutor(4) as pool:rows=list(pool.map(process,result['rows']))
    assert {x['id']for x in rows}==set(jobs)
    save(DIR/'scored.json',rows)
    out={}
    for a,b in [('ab_fast_exact','ab_fast256'),('ab_fast256','ab_full'),('ab_fast_exact','ab_full'),('ab_arch','ab_full')]:
        delta=[]
        for x in rows:
            vals={r['name']:r['points'] for r in x['runs']}
            delta.append(dict(template=plan['cases'][x['id']]['template'],base=vals[b],candidate=vals[a],delta=vals[a]-vals[b]))
        z=estimate(delta)
        out[a+' minus '+b]=z
        print(a,'vs',b,z['mean'],z['mean_ci'],flush=True)
    save('check/linux_dev.json',dict(pairs=out,answers=4*len(rows),max_cpu_s=max(r['cpu']for x in rows for r in x['runs']),
        max_rss_kib=max(r['rss']for x in rows for r in x['runs']),raw=sha(DIR/'raw.json'),scored=sha(DIR/'scored.json'),
        official=True,independent=True,plan=sha(DIR/'plan.json'),finished=now()))
if __name__=='__main__':
    if not (DIR/'raw.json').exists():start()
    if 'defer' not in sys.argv:rescore()
