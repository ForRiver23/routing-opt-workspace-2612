
"""Recreate the per-module diffs or import selected modules into a read-only compatible solver."""
import argparse,hashlib,json,re,difflib
from pathlib import Path
from make import baseline,materialize,recipes
from seal import verify,source
from link import HOME

def sha(s):return hashlib.sha256(s.encode("ascii")).hexdigest()
def change(a,b):
    return "".join(difflib.unified_diff(a.splitlines(keepends=True),b.splitlines(keepends=True),n=4,
                                      fromfile="a/solver.cpp",tofile="b/solver.cpp"))
def apply(a,diff):
    lines=a.splitlines(keepends=True)
    patch=diff.splitlines(keepends=True)
    assert patch[:2]==["--- a/solver.cpp\n","+++ b/solver.cpp\n"]
    out=[]
    cursor=0
    pos=2
    while pos<len(patch):
        match=re.fullmatch(r"@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@\n",patch[pos])
        assert match,patch[pos]
        src,sl,dst,dl=(int(x or 1)for x in match.groups())
        assert src-1>=cursor
        out+=lines[cursor:src-1]
        cursor=src-1
        assert len(out)==dst-1
        pos+=1
        while pos<len(patch) and not patch[pos].startswith("@@"):
            sign,body=patch[pos][0],patch[pos][1:]
            if sign in (" ","-"):
                assert lines[cursor]==body
                cursor+=1
            if sign in (" ","+"):out.append(body)
            pos+=1
        assert cursor==src-1+sl and len(out)==dst-1+dl
    return "".join(out+lines[cursor:])
def write_modules(seal):
    folder=HOME/"modules"
    folder.mkdir(exist_ok=True)
    base=current=baseline()
    spec=[]
    for i,part in enumerate(seal["recipe"].split("+"),1):
        next_source=recipes(current,part)
        patch=change(current,next_source)
        assert apply(current,patch)==next_source
        name=f"{i:02d}-{part}.patch"
        (folder/name).write_bytes(patch.encode("ascii"))
        spec.append(dict(part=part,file=name,original_sha256=sha(current),applied_sha256=sha(next_source),
                         bytes=len(patch),sha256=sha(patch),hunks=patch.count("\n@@ -")))
        current=next_source
    final=source(seal["recipe"])
    assert sha(current)==seal["dev_sha256"]
    assert sha(final)==seal["readable"]["sha256"]
    combined=(HOME/"track_b.patch").read_text("ascii")
    assert apply(base,combined)==final and sha(combined)==seal["patch"]
    notes=change(current,final)
    assert apply(current,notes)==final
    (folder/"annotations.patch").write_bytes(notes.encode("ascii"))
    record=dict(ordered=spec,annotations=dict(file="annotations.patch",sha256=sha(notes)),
                release_sha256=sha(final),combined_sha256=sha(combined))
    (folder/"modules.json").write_bytes((json.dumps(record,indent=1)+"\n").encode())
    print("verified",len(spec),"component patches and combined release diff")
def overlay(path,selection,seal):
    # Never write to the donor or its checkout. Fail closed if a source anchor changed.
    raw=path.resolve().read_text("ascii")
    assert "constexpr int MAXN = 512;" in raw
    names=seal["recipe"].split("+")
    if selection:
        wanted=selection.split("+")
        assert sorted(set(wanted))==sorted(wanted) and set(wanted)<=set(names)
        names=[x for x in names if x in wanted]
    for part in names:raw=recipes(raw,part)
    output=(HOME/"tmp"/"combined_candidate.cpp").resolve()
    assert output.is_relative_to((HOME/"tmp").resolve()) and output!=path.resolve()
    if output.exists() and output.read_bytes()!=raw.encode("ascii"):
        raise RuntimeError("tmp/combined_candidate.cpp already exists with a different result")
    output.write_bytes(raw.encode("ascii"))
    print(output,sha(raw),"+".join(names))
def main():
    p=argparse.ArgumentParser()
    p.add_argument("--source",type=Path)
    p.add_argument("--parts")
    ns=p.parse_args()
    seal=verify()
    if ns.source:overlay(ns.source,ns.parts,seal)
    else:
        assert not ns.parts
        write_modules(seal)
if __name__=="__main__":main()
