
"""Produce optional stand-alone changes for a maintainer merging into v15."""
import json
from pathlib import Path
from link import HOME
from make import baseline,materialize
from compose import change,apply,sha
def main():
    root=HOME/"modules"
    root.mkdir(exist_ok=True)
    original=baseline()
    mods={"window_projection":"partall","layout":"odd+csr","layout_and_projection":"odd+csr+partall",
          "stable_projection":"tailcsr","stable_layout_and_projection":"odd+csr+tailcsr",
          "tailrank":"tailrank","c4_unannotated":"odd+csr+tailcsr+tailrank"}
    manifest={}
    for name,recipe in mods.items():
        program=materialize(recipe)
        delta=change(original,program)
        assert apply(original,delta)==program
        file=name+".patch"
        (root/file).write_bytes(delta.encode("ascii"))
        manifest[name]=dict(recipe=recipe,file=file,sha256=sha(delta),base=sha(original),target=sha(program))
        print(file,len(delta),sha(program))
    (root/"independent.json").write_bytes((json.dumps(manifest,indent=1)+"\n").encode("ascii"))
if __name__=="__main__":main()
