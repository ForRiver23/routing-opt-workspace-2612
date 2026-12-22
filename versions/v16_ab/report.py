"""Write the source manifest, score tables and supporting evidence links."""
from results import *

def signed(v):
    return f'{(v if abs(v)>=5e-9 else 0.):+.5f}'
def interval(x):
    return '['+', '.join(map(signed,x))+']'
def effect(z,field='mean'):
    return signed(z[field])+' '+interval(z[field+'_ci'])
def wlt(z):
    return f"{z['wins']}/{z['losses']}/{z['ties']}"
def human(x):
    return {'v15':'v15','v16_a':'v16-A','v16_b':'v16-B','v16_ab':'v16-AB'}.get(x,x)
def verdict(z):
    lo,hi=z['mean_ci']
    return '区间全为正' if lo>0 else '区间全为负' if hi<0 else '区间包含零'

def paths():
    names=['solver.cpp','solver_submit.cpp','integration.patch','against_b.patch','pack_submit.py','freeze.json',
         'protocol.json','AUDIT.md','case_results.csv','comparison.html','README.md',
         'check/parents.json','check/validation.json','check/windows_builds.json','check/linux_builds.json',
         'check/crlf_builds.json','check/linux_validation.json','check/geometry.json','check/guard.json',
         'check/cert_hits.json','check/sanPrice.json','check/sanMix.json','check/sanFrontier_certs.json',
         'check/dev_stats.json','check/dev_cases.csv','check/linux_dev.json','check/holdout_stats.json',
         'check/holdout_original_hits.json','check/holdout_plan.json','check/holdout_new_order.json',
         'check/linux_stress.json','check/linux_stress_raw.json','check/sampling.json','check/sampling_raw.json',
         'check/linux_equivalence.json',
         'check/holdout_original_order.json','inputs/dev/cases.json','inputs/dev/manifest.json',
         'inputs/holdout/cases.json','inputs/holdout/manifest.json',
         'runs/linux_dev/plan.json','runs/linux_dev/raw.json','runs/linux_dev/scored.json']
    names.extend([p.as_posix()for p in Path('.').glob('*.py')])
    names.extend([p.as_posix()for p in Path('tools').glob('*.py')])
    for label in ['dev','holdout_new','holdout_original']:
        names.extend(f'runs/{label}/{suffix}'for suffix in ['plan.json','rows.jsonl','complete.json'])
        names.append('check/'+label+'_replay.json')
    names.extend('check/'+n+'_audit.json'for n in ARMS)
    return sorted(set(names))

def chart(stats):
    pairs=stats['groups']
    values=[(b,pairs[b]['all']['all'])for b in REF]
    lower=min([0]+[z['mean_ci'][0]for b,z in values])
    upper=max([0]+[z['mean_ci'][1]for b,z in values])
    pad=(upper-lower)*.07
    left=lower-pad;right=upper+pad
    def pct(x):return f'{100*(x-left)/(right-left):.4f}%'
    bars=[]
    for b,z in values:
        lo,hi=z['mean_ci']
        width=f'{100*(hi-lo)/(right-left):.4f}%'
        bars.append(f'''<section><b>vs {human(b)}</b>
        <div class="plot" aria-hidden="true"><div class="zero" style="left:{pct(0)}"></div>
        <div class="ci" style="left:{pct(lo)};width:{width}"></div>
        <div class="dot" style="left:{pct(z['mean'])}"></div></div>
        <div class="value"><strong>{signed(z['mean'])}</strong><span>{interval(z['mean_ci'])}</span></div></section>''')
    layout='''<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
    <style>
    *{box-sizing:border-box}body,html{margin:0;padding:0;color:var(--foreground);font-family:var(--font-sans);font-size:14px}
    header,footer{line-height:1.4}header{font-weight:600;margin-bottom:6px}footer{margin-top:10px;font-size:12px;opacity:.78}
    section{display:grid;grid-template-columns:76px minmax(70px,1fr) 166px;gap:14px;align-items:center;min-height:56px;border-top:1px solid var(--border)}
    .plot{position:relative;height:48px;background:linear-gradient(to bottom,transparent 49%,var(--border) 49% 51%,transparent 51%)}
    .ci,.dot,.zero{position:absolute}.zero{height:100%;border-left:1px dashed var(--muted-foreground);opacity:.9}
    .ci{height:3px;top:calc(50% - 1.5px);background:var(--chart-1)}
    .ci:before,.ci:after{position:absolute;top:-4px;height:11px;width:2px;background:var(--chart-1);content:""}.ci:before{left:0}.ci:after{right:0}
    .dot{top:50%;transform:translate(-50%,-50%);width:11px;height:11px;border-radius:50%;background:var(--chart-1);box-shadow:0 0 0 1.5px var(--background)}
    .value{font-variant-numeric:tabular-nums;font-family:var(--font-mono);text-align:right}.value strong,.value span{display:block}.value span{font-size:12px;opacity:.8;margin-top:3px}
    @media(max-width:520px){section{grid-template-columns:78px 1fr;gap:0 7px;padding:8px 0 2px}.value{grid-column:2}.plot{grid-column:1/3;grid-row:2;height:34px}.value strong,.value span{display:inline}.value strong{margin-right:8px}}
    </style></head><body><header>Mean points gained by v16-AB per input</header>'''
    out=layout+'\n'.join(bars)+'''<footer>252 inputs · 80 template clusters · 95% bootstrap intervals<br>Dashed line marks zero. Each original input counts once after averaging two runs.</footer></body></html>'''
    # Preserve the host palette. In a standalone viewer, use its current ink.
    for k,v in [('chart-1','currentColor'),('muted-foreground','currentColor'),('border','color-mix(in srgb,currentColor 20%,transparent)'),
                ('font-sans','system-ui'),('font-mono','monospace')]:
        out=out.replace('var(--'+k+')','var(--'+k+','+v+')')
    Path('comparison.html').write_bytes(out.encode('utf8'))

def publish():
    from report_text import readme
    f=validate_frozen()
    stats=read('check/holdout_stats.json')
    dev=read('check/dev_stats.json')
    linux=read('check/linux_dev.json')
    stress=read('check/linux_stress.json')
    coverage=read('check/sampling.json')
    assert stats['winner']==dev['winner']==f['winner']
    assert stats['freeze_sha256']==sha(Path('freeze.json'))
    assert linux['answers']==784 and linux['official'] and linux['independent']
    replays={label:read('check/'+label+'_replay.json')for label in ['dev','holdout_new','holdout_original']}
    assert [x['permutations']for x in replays.values()]==[1176,784,448]
    chart(stats)
    readme(f,stats,dev,linux)
    top=dict(release='v16_ab',candidate=f['winner'],local_only=True,submitted=False,freeze_utc=f['frozen_utc'],
             **f['packed'],readable=f['readable'],packed=f['packed'],baseline_submissions=f['baselines'],
             margin_crlf=65535-f['packed']['bytes_crlf'],freeze_sha256=stats['freeze_sha256'],
             development=dev,linux_dev=linux,guard=read('check/guard.json')['summary'],sampling=coverage['summary'],
             extra_target={k:v for k,v in stress.items()if k not in ['rows','cases']},
             linux_equivalence=read('check/linux_equivalence.json')['eq'],
             holdout=stats,head_to_head=stats['groups'],certified_hits=stats['certified'],certified_per_arm=36,
             validation=read('check/validation.json'),official_replays=replays,
             compiler_versions={k:read('bin/'+f['winner']+'_'+k+'r.json')['version']for k in ['gcc14','gcc15','clang']},
             linux_version=read('check/linux_builds.json')[f['winner']]['version'],
             provenance=read('check/parents.json'),artifacts={p:sha(Path(p))for p in paths()},created_utc=now())
    save('release.json',top)
    print('published',top['candidate'],top['sha256'],top['bytes_crlf'],sha(Path('release.json')),flush=True)
if __name__=='__main__':publish()
