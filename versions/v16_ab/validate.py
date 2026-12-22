"""Local checks. Only the diagnostic executables use fake clocks and forced cutoffs."""
from tests_build import *
from frontier_oracle import exercise
from archive_oracle import conduct
def run(label,names,inputs,estimate=120,**kwargs):
    d=Path('runs')/label
    if not (d/'complete.json').exists():
        trial(label,names,inputs,estimate=estimate,**kwargs)
    p,r=raw(label)
    assert p['names']==names and p['cases']==inputs and len(r)==len(inputs)
    assert all(p['meta'][n]['exe']==sha(Path('bin',n+'.exe')) for n in names)
    return p,r
def cert(label):
    plan,rows=raw(label)
    proof={x['sha256']:x for x in read(V15/'certification/independent.json')['proofs']}
    results=[];items=defaultdict(list)
    for i,c in enumerate(plan['cases']):
        if not c['locked']:continue
        z=proof[c['sha256']]
        assert sha(ROOT/c['path'])==c['sha256']
        for repeat,block in rows[i].items():
            for name,v in block.items():
                got=[round(v['G']*1000),round(v['E']*1000),v['cost']]
                target=[z['gain'],z['risk'],z['cost']]
                assert v['points']<=z['upper']+1.e-9
                hit=got==target
                items[name].append(hit)
                results.append(dict(case=c['name'],template=c['template'],sha256=c['sha256'],repeat=repeat,arm=name,
                    got=got,expected=target,certified=hit,score=v['points'],upper=z['upper'],cpu=v['cpu_s']))
    total=18*plan['repeats']
    assert all(len(b)==total for b in items.values()) and set(items)==set(plan['names'])
    hits={k:sum(v)for k,v in items.items()}
    report=dict(hits=hits,per_arm=total,proof_sha=sha(V15/'certification/independent.json'),cases=results)
    save('check/'+label+'_hits.json',report)
    print('Certified',hits,'/',total,flush=True)
    return report
def regular_checks():
    run('cert',ARMS,[x for x in original() if x['locked']],cores=CORES[6:],seed=22911624,estimate=25)
    cert('cert')
    tests=small_cases()
    for n in ARMS:
        names=[n,n+'_gcc15p',n+'_clangp',n+'_san']
        label='small_'+n
        run(label,names,tests,seed=22911625,timeout=60)
        verify_small(label)
    loaded=read(A/'inputs/load0/cases.json')
    run('expire',[n+'_cut' for n in ARMS],loaded,trace=True,seed=22911626)
    cuts=resources('expire')
    assert all(v['emergency']==196 for v in cuts.values())
    mixed=read('inputs/dev/cases.json')[::10]+read(A/'inputs/narrow0/cases.json')[::10]+loaded[::20]+read(A/'inputs/stress/cases.json')[::2]
    assert len(mixed)==49
    for n in ARMS:
        run('parity_'+n,[n+'_fixed_'+k for k in ['r','p','crlf']],mixed,
              check_clock=True,seed=22911627,timeout=45)
        resources('parity_'+n)
    run('sanMixed',[n+'_san' for n in ARMS],mixed,seed=22911628,cores=CORES[:8],timeout=120)
    resources('sanMixed')
    if not Path('check/sanFrontier_certs.json').exists():exercise('sanFrontier',code('ab_fast_exact'),True)
    if not Path('check/sanMix.json').exists():conduct('sanMix',code('ab_fast_exact'),112,True)
    print(now(),'DONE validation',flush=True)
def finalize():
    data={}
    for n in ARMS:
        z={}
        for cc in ['gcc14','gcc15','clang']:
            for kind in 'rp':
                t=n if cc=='gcc14' and kind=='p' else n+'_'+cc+kind
                m=read('bin/'+t+'.json')
                assert m['cc']==cc and m['source']==sha(code(n+('_submit' if kind=='p' else '')))
                assert sha(Path('bin/'+t+'.exe'))==m['exe'] and m['diagnostics']==0
                z[t]=m
        data.update(z)
    save('check/windows_builds.json',data)
    linux=read('check/linux_builds.json')
    for n in ARMS:
        for k in ['','_submit']:
            m=linux[n+k]
            assert m['source']==sha(code(n+k)) and 'warning:' not in m['diagnostics']
    lx=read('check/linux_validation.json')
    q=read('check/sanMix.json')
    results={n:read('check/small_'+n+'_accuracy.json') for n in ARMS}
    assert all(max(x['error'].values())<1e-8 for x in results.values())
    labels=['cert','expire','sanMixed','sanFrontier']+[k+'_'+n for n in ARMS for k in ['small','parity']]
    completions={n:read(f'runs/{n}/complete.json')for n in labels}
    for n,r in completions.items():
        assert r['records']==sha(Path(f'runs/{n}/rows.jsonl')) and r['plan']==sha(Path(f'runs/{n}/plan.json'))
    result=dict(utc=now(),windows_builds=len(data),linux_builds=len(linux),small=results,
        linux={k:lx[k]for k in ['answers','small','fixed','max_error']},
        forced=read('check/expire_resources.json'),certified=cert('cert')['hits'],
        sanitizer=read('check/sanMixed_resources.json'),forced_frontier=read('check/sanFrontier_certs.json'),
        archive={k:q[k]for k in ['passed','cases','permutations','beats_all']},
        end_to_end=completions,passed=True)
    save('check/validation.json',result)
    return result
if __name__=='__main__':
    if 'final' not in sys.argv:regular_checks()
    finalize()
