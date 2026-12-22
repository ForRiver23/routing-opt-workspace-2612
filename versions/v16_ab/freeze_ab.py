"""Commit one development winner and existing binary before either fresh holdout."""
from study import *
from tests_build import code
from validate import cert

def stable_write(p,data):
    p=Path(p)
    if isinstance(data,str):data=data.encode('ascii')
    if p.exists():assert p.read_bytes()==data,p
    else:write(p,data)

def validate_frozen():
    f=read('freeze.json')
    assert all(sha(Path(p))==digest for p,digest in f['artifacts'].items())
    assert sha(SCORER)==f['official_scorer']
    for n,p in REF.items():
        assert f['baselines'][n]==statbytes(p)
    assert statbytes(Path('solver_submit.cpp'))==f['packed']
    assert statbytes(Path('solver.cpp'))==f['readable']
    assert read('check/dev_stats.json')['winner']==f['winner']
    assert f['packed']['bytes_crlf']<65535
    return f

def build_crlf(winner):
    jobs=[]
    for cc in ('gcc14','gcc15','clang'):
        for suf,name in [('_submit','p'),('','r')]:
            data=code(winner+suf).replace('\n','\r\n')
            jobs.append(('selected_crlf_'+cc+name,data,cc))
    names=build_many(jobs,workers=4)
    builds={n:read('bin/'+n+'.json')for n in names}
    assert all(v['diagnostics']==0 for v in builds.values())
    save('check/crlf_builds.json',builds)
    return builds

def select():
    if Path('freeze.json').exists():return validate_frozen()
    d=read('check/dev_stats.json')
    assert not Path('inputs/holdout').exists() and not list(Path('runs').glob('holdout*'))
    assert d['policy_hash']==sha(Path('protocol.json'))
    assert read('check/validation.json')['passed']
    assert read('check/geometry.json')['scan']['missing']==read('check/geometry.json')['scan']['extra']==0
    assert read('runs/dev/complete.json')['answers']==1176
    assert protocol()['utc']<read('runs/dev/plan.json')['started']
    assert [sha(x) for x in REF.values()]==REF_HASHES
    n=d['winner']
    s=code(n);p=code(n+'_submit')
    assert n in ARMS and body(n)==s
    meta=check(n,s,p)
    assert meta==read('check/'+n+'_audit.json')
    assert sha(Path('src/'+n+'.cpp'))==sha(p)==read('bin/'+n+'.json')['source']
    print(now(),'repacking',n,flush=True)
    with cf.ThreadPoolExecutor(2) as pool:
        compiles=pool.submit(build_crlf,n)
        assert pack_cpp(s)==p
        compiles.result()
    stable_write('solver.cpp',s)
    stable_write('solver_submit.cpp',p)
    from price_oracle import conduct_price
    if not Path('check/sanPrice.json').exists():conduct_price()
    prices=read('check/sanPrice.json')
    assert prices['passed'] and prices['solver']==sha(s) and prices['max_parents']==2048
    for src,filename in [(BASE_TEXT,'integration.patch'),((B/'solver.cpp').read_text('ascii'),'against_b.patch')]:
        patch=''.join(difflib.unified_diff(src.splitlines(True),s.splitlines(True),'a/solver.cpp','b/solver.cpp',n=4))
        stable_write(filename,patch)
        prev=0;out=[];lines=src.splitlines(True)
        for pos,a,b in parsepatch(Path(filename)):
            assert prev<=pos and lines[pos:pos+len(a)]==a
            out+=lines[prev:pos]+b
            prev=pos+len(a)
        assert ''.join(out+lines[prev:])==s
    # Use the exact measured PE image, unchanged. Names are aliases only.
    for directory,suf in [('src','.cpp'),('bin','.exe'),('bin','.json')]:
        stable_write(Path(directory,'v16_ab'+suf),Path(directory,n+suf).read_bytes())
    paths=['solver.cpp','solver_submit.cpp','integration.patch','against_b.patch','pack_submit.py',
           'compose.py','bench.py','generate.py','safety.py','stats.py','study.py','validate.py',
           'tests_build.py','integration_checks.py','freeze_ab.py','holdout.py','protocol.json',
           'check/dev_stats.json','check/dev_cases.csv','check/cert_hits.json','check/guard.json',
           'check/geometry.json','check/validation.json','check/parents.json','check/windows_builds.json',
           'check/linux_builds.json','check/crlf_builds.json','check/linux_validation.json',
           'runs/dev/plan.json','runs/dev/complete.json','runs/dev/rows.jsonl',
           'inputs/dev/cases.json','inputs/dev/manifest.json']
    for k in [*FINAL,*ARMS]:
        paths.extend([f'bin/{k}.json',f'bin/{k}.exe',f'src/{k}.cpp'])
    for k in ARMS:
        paths.extend([f'check/{k}_audit.json',f'variants/{k}.cpp',f'variants/{k}_submit.cpp'])
    paths.extend(['check/sanMix.json','check/sanFrontier_certs.json','check/expire_resources.json',
                  'price_oracle.py','check/sanPrice.json','AUDIT.md'])
    obj=dict(version='v16_ab',winner=n,development=d['means'],highest=d['highest'],certified=d['certified'],
        selection=d['selection'],readable=statbytes(s),packed=statbytes(p),unchanged_tested_exe=sha(Path('bin/v16_ab.exe')),
        baselines={name:statbytes(src)for name,src in REF.items()},official_scorer=sha(SCORER),cores=CORES,
        trial=protocol()['final'],artifacts={path:sha(Path(path)) for path in sorted(set(paths))},frozen_utc=now())
    assert obj['packed']['bytes_lf']<obj['packed']['bytes_crlf']<65535
    assert not Path('inputs/holdout').exists() and not Path('check/holdout_plan.json').exists()
    save('freeze.json',obj,True)
    print(now(),'FROZEN',n,sha(Path('freeze.json')),obj['packed'],flush=True)
    return validate_frozen()
if __name__=='__main__':select()
