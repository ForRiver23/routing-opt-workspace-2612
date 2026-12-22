"""Validate direct head-to-head results, rescore stored answers and build paired tables."""
from holdout import *
from decimal import Decimal,localcontext
from safety import resources

def independent_high_precision(path,block):
    # Separate decimal calculation of the displayed score after the integer
    # feasibility/adjacency audit. The official output rounds to 10 decimals.
    with localcontext() as ctx:
        ctx.prec=45
        with path.open('rb') as fp:
            n,_,budget=map(int,fp.readline().split())
            q=sum(Decimal(fp.readline().split()[0].decode())for _ in range(n))
        denominator=q+100*(n-1)
        worst=Decimal(0)
        for r in block:
            g=Decimal(round(1000*r['G']))/1000
            e=Decimal(round(1000*r['E']))/500000
            scale=(q+g)/denominator if denominator else Decimal(1)
            target=100*scale*(-Decimal(r['cost'])/budget-e).exp()
            error=abs(Decimal(str(r['points']))-target)
            assert error<Decimal('5.1e-11'),(path,r['version'],error)
            worst=max(worst,error)
    return float(worst)

def replay(labels):
    def one(job):
        path,block=job
        audit.check(path,block)
        worst=independent_high_precision(path,block)
        dest=Path('tmp',f'official_{os.getpid()}_{threading.get_ident()}.out')
        for r in block:
            write(dest,r['answer'])
            assert sha(dest)==r['raw_sha256']
            fields=scorer(path,dest)
            assert fields['valid'] and all(r[k]==v for k,v in fields.items()),(path,r['version'])
        return len(block),worst
    counts={}
    for label in labels:
        plan,rr=raw(label)
        assert sha(SCORER)==plan['scorer']
        tasks=[]
        for i,x in enumerate(plan['cases']):
            path=ROOT/x['path']
            assert sha(path)==x['sha256']
            block=[z for rep in rr[i].values() for z in rep.values()]
            tasks.append((path,block))
        with cf.ThreadPoolExecutor(7) as pool:verified=list(pool.map(one,tasks))
        counts[label]=dict(permutations=sum(q[0] for q in verified),distinct_inputs=len(tasks),raw=sha(Path('runs',label,'rows.jsonl')),
            official_all_fields_match=True,independent_integer_validation=True,decimal_precision=45,
            maximum_rounding_error=max(q[1]for q in verified),utc=now(),scorer=sha(SCORER))
        print('Replay',label,counts[label],flush=True)
        save('check/'+label+'_replay.json',counts[label])
    return counts

def check_exposure():
    f=validate_frozen()
    old=set()
    for p in Path('runs').glob('*/plan.json'):
        z=read(p)
        if z.get('started','')<f['frozen_utc']:
            old.update(x['sha256'] for x in z['cases'])
    hold=read('inputs/holdout/cases.json')
    known=original()
    prior=seen_inputs('holdout')
    assert all(q['sha256'] not in old|prior for q in hold)
    previous=[x['name']for x in known if x['sha256']in old]
    assert len(previous)==18 and set(previous)=={x['name']for x in known if x['locked']}
    actual=read('inputs/holdout/manifest.json')
    assert actual['prior']==len(prior) and actual['overlap']==0
    return dict(pre_freeze_local_inputs=len(old),historical_hashes=len(prior),new_overlaps=0,original_regression=56,pretested_originals=previous)

def sensitivity(data,base):
    new=[r for r in data if r['suite']!='original']
    cand='v16_ab'
    ret={k:estimate(data,cand,base,k) for k in ['separate','families']}
    assert ret['separate']['clusters']==105 and ret['families']['clusters']==62
    ret['excluding_known']=estimate([r for r in data if not r['locked']],cand,base)
    assert ret['excluding_known']['n']==234
    ret['order_new']={key:estimate([r for r in new if (r[cand+'_order']<r[base+'_order'])==early],cand,base)
                        for key,early in [('candidate_first',True),('comparator_first',False)]}
    assert all(r['n']==98 for r in ret['order_new'].values())
    ret['comparator_tiers']={tier:estimate(slice_cases(data,'all',tier,base),cand,base) for tier in TIERS[1:]}
    ret['by_core']={c:dict(n=len(v),mean=statistics.fmean(v),net=math.fsum(v))
        for c in CORES if (v:=[r[cand]-r[base] for r in data if r['core']==c])}
    p,z=raw('holdout_original')
    ret['original_repeats']={k:math.fsum(x[k][cand]['points']-x[k][base]['points']for x in z.values())for k in [1,2]}
    return ret

def time_data(labels):
    by_arm=defaultdict(list)
    for label in labels:
        p,rr=raw(label)
        for b in rr.values():
            for t in b.values():
                for n,row in t.items():
                    assert row['valid'] and not row['trace']
                    by_arm[n].append(row)
    out={}
    for n,data in by_arm.items():
        cpu=[u['cpu_s']for u in data]
        wall=[u['time_s']for u in data]
        out[n]=dict(n=len(data),peak_mib=max(r['peak_bytes']for r in data)/2**20,
              mean_cpu=statistics.fmean(cpu),max_cpu=max(cpu),p95_cpu=float(np.quantile(cpu,.95)),cpu_ge5=sum(x>=5 for x in cpu),
              mean_wall=statistics.fmean(wall),max_wall=max(wall),p95_wall=float(np.quantile(wall,.95)),wall_ge5=sum(x>=5 for x in wall))
    return out
def analysis():
    f=validate_frozen()
    plan=holdout_plan()
    generated=read('inputs/holdout/cases.json')
    assert f['frozen_utc']<plan['locked_utc']<read('inputs/holdout/manifest.json')['generated']
    labels=['holdout_new','holdout_original']
    runs={}
    for label,cases,repeats,seed in zip(labels,[generated,original()],[1,2],[plan['new_seed'],plan['original_seed']],strict=True):
        z=confirm_run(label,FINAL,cases,repeats,seed)
        assert json.loads(json.dumps(z))==read('check/'+label+'_order.json')
        assert z['started']>read('inputs/holdout/manifest.json')['generated']
        runs[label]=z
    rows=average(labels[0])+average(labels[1])
    assert len(rows)==len({x['sha256']for x in rows})==252
    for row in rows:
        for b in REF:row['delta_vs_'+b]=row['v16_ab']-row[b]
    export_csv('case_results.csv',rows)
    groups={}
    sensitivity_checks={}
    for b in REF:
        z=matrix(rows,'v16_ab',b)
        q=z['all']['all']
        assert q['clusters']==80 and q['n']==252 and z['generated']['all']['clusters']==49
        print(b,'net',round(q['delta'],6),'mean',round(q['mean'],6),'CI',np.round(q['mean_ci'],6),q['wins'],q['losses'],q['ties'],flush=True)
        groups[b]=z
        sensitivity_checks[b]=sensitivity(rows,b)
    certs=read('check/holdout_original_hits.json')
    timing=time_data(labels)
    assert all(r['n']==308 for r in timing.values())
    result=dict(rows=252,generated=196,original=56,matched_sets=308,answers=1232,
        scores={n:math.fsum(r[n] for r in rows) for n in FINAL},
        protocol=protocol()['final'],freeze_sha256=sha(Path('freeze.json')),winner=f['winner'],
        groups=groups,sensitivity=sensitivity_checks,certified=certs['hits'],certified_per_arm=certs['per_arm'],
        resources=timing,orders=runs,exposure=check_exposure(),csv_sha256=sha(Path('case_results.csv')))
    for b,z in groups.items():
        assert abs(result['scores']['v16_ab']-result['scores'][b]-z['all']['all']['delta'])<1.e-9
    print('certificates',result['certified'],'resources',timing['v16_ab'],flush=True)
    save('check/holdout_stats.json',result)
    return result
if __name__=='__main__':
    if 'dev' in sys.argv:replay(['dev'])
    else:
        analysis()
        replay(['holdout_new','holdout_original'])
