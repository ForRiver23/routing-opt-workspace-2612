"""Fixed selection policy, Williams-order verification, and paired cluster statistics."""
from compose import *
from stats import raw,band
import numpy as np
from collections import Counter
import csv,io
DEV=[*REF,*ARMS]
FINAL=[*REF,'v16_ab']
BOOT_SEED=22911633
NBOOT=50000
SUITES=['all','generated','fresh','alternate','original']
TIERS=['all','low','mid','high']

def protocol():
    p=Path('protocol.json')
    policy=dict(dev=dict(arms=DEV,seed=22911631,inputs=sha(Path('inputs/dev/cases.json')),
        ordered='Six-arm Williams rows in mirrored pairs. Rotate the omitted pair across templates.',
        selection='Rank the three merge variants by mean points on 196 distinct Windows development inputs. If the archive-only variant leads but its paired 95% interval against the best exact variant includes zero and it misses certified optima, prefer the leading exact variant with 18/18 certifications. Resolve numerical ties within 1e-10 in favor of the faster capacity probe, then the full exact variant. Correctness, compiler and byte-limit checks are mandatory.',
        linux='Supplementary development-only ablation to isolate archive cadence at fixed preflight. Excluded from selection.',
        known='The 18 certified originals are also diagnostic cases before freeze. No original is described as unseen.'),
        final=dict(arms=FINAL,main=[650001,650004],alternate=[660001,660004],
            windows='WinLibs GCC 14.2.0 static builds of the original LF submissions. Normal priority, affinity set before resume.',
            generation='Both generated suites are created strictly after binary and source freeze. Check SHA-256 against prior manifests and the development panel. Start-order seeds are taken from the freeze hash.',
            ordered='Balanced Williams square within each four-case template. Originals run twice on the same core with order reversed.',
            original=sha(V15/'holdouts/original.json'),scorer=sha(SCORER),validation='Official scorer plus independent reconstruction of all windows, direct arcs, cost, integer gain and risk, points.',
            unit='One average per distinct input. The 56 paired original replicates are averaged before comparison. Scores belong to the unmodified submitted packages.',
            tiers='v15 average points <30, 30 through 48 inclusive, >48. Also report comparator-relative tiers as sensitivity.',
            primary='Mean candidate minus comparator for each of v15, v16_a and v16_b across all 252 inputs. Report fresh, alternate, generated, original and tier breakdowns.',
            ci=dict(type='Two-sided pointwise percentile cluster bootstrap, whole template resampling with replacement. Recompute the denominator using actual multiplicities.',seed=BOOT_SEED,draws=NBOOT,
               primary='80 clusters. Share real01..25 between original and fresh. Alternate uses alt01..24. Other originals each have their own cluster.',
               sensitivity='Separate all originals (105). Group alternates by 6 families with linked originals (62). No multiple comparison adjustment.'),
            win_tolerance=1.e-10,exact='Equality of integer (gain, risk, raw cost) with v15 independent certificates on each of 36 runs.'))
    if not p.exists():
        assert not Path('runs/dev/plan.json').exists() and not Path('inputs/holdout').exists()
        save(p,dict(utc=now(),**policy),True)
    q=read(p)
    assert all(q[k]==v for k,v in policy.items())
    return q

def confirm_run(label,names,cases,repeats,seed):
    p,rr=raw(label)
    assert len(rr)==len(cases) and p['cases']==cases and p['names']==names and p['repeats']==repeats and p['seed']==seed
    assert p['normal_priority'] and p['cores']==CORES and p['scorer']==sha(SCORER)
    assert p['jobs']==json.loads(json.dumps(orders(cases,names,repeats,seed)))
    assert all(sha(ROOT/x['path'])==x['sha256']for x in cases)
    assert len({x['sha256']for x in cases})==len(cases)
    for n in names:
        z=p['meta'][n]
        assert sha(Path('bin',n+'.exe'))==z['exe'] and sha(Path('src',n+'.cpp'))==z['source']
        assert z['cc']=='gcc14' and z['flags']==FLAGS+['-static','-s'] and not z['diagnostics']
        if n in REF:assert sha(REF[n])==z['source']
        elif n in ARMS:assert sha(Path('variants',n+'_submit.cpp'))==z['source']
        else:assert n=='v16_ab' and sha(Path('solver_submit.cpp'))==z['source']
    positions={r:{n:[0]*len(names)for n in names}for r in range(1,repeats+1)}
    before=Counter();core_counts=Counter();within=defaultdict(list)
    for i,blocks in rr.items():
        assert len(blocks)==repeats
        assert len({x['core']for b in blocks.values()for x in b.values()})==1
        if repeats>1:
            assert list(blocks[1])==list(blocks[2])[::-1]
            assert blocks[1][names[0]]['core']==p['case_cores'][i]
        for rep,b in blocks.items():
            assert set(b)==set(names)
            core_counts[b[names[0]]['core']]+=1
            for j,(arm,row) in enumerate(b.items()):
                assert row['order']==j+1 and row['trace']=='' and row['valid']
                positions[rep][arm][j]+=1
                within[(cases[i]['template'],arm)].append(j)
                for other in list(b)[j+1:]:before[arm,other]+=1
    for rep,table in positions.items():
        assert all(max(counts)-min(counts)<=1 for counts in table.values()),table
    assert all(before[a,b]==before[b,a] for a in names for b in names if a!=b)
    if repeats==1 and len(names)==4:assert all(sorted(x)==[0,1,2,3]for x in within.values())
    assert set(core_counts)==set(CORES)
    return dict(positions=positions,cores=dict(core_counts),same_core=True,repeat_reversed=repeats==2,
        orders={a:{b:before[a,b]for b in names if a!=b}for a in names},sets=sum(core_counts.values()),
        started=p['started'],finished=read(Path('runs',label,'complete.json'))['finished'])

def average(label):
    plan,rr=raw(label)
    data=[]
    for i,x in enumerate(plan['cases']):
        row=dict(label=label,name=x['name'],sha256=x['sha256'],template=x['template'],suite=x['suite'],
                 family=x['family'],locked=x.get('locked',0),repeats=plan['repeats'],core=rr[i][1][plan['names'][0]]['core'])
        for n in plan['names']:
            row[n]=statistics.fmean(b[n]['points'] for b in rr[i].values())
            row[n+'_cpu']=statistics.fmean(b[n]['cpu_s'] for b in rr[i].values())
            row[n+'_order']=rr[i][1][n]['order']
        row['tier']=band(row['v15'])
        data.append(row)
    return data

def estimate(rows,cand,base,clusters='linked'):
    assert rows
    values=[];group=defaultdict(list)
    for r in rows:
        k=r['template']
        if clusters=='separate' and r['suite']=='original':k='orig_'+k
        if clusters=='families' and r['suite']=='alternate':k='alt_family_'+r['family']
        d=r[cand]-r[base]
        values.append(d);group[k].append(d)
    keys=sorted(group)
    sizes=np.array([len(group[k])for k in keys],dtype=np.int64)
    sums=np.array([math.fsum(group[k])for k in keys])
    rng=np.random.default_rng(BOOT_SEED)
    total_samples=[];means=[]
    for offset in range(0,NBOOT,2500):
        idx=rng.integers(len(keys),size=(min(NBOOT-offset,2500),len(keys)))
        x=sums[idx].sum(axis=1)
        total_samples.append(x);means.append(x/sizes[idx].sum(axis=1))
    def ci(t):return np.quantile(np.concatenate(t),[.025,.975]).tolist()
    total=math.fsum(values)
    leave=[(total-v)/(len(values)-l)for l,v in zip(sizes,sums) if len(values)>l]
    return dict(n=len(values),clusters=len(group),base=math.fsum(r[base]for r in rows),candidate=math.fsum(r[cand]for r in rows),
        delta=total,delta_ci=ci(total_samples),mean=statistics.fmean(values),mean_ci=ci(means),median=statistics.median(values),
        wins=sum(d>1.e-10 for d in values),losses=sum(d< -1.e-10 for d in values),ties=sum(abs(d)<=1.e-10 for d in values),
        positive_clusters=int(sum(x>1.e-10 for x in sums)),leave_one_cluster_range=[float(min(leave)),float(max(leave))]if leave else None,
        min=min(values),max=max(values))
def slice_cases(data,suite,tier,ref='v15'):
    return [r for r in data if (suite=='all' or r['suite']==suite or (suite=='generated' and r['suite']!='original')) and (tier=='all' or band(r[ref])==tier)]
def matrix(data,cand,base):
    tabs={}
    for suite in SUITES:
        if suite=='generated' and len(data)==196:continue
        if not slice_cases(data,suite,'all'):continue
        tabs[suite]={}
        for tier in TIERS:
            subset=slice_cases(data,suite,tier)
            if subset:tabs[suite][tier]=estimate(subset,cand,base)
    return tabs
def export_csv(path,rows):
    with Path(path).open('w',newline='',encoding='utf8') as out:
        w=csv.DictWriter(out,fieldnames=list(rows[0]))
        w.writeheader();w.writerows(rows)
def dev_stats():
    q=protocol()['dev']
    checks=confirm_run('dev',DEV,read('inputs/dev/cases.json'),1,q['seed'])
    data=average('dev')
    export_csv('check/dev_cases.csv',data)
    comparisons={}
    for i,n in enumerate(DEV):
        for b in DEV[:i]:
            z=matrix(data,n,b)
            comparisons[n+'-'+b]=z
            row=z['all']['all']
            print(n,'vs',b,'mean',round(row['mean'],6),'CI',np.round(row['mean_ci'],6),'W/L/T',row['wins'],row['losses'],row['ties'],flush=True)
    scores={n:statistics.fmean(r[n]for r in data)for n in DEV}
    cert=read('check/cert_hits.json')['hits']
    eligible=[n for n in ('ab_fast_exact','ab_full')if cert[n]==18]
    assert eligible
    best=eligible[0]
    for n in eligible[1:]:
        if scores[n]>scores[best]+1.e-10:best=n
    first=max(ARMS,key=scores.get)
    if scores['ab_arch']>scores[best]+1.e-10:
        contrast=estimate(data,'ab_arch',best)
        if contrast['mean_ci'][0]>0 or cert['ab_arch']==18:best='ab_arch'
    out=dict(comparisons=comparisons,checks=checks,means=scores,highest=first,winner=best,certified=cert,
             selection=q['selection'],policy_hash=sha(Path('protocol.json')),created=now())
    if Path('check/dev_stats.json').exists():
        prev=read('check/dev_stats.json')
        assert all(prev[k]==v for k,v in json.loads(json.dumps(out)).items() if k!='created')
        return prev
    save('check/dev_stats.json',out,True)
    print('Selected',best,scores,flush=True)
    return out
def screen():
    p=protocol()
    assert not Path('freeze.json').exists() and not Path('inputs/holdout').exists()
    assert read('check/validation.json')['passed']
    assert sha(Path('inputs/dev/cases.json'))==p['dev']['inputs']
    cases=read('inputs/dev/cases.json')
    if not Path('runs/dev/complete.json').exists():
        trial('dev',DEV,cases,seed=p['dev']['seed'],estimate=620)
    dev_stats()
if __name__=='__main__':
    if 'seal_policy' in sys.argv:print(protocol()['utc'])
    else:screen()
