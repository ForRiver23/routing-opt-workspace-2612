"""Verify the frozen files and all statistical claims, without launching a solver."""
from report import *
def verify():
    released=read('release.json')
    f=validate_frozen()
    z=released['holdout']
    assert set(released['artifacts'])==set(paths())
    assert all(sha(Path(k))==digest for k,digest in released['artifacts'].items())
    assert sha(Path('freeze.json'))==released['freeze_sha256']==z['freeze_sha256']
    assert f['packed']==released['packed']==statbytes(Path('solver_submit.cpp'))
    assert f['readable']==released['readable']==statbytes(Path('solver.cpp'))
    assert f['winner']==released['candidate']==read('check/dev_stats.json')['winner']
    assert released['packed']['bytes_crlf']<65535
    assert f['packed']=={k:released[k] for k in f['packed']}
    assert f['packed']['sha256']==sha(Path('src/v16_ab.cpp'))
    assert f['unchanged_tested_exe']==sha(Path('bin/v16_ab.exe'))
    assert body(f['winner'])==Path('solver.cpp').read_text('ascii')
    check(f['winner'],Path('solver.cpp').read_text('ascii'),Path('solver_submit.cpp').read_text('ascii'))
    for label,source in [('integration.patch',BASE_TEXT),('against_b.patch',(B/'solver.cpp').read_text('ascii'))]:
        prev=0;out=[];lines=source.splitlines(True)
        for pos,a,b in parsepatch(Path(label)):
            assert prev<=pos and lines[pos:pos+len(a)]==a
            out+=lines[prev:pos]+b
            prev=pos+len(a)
        assert sha(''.join(out+lines[prev:]))==f['readable']['sha256']
    for name in ['windows_builds','crlf_builds']:
        for k,v in read('check/'+name+'.json').items():
            assert v['diagnostics']==0
            assert sha(Path('bin',k+'.exe'))==v['exe'] and sha(Path('src',k+'.cpp'))==v['source']
    assert z==read('check/holdout_stats.json')
    assert z['groups']==released['head_to_head']
    assert z['exposure']==check_exposure()
    plans=read('check/holdout_plan.json')
    assert plans['freeze']==sha(Path('freeze.json'))
    assert f['frozen_utc']<plans['locked_utc']<read('inputs/holdout/manifest.json')['generated']
    dev=read('check/dev_stats.json')
    assert dev==released['development']
    assert dev['policy_hash']==sha(Path('protocol.json'))
    assert protocol()['utc']<dev['checks']['started']<dev['checks']['finished']<f['frozen_utc']
    proof={x['sha256']:x for x in read(V15/'certification/independent.json')['proofs']}
    hits=Counter()
    counts=Counter()
    holdout_rows=[]
    integer_score_totals=Counter()
    for label,names,cases,repeats,seed in [
        ('dev',DEV,read('inputs/dev/cases.json'),1,protocol()['dev']['seed']),
        ('holdout_new',FINAL,read('inputs/holdout/cases.json'),1,plans['new_seed']),
        ('holdout_original',FINAL,original(),2,plans['original_seed'])]:
        checked=confirm_run(label,names,cases,repeats,seed)
        record=dev['checks']if label=='dev'else z['orders'][label]
        assert json.loads(json.dumps(checked))==record
        replay_log=released['official_replays'][label]
        assert replay_log['permutations']==len(names)*len(cases)*repeats
        assert replay_log['raw']==sha(Path('runs',label,'rows.jsonl'))
        assert replay_log['scorer']==sha(SCORER)
        if label=='dev':continue
        p,rr=raw(label)
        for i,x in enumerate(cases):
            path=ROOT/x['path']
            answers=[r for block in rr[i].values()for r in block.values()]
            audit.check(path,answers)
            independent_high_precision(path,answers)
            for row in answers:
                counts[row['version']]+=1
                integer_score_totals[row['version']]+=round(10**10*row['points'])*(2//repeats)
                if x['locked']:
                    opt=proof[x['sha256']]
                    actual=[round(row['G']*1000),round(row['E']*1000),row['cost']]
                    expect=[opt[k]for k in ['gain','risk','cost']]
                    hits[row['version']]+=int(actual==expect)
        holdout_rows+=average(label)
    assert hits==z['certified']==released['certified_hits']
    assert counts=={k:308 for k in FINAL}
    assert len(holdout_rows)==252 and sum(counts.values())==1232
    csv_data=list(csv.DictReader(Path('case_results.csv').open(encoding='utf8')))
    assert len(csv_data)==252
    for row,stored in zip(holdout_rows,csv_data,strict=True):
        assert all(str(v)==stored[k]for k,v in row.items())
        for b in REF:assert float(stored['delta_vs_'+b])==row['v16_ab']-row[b]
    dev_rows=average('dev')
    for k in DEV:
        assert statistics.fmean(x[k]for x in dev_rows)==dev['means'][k]
    assert f['winner'] in ARMS
    lead=max(ARMS,key=dev['means'].get)
    assert lead==dev['highest']
    best=max([n for n in ('ab_fast_exact','ab_full') if dev['certified'][n]==18],key=dev['means'].get)
    if lead=='ab_arch' and (dev['certified'][lead]==18 or estimate(dev_rows,lead,best)['mean_ci'][0]>0):
        best=lead
    assert best==f['winner']
    for b in REF:
        # Reconstruct the reported differences from integer-scaled official
        # scores and replication counts independently of the float summary.
        exact_total=Decimal(integer_score_totals['v16_ab']-integer_score_totals[b])/(2*10**10)
        tab=matrix(holdout_rows,'v16_ab',b)
        assert tab==z['groups'][b]
        assert abs(float(exact_total)-tab['all']['all']['delta'])<1e-9
        assert json.loads(json.dumps(sensitivity(holdout_rows,b)))==z['sensitivity'][b]
        assert tab['all']['all']['clusters']==80
        assert sum(tab['all'][k]['n']for k in TIERS[1:])==252
        assert abs(sum(tab[k]['all']['delta']for k in ['fresh','alternate','original'])-float(exact_total))<1.e-9
        print(human(b),effect(tab['all']['all'],'delta'),effect(tab['all']['all']),wlt(tab['all']['all']))
    assert time_data(['holdout_new','holdout_original'])==z['resources']
    for md in ('README.md','AUDIT.md'):
        for link in re.findall(r'\]\(([^)]+)\)',Path(md).read_text('utf8')):
            assert Path(link.split('#')[0]).is_file(),link
    assert read('check/linux_stress.json')['verified']==54 and read('check/sampling.json')['validated']==98
    assert released['extra_target']['tested']==f['packed']['sha256']
    eq=released['linux_equivalence']
    assert [x['source']for x in eq]==[f['packed'][k] for k in ['sha256','sha256_crlf']]
    assert eq[0]['expanded']==eq[1]['expanded'] and eq[0]['assembly']==eq[1]['assembly']
    assert read('check/sanPrice.json')['solver']==f['readable']['sha256']
    assert all(sha(Path(k))==digest for k,digest in released['artifacts'].items())
    print('Verified',released['candidate'],len(released['artifacts']),'artifacts',dict(counts),dict(hits),now(),flush=True)
if __name__=='__main__':verify()
