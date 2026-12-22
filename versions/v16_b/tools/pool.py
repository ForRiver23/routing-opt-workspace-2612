
"""Combine prerelease paired estimates without treating extra seeds as new templates."""
from analyze import read,save,audit,summary,subgroups,passes,RESULTS
import csv,json,sys,math,statistics,collections

def load_pairs(label,test,base="v15",speed=False):
    d=read(label)
    assert d["names"][0]==base or base in d["names"]
    assert d["repeats"]==1
    scores=audit(d)
    pairs=[]
    for i,x in enumerate(d["rows"]):
        a=scores[i,base]
        b=scores[i,test]
        case=x["case"]
        order=[q["name"] for q in x["runs"]]
        g=case["suite"]
        s=scores[i,d["names"][0]]["points"]
        if speed:
            ps=[max(passes(r),key=lambda t:float(t[1]),default=None)for r in (a,b)]
            if any(not p or float(p[1])<=1 or not int(p[8]) for p in ps):continue
            value=[int(p[8])/float(p[2]) for p in ps]
            delta=math.log(value[1]/value[0])
        else:
            value=[a["points"],b["points"]]
            delta=value[1]-value[0]
        pairs.append(dict(label=label,sha256=case["sha256"],suite=g,template=case["template"],name=case["name"],
                     base_name=base,test_name=test,base=value[0],test=value[1],delta=delta,
                     first=order.index(test)<order.index(base),core=x["core"],budget_use=a["cost"]/a["budget"],
                     tier="low" if s<30 else "high" if s>48 else "mid"))
    return pairs

def pooled(out,*specs):
    rows=[]
    signatures=set()
    for spec in specs:
        label,test,*control=spec.split(":")
        assert label!="holdout" and not label.startswith("final")
        base=control[0] if control else "v15"
        r=read(label)
        signatures.add((r["meta"][base]["source_sha"],r["meta"][test]["source_sha"]))
        rows+=load_pairs(label,test,base)
    assert len({r["sha256"] for r in rows})==len(rows)
    assert len(signatures)==1
    obj=robust(rows,True)
    obj["specs"]=specs
    obj["source_shas"]=list(next(iter(signatures)))
    save(out,obj)
    for k in ("all","fresh","alternate","low","mid","high"):
        q=obj["groups"][k]
        print(k,q["n"],f"{q['mean']:+.5f}",*(f"{x:+.5f}" for x in q["mean_ci95"]))
    return obj

def robust(rows,development=False):
    groups=subgroups(rows,True)
    for k in ("first","last"):groups["test_"+k]=[q for q in rows if q["first"]==(k=="first")]
    if not development:groups["generated"]=[r for r in rows if r["suite"]!="original"]
    by_cluster=collections.defaultdict(list)
    by_core=collections.defaultdict(list)
    for row in rows:
        by_cluster[row["suite"],row["template"]].append(row["delta"])
        by_core[row["core"]].append(row["delta"])
    total=math.fsum(r["delta"]for r in rows)
    without={f"{s}/{t}":(total-math.fsum(v))/(len(rows)-len(v))for (s,t),v in by_cluster.items()}
    return dict(groups={k:summary(g) for k,g in groups.items() if g},
                drop_one_template_mean=dict(minimum=min(without.values()),maximum=max(without.values()),
                    worst_omission=min(without,key=without.get),best_omission=max(without,key=without.get)),
                median_cluster=statistics.median(statistics.mean(v) for v in by_cluster.values()),
                better_clusters=sum(sum(v)>1e-10 for v in by_cluster.values()),
                worse_clusters=sum(sum(v)<-1e-10 for v in by_cluster.values()),
                templates={f"{s}/{t}":dict(n=len(v),mean=statistics.mean(v),net=math.fsum(v)) for (s,t),v in by_cluster.items()},
                logical_cores={str(c):dict(n=len(v),mean=statistics.mean(v),net=math.fsum(v)) for c,v in by_core.items()})

def repeated_work(out,*specs,mode="match"):
    rows=[]
    signatures=set()
    assert mode in ("match","rate")
    excluded=[]
    for spec in specs:
        label,test,base=spec.split(":")
        r=read(label)
        stats=read(label+"_stats")["pairs"][test+"-"+base]
        assert stats["mode"]==mode and not stats["mismatches"]
        if mode=="match":assert not stats["no_main"]
        excluded.extend((label,i,j) for i,j in stats["no_main"])
        signatures.add((r["meta"][base]["source_sha"],r["meta"][test]["source_sha"]))
        rows+=load_pairs(label,test,base,True)
    assert len({r["sha256"] for r in rows})==len(rows) and len(signatures)==1
    data={k:summary(g,True) for k,g in subgroups(rows,True).items()}
    info=dict(specs=specs,mode=mode,source_shas=list(next(iter(signatures))),mismatches=[],no_main=excluded,groups=data)
    save(out,info)
    for k in ("all","fresh","alternate","low","mid","high"):
        m=data[k]
        print(k,m["n"],round(m["geo"],6),[round(x,6)for x in m["geo_ci95"]])
    return info
def final():
    rows=load_pairs("holdout","frozen")
    assert len(rows)==252
    result=robust(rows)
    assert result["groups"]["all"]==read("holdout_stats")["pairs"]["frozen-v15"]["groups"]["all"]
    assert result["groups"]["test_first"]["n"]==126
    assert result["groups"]["test_last"]["n"]==126
    # Secondary robustness check only. The primary analysis retains the original
    # 56 regression cases as its own stratum as specified before the freeze.
    joint=[]
    coarse=[]
    coarse_new=[]
    matched=set()
    for row in rows:
        again=dict(row)
        if row["suite"]=="original" and row["name"].startswith("real"):
            tag=row["name"].split("_",1)[0]
            assert tag in {f"real{i:02d}" for i in range(1,26)} and tag not in matched
            matched.add(tag)
            again.update(suite="fresh",template=tag)
        joint.append(again)
        family=dict(again)
        if row["suite"]=="alternate":
            idx=int(row["template"][3:])-1
            assert 0<=idx<24
            family["template"]="family"+str(idx//4)
        coarse.append(family)
        if row["suite"]!="original":coarse_new.append(family)
    assert len(matched)==25
    alt={"linked_originals":summary(joint),"linked_and_alt_families":summary(coarse),
         "generated_alt_families":summary(coarse_new)}
    for (key,stats),count in zip(alt.items(),(80,62,31),strict=True):
        target=result["groups"]["generated" if key.startswith("generated_") else "all"]
        assert stats["clusters"]==count and stats["mean"]==target["mean"]
        print("sensitivity",key,count,stats["mean_ci95"])
    result["alternative_clustering"]=alt
    save("holdout_sensitivity",result)
    for name in ("all","generated","test_first","test_last"):
        row=result["groups"][name]
        print(name,row["n"],row["mean"],row["mean_ci95"])
    print("leave one out",result["drop_one_template_mean"])
if __name__=="__main__":
    if sys.argv[1]=="final":final()
    elif sys.argv[1]=="speed":repeated_work(*sys.argv[2:])
    else:pooled(*sys.argv[1:])
