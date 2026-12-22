"""Holdout entry point. Every run is gated by the hash of the pre-generation freeze."""
from freeze_ab import *
from generate import panel,seen_inputs

def holdout_plan():
    f=validate_frozen()
    key=sha(Path('freeze.json'))
    record=dict(freeze=key,main=f['trial']['main'][0],alt=f['trial']['alternate'][0],
        new_seed=int(key[:8],16),original_seed=int(key[8:16],16),
        original_sha256=sha(V15/'holdouts/original.json'),arms=FINAL)
    p=Path('check/holdout_plan.json')
    if not p.exists():
        assert not Path('inputs/holdout').exists() and not list(Path('runs').glob('holdout*'))
        save(p,dict(**record,locked_utc=now()),True)
    q=read(p)
    assert all(q[k]==v for k,v in record.items())
    assert f['frozen_utc']<q['locked_utc'] and record['original_sha256']==f['trial']['original']
    return q

def inputs(plan):
    q=panel('holdout',plan['main'],plan['alt'],4,jobs=8)
    previous=seen_inputs('holdout')
    old=original()
    assert len(q)==196 and Counter(x['suite']for x in q)=={'fresh':100,'alternate':96}
    assert len({x['sha256']for x in q+old})==252
    assert all(sha(ROOT/x['path'])==x['sha256']for x in q+old)
    assert not previous.intersection(x['sha256']for x in q)
    m=read('inputs/holdout/manifest.json')
    assert m['generated']>plan['locked_utc'] and not m['overlap']
    return q,old

def locked_trial(label,cases,repeats,seed):
    f=validate_frozen()
    if not Path('runs',label,'complete.json').exists():
        trial(label,FINAL,cases,repeats=repeats,seed=seed,estimate=(420 if repeats==1 else 230))
    z=confirm_run(label,FINAL,cases,repeats,seed)
    assert z['started']>read('inputs/holdout/manifest.json')['generated']
    assert read(f'runs/{label}/plan.json')['meta']['v16_ab']['exe']==f['unchanged_tested_exe']
    save('check/'+label+'_order.json',z)
    return z
def run_holdout():
    plan=holdout_plan()
    new,old=inputs(plan)
    locked_trial('holdout_new',new,1,plan['new_seed'])
    locked_trial('holdout_original',old,2,plan['original_seed'])
    validate_frozen()
    cert('holdout_original')
    print(now(),'post-freeze collection complete',flush=True)
if __name__=='__main__':run_holdout()
