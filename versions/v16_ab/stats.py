"""Paired summaries, one mean per input and resampling whole templates."""
from bench import *
import numpy as np
BOOT_SEED=22911609
DRAWS=20000
def raw(label,partial=False):
    d=Path("runs")/label
    plan=read(d/"plan.json")
    names=plan['names']
    if not partial:
        m=read(d/"complete.json")
        assert m['records']==sha(d/'rows.jsonl') and m['plan']==sha(d/'plan.json')
    rows=defaultdict(dict)
    expected={(i,r):order for i,r,order in plan['jobs']}
    for line in (d/'rows.jsonl').open():
        s=json.loads(line)
        i,r=s[0]['case'],s[0]['repeat']
        assert all(x['case']==i and x['repeat']==r and x['valid'] and x['raw_sha256']==sha(x['answer']) for x in s)
        assert len({x['core'] for x in s})==1 and s[0]['core'] in CORES
        assert [x['version'] for x in s]==expected.pop((i,r))
        rows[i][r]={x['version']:x for x in s}
    if not partial:assert not expected
    return plan,rows
def band(score):return 'low' if score<30 else 'mid' if score<=48 else 'high'
def cases(label,a,b,tiers=None,partial=False):
    plan,rr=raw(label,partial)
    tiers=tiers or plan['names'][0]
    result=[]
    for i,blocks in sorted(rr.items()):
        avg=lambda v,k:statistics.fmean(row[v][k] for row in blocks.values())
        x,y=avg(a,'points'),avg(b,'points')
        f=dict(plan['cases'][i])
        f.update(label=label,band=band(avg(tiers,'points')),base=x,candidate=y,delta=y-x,
                 arms=[a,b],nrep=len(blocks),cpu1=avg(a,'cpu_s'),cpu2=avg(b,'cpu_s'),
                 order1=avg(a,'order'),order2=avg(b,'order'),
                 util=avg(a,'cost')/avg(a,'budget'),
                 full=all(min(r[a]['cpu_s'],r[b]['cpu_s'])>=4.62 for r in blocks.values()))
        result.append(f)
    return result
def estimate(rows,draws=DRAWS):
    if not rows:return {}
    sums=defaultdict(list)
    for r in rows:sums[r['template']].append(r['delta'])
    vals=np.array([math.fsum(sums[k]) for k in sorted(sums)],dtype=float)
    size=np.array([len(sums[k]) for k in sorted(sums)])
    idx=np.random.default_rng(BOOT_SEED).integers(len(vals),size=(draws,len(vals)))
    t=vals[idx].sum(axis=1)
    total_ci=np.quantile(t,[.025,.975]).tolist()
    mean_ci=np.quantile(t/size[idx].sum(axis=1),[.025,.975]).tolist()
    v=[r['delta'] for r in rows]
    return dict(n=len(rows),clusters=len(sums),base=math.fsum(r['base'] for r in rows),
        candidate=math.fsum(r['candidate'] for r in rows),delta=math.fsum(v),delta_ci=total_ci,
        mean=statistics.fmean(v),mean_ci=mean_ci,median=statistics.median(v),
        wins=sum(y>1.e-10 for y in v),losses=sum(y< -1.e-10 for y in v),ties=sum(abs(y)<=1.e-10 for y in v),
        positive_clusters=int(sum(u>1.e-10 for u in vals)),worst_leave_one_total=math.fsum(v)-max(vals),
        min=min(v),max=max(v))
