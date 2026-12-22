"""Rebuild the exact candidate-enumeration loops from each source in a standalone checker.
Suppress prefetch and the separately tested offset operation only. Never rewrite bounds.
"""
from pathlib import Path
import hashlib, re

def methods(s,name):
    start=s.index("                        if (pv == cu + 1) continue;",s.index("                    uint64_t tried = 0;"))
    end=s.index("\n                    }\n                    if (depth) {\n                        int cap = 7;",start)
    block=s[start:end]
    assert block.count("__builtin_prefetch")==2
    block="\n".join(l for l in block.splitlines() if "__builtin_prefetch" not in l)
    p=block.index("                        if (plan && !depth) {")
    q=block.index("                        if (pv > cu + 1) {",p)
    assert block[p:q].count("offset_try(")==2
    block=block[:p]+block[q:]
    assert block.count("consider(")==5
    begin=s.index("                        int lo = std::max(c + 1 - cap, 1);",end)
    end=s.index("\n                    }\n                    // Compare the observed repair",begin)
    local=s[begin:end]
    assert local.count("consider(")==1
    # The other, Op 4, path uses the identical two loop headers and stopping conditions.
    op4=s.index("                // Op 4 (13/128)",end)
    left=local[local.index("for (int b = c + 1;"):local.index("consider(")]
    right=s[s.index("for (int b = c + 1;",op4):s.index("int64_t dC, dG, dE;",op4)]
    assert left.split()==right.split()
    return ("""
    template<class Emit>
    void join_TAG(const Solver::State& st, int cu, int pv, const Emit& consider) const {
        do {
@CORE@
        } while (false);
    }
    template<class Emit>
    void local_TAG(const Solver::State& st, int c, int cap, const Emit& consider) const {
@LOCAL@
    }
""".replace("_TAG","_"+name).replace("@CORE@",block).replace("@LOCAL@",local))

def compose(base,selected,template):
    bodies=methods(base,"old")+methods(selected,"new")
    content=template.replace("@METHODS@",bodies)
    assert "@" not in content
    return content

if __name__=="__main__":
    from make import baseline,materialize
    from seal import source
    template=Path("tools/scan_replay.cpp.in").read_text("ascii")
    for opt in ("","+elastic","+tailrank"):
        candidate=source("odd+csr+tailcsr"+opt)
        text=compose(baseline(),candidate,template)
        print(opt or "engine",len(text),hashlib.sha256(text.encode("ascii")).hexdigest())
