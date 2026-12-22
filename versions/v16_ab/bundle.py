"""Portable sources and score evidence. The full local workspace retains inputs and executable images."""
from report import *
import zipfile
def bundle():
    released=read('release.json')
    f=validate_frozen()
    payload=set(released['artifacts'])|{'release.json'}
    payload.update(p for p in f['artifacts'] if not p.endswith('.exe'))
    for lab in released['validation']['end_to_end']:
        payload.update('runs/'+lab+'/'+f for f in ('plan.json','complete.json','rows.jsonl'))
    payload.update(p.as_posix()for p in Path('check').glob('*.json'))
    payload.update(p.as_posix()for p in Path('variants').glob('*.cpp'))
    hashes={k:sha(Path(k))for k in sorted(payload)}
    archive=Path('v16_AB_release.zip')
    with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED,compresslevel=6) as z:
        for p in hashes:
            assert HOME in Path(p).resolve().parents
            z.write(p,p)
        z.writestr('SHA256SUMS',''.join(f'{v}  {p}\n'for p,v in hashes.items()))
    with zipfile.ZipFile(archive) as z:
        assert z.testzip() is None and set(z.namelist())==payload|{'SHA256SUMS'}
        for p,digest in hashes.items():assert sha(z.read(p))==digest
        assert sha(z.read('solver_submit.cpp'))==released['sha256']
    write('SHA256SUMS',''.join(f'{sha(Path(v))}  {v}\n'for v in ('solver.cpp','solver_submit.cpp','freeze.json','release.json','README.md','v16_AB_release.zip')))
    print('Verified archive',archive.stat().st_size,len(hashes),sha(archive))
if __name__=='__main__':bundle()
