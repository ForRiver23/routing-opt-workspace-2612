"""Reproducible independent module patches. Only the selected candidate's
source is used for release. Does not inspect or edit anyone else's checkout.
"""
from package_a import *
from phase_two import deep,headstart,polish,selected
from frontier_a import lookup
def variants(name):
    if name in ['headDeep','headDeepPlus']:return 'early', 'deep' if name=='headDeep' else 'deepPlus'
    if name=='bothnetCadence':return 'pool','clock'
    if name=='headCadence':return 'early','clock'
    if name=='earlyOnly':return 'early','none'
    if name=='netCadence':return 'none','clock'
    if name=='netDeep':return 'none','deep'
    raise ValueError(name)
def add(s,front,net):
    if net=='clock':s=selected(s)
    elif net=='deep':s=deep(s)
    elif net=='deepPlus':s=polish(deep(s))
    elif net!='none':raise ValueError(net)
    if front=='early':s=headstart(s)
    elif front=='pool':s=lookup(s)
    elif front!='none':raise ValueError(front)
    return s
def patches(arm):
    front,net=variants(arm)
    before=base()
    both=add(before,front,net)
    assert both==source_for(arm)
    out={}
    for n,s in [('exact',add(before,front,'none')),('archive',add(before,'none',net))]:
        if s==before:continue
        patch=''.join(difflib.unified_diff(before.splitlines(True),s.splitlines(True),'a/solver.cpp','b/solver.cpp',n=3))
        f=Path(n+'.patch')
        write(f,patch)
        out[n]=dict(patch=f.as_posix(),sha256=sha(f),v15_plus_module_sha=sha(s))
    assert tag(both)==READABLE.read_text('ascii')
    save('check/modules.json',dict(arm=arm,entry=front,archive=net,files=out))
    return out
def integrate(path):
    # Optional downstream trial with a locally supplied readable source.
    # Old stages serve as unique sentinels; ambiguous edits fail explicitly.
    s=Path(path).read_text('ascii')
    arm=read('check/materialized.json')['arm']
    changed=add(s,*variants(arm))
    output=Path('tmp')/('composed_'+sha(changed)[:14]+'.cpp')
    if output.exists():assert sha(output)==sha(changed)
    else:write(output,changed)
    print(output.resolve(),sha(output),flush=True)
if __name__=='__main__':
    if len(sys.argv)>1:integrate(sys.argv[1])
    else:print(patches(read('check/materialized.json')['arm']))
