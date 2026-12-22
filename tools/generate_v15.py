"""Development seeds are disjoint from release seed space and the old panels."""
from lab15 import *
from gen_realistic_25 import gen_one,REAL_SPECS
from varied import generate_case
import dataclasses
from concurrent.futures import ProcessPoolExecutor
def generate(job):
    suite,batch,i,folder=job
    if suite=='fresh':
        spec=REAL_SPECS[i]
        generated=Path(gen_one(dataclasses.replace(spec,idx=spec.idx+batch*100),str(folder)))
        path=generated.rename(folder/f'set{batch:02d}_real{spec.idx:02d}_{spec.name}.in')
        t=f'real{spec.idx:02d}'
    else:
        path=generate_case(folder,batch,i)
        t=f'alt{i+1:02d}'
    trows=[r for r in prior() if r['template']==t]
    ref=st.mean(r['v14old'] for r in trows)
    from stats15 import band
    tags=' '.join(sorted(z for z,n in Counter(z for r in trows for z in r['tags'].split()).items() if 2*n>=len(trows)))
    return case(path,template=t,suite=suite,band=band(ref),family=trows[0]['family'],locked=0,tags=tags,v14old=ref,util=st.mean(r['util'] for r in trows))
def panel(label,main,alt,count,jobs=4,templates=None):
    dest=HOME/'inputs'/label
    if dest.exists() and (dest/'manifest.json').exists():
        manifest=read(dest/'manifest.json')
        assert (manifest['main'],manifest['alt'],manifest['count'],manifest['templates'])==(main,alt,count,templates)
        return manifest['rows']
    dest.mkdir(exist_ok=True)
    plan=[(s,b,i,dest) for s,first,nt,prefix in [('fresh',main,25,'real'),('alternate',alt,24,'alt')] if first
         for b in range(first,first+count) for i in range(nt) if not templates or f'{prefix}{i+1:02d}' in templates]
    print(label,now(),len(plan),'new cases',flush=True)
    with ProcessPoolExecutor(jobs) as pool:
        rows=[]
        for i,x in enumerate(pool.map(generate,plan)):
            rows.append(x)
            if i%50==49:print(label,now(),i+1,flush=True)
    assert len(set(d['sha256'] for d in rows))==len(rows) and set(d['sha256'] for d in rows).isdisjoint(r['sha256'] for r in prior())
    save(dest/'cases.json',rows)
    save(dest/'manifest.json',dict(main=main,alt=alt,count=count,templates=templates,rows=rows,completed=now()))
    return rows
if __name__=='__main__':
    for tag in sys.argv[1:]:
        assert tag.startswith('dev')
        key=int(tag[3:])
        panel(tag,22001+4*key,24001+4*key,4,jobs=4)
