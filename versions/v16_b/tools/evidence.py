
"""Pool fixed, identical release candidates over distinct pre-registered development panels."""
import contextlib, io, sys
from pool import pooled,repeated_work
from analyze import read,save
def main():
    reports={}
    for name,args in {
        "pc-v15":("combo01:pc","combo02:pc"),
        "tc-v15":("combo02:tc","combo03:tc"),
        "te-v15":("combo02:te","combo03:te"),
        "te-tc":("combo02:te:tc","combo03:te:tc"),
        "pb-v15":("combo01:pb","combo03:pb"),
        "tc-v15_with_screen":("engine02:tc","combo02:tc","combo03:tc"),
        "tc-v15_all":("combo02:tc","combo03:tc","combo04:tc"),
        "c4-v15":("engine02:c4","combo04:c4"),
        "c4-tc":("engine02:c4:tc","combo04:c4:tc"),
    }.items():
        with contextlib.redirect_stdout(io.StringIO()):
            o=pooled("joint_"+name,*args)
        reports[name]=o
        q=o["groups"]["all"]
        print(name,q["n"],round(q["mean"],7),[round(x,7) for x in q["mean_ci95"]],
              "WLT",q["wins"],q["losses"],q["ties"],
              "suites",*(round(o["groups"][k]["mean"],6)for k in ("fresh","alternate")),
              "tiers",*(round(o["groups"][k]["mean"],6)for k in ("low","mid","high")))
    same=repeated_work("same_work","speed05:u2:u0","speed06:u2:u0")
    live=repeated_work("stable_live","live01:lpT:lp0","live02:lpT:lp0","live03:lpT:lp0",mode="rate")
    summary={k:{v:d[v]for v in ("groups","drop_one_template_mean","specs","source_shas")} for k,d in reports.items()}
    save("combined_evidence",dict(scores=summary,stable_speed=same,stable_live=live))
if __name__=="__main__":main()
