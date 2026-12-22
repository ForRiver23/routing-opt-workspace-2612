"""Same generator functions and index offsets as v15/generate.py, isolated outputs."""
from bench import *
from gen_realistic_25 import REAL_SPECS, gen_one
from varied import generate_case, FAMILIES
from dataclasses import replace
def generate(job):
    suite,batch,i,folder=job
    assert HOME in folder.resolve().parents
    if suite=="fresh":
        spec=REAL_SPECS[i]
        generated=Path(gen_one(replace(spec,idx=spec.idx+batch*100),str(folder)))
        path=generated.rename(folder/f"set{batch:02d}_real{spec.idx:02d}_{spec.name}.in")
        family=spec.matrix_type
        t=f"real{spec.idx:02d}"
    else:
        path=generate_case(folder,batch,i)
        family=FAMILIES[i//4]
        t=f"alt{i+1:02d}"
    return case(path,suite=suite,template=t,family=family,locked=0,batch=batch)
def seen_inputs(exclude=None):
    seen=set(read(V15/'prior_inputs.json')['sha256'])
    for p in (V15/'holdouts').glob('*.json'):
        xs=read(p)
        if isinstance(xs,list):seen.update(x['sha256'] for x in xs)
    for d in [V15, ROOT/'v16_a']:
        for p in (d/'inputs').glob('*/cases.json'):
            seen.update(x['sha256'] for x in read(p))
    b=ROOT/'v16_b'/'results'
    for name,z in read(b/'ledger.json')['panels'].items():
        p=b/(name+'.json')
        assert sha(p)==z['file_sha256']
        seen.update(x['sha256'] for x in read(p)['cases'])
    for p in (HOME/'inputs').glob('*/cases.json'):
        if p.parent.name!=exclude:seen.update(x['sha256'] for x in read(p))
    return seen
def panel(label,main,alt,count,jobs=6):
    assert re.fullmatch(r'[a-zA-Z0-9_]+',label) and 1<=count<=4 and main>=200001 and alt>=200001
    folder=HOME/'inputs'/label
    folder.mkdir(exist_ok=True)
    if (folder/'manifest.json').exists():
        m=read(folder/'manifest.json')
        assert (main,alt,count)==(m['main'],m['alt'],m['count'])
        assert m['sha256']==sha(folder/'cases.json')
        return read(folder/'cases.json')
    plan=[(s,b,i,folder) for s,f,nt in [('fresh',main,25),('alternate',alt,24)]
           for b in range(f,f+count) for i in range(nt)]
    print(now(),label,len(plan),'inputs',flush=True)
    prior=seen_inputs(label)
    with cf.ProcessPoolExecutor(jobs) as pool:
        rows=list(pool.map(generate,plan))
    hashes={r["sha256"] for r in rows}
    assert len(hashes)==len(plan) and hashes.isdisjoint(prior)
    save(folder/'cases.json',rows,True)
    save(folder/'manifest.json',dict(main=main,alt=alt,count=count,generated=now(),
         prior=len(prior),overlap=0,sha256=sha(folder/'cases.json')),True)
    print(label,len(hashes),"unique, prior",len(prior),flush=True)
    return rows

if __name__=='__main__':
    assert sys.argv[1:] == ['dev']
    panel('dev',600001,610001,4,6)
