"""Aggregate counter-only diagnostics kept separate from uninstrumented score trials."""
import collections, json, statistics as st, sys
from pathlib import Path
HERE=Path(__file__).resolve().parents[1]/"results"
def load(label):return json.loads((HERE/(label+".json")).read_bytes())
def save(label,x):(HERE/(label+"_signals.json")).write_bytes((json.dumps(x,indent=1)+"\n").encode())
def audit(label):
    d=load(label)
    names="entry accepted forward inverse rejected_state terminals multi final op2 forks runner_better restored disagreement anti_pulses focused multi_loss multi_rise heat_crossed records unused".split()
    data={}
    for arm in d["names"]:
        rows=[r for x in d["rows"] for r in x["runs"] if r["name"]==arm]
        counts=collections.Counter()
        for row in rows:
            p=[l.split()[1:] for l in row["stderr"].splitlines() if l.startswith("STATE ")]
            assert len(p)==1 and row["valid"],(row["name"],row["stderr"][:300])
            counts.update(dict(zip(names,map(int,p[0]),strict=True)))
        data[arm]=dict(counts)
        data[arm]["state_checks"]=sum(counts[k]for k in ("entry","accepted","forward","inverse","rejected_state","final"))+counts["records"]
        print(arm,data[arm])
    trace=[]
    differences=[]
    for row in d["rows"]:
        sig={r["name"]:[l for l in r["stderr"].splitlines() if l.startswith("TRACE ")] for r in row["runs"]}
        if any(sig.values()):
            traced=sig[d["names"][0]]
            trace.extend([list(map(int,line.split()[1:6])) for line in traced])
            bad=[k for k,v in sig.items() if v!=traced]
            if bad:differences.append(dict(case=row["case"]["name"],versions=bad))
    if trace:
        totals={k:sum(t[i] for t in trace)for i,k in enumerate(["sample_words","rotations","offsets","moves","acceptance_words"])}
        assert totals["acceptance_words"]==3*data[d["names"][0]]["op2"]
        result=dict(passes=len(trace),inputs=len(d["rows"]),comparisons=len(d["rows"])*(len(d["names"])-1),
                    arms=d["names"],totals=totals,mismatches=differences)
        print("trace",result if not differences else len(differences))
        (HERE/(label+"_trace.json")).write_bytes((json.dumps(result,indent=1)+"\n").encode())
    save(label,data)
def telemetry(label):
    d=load(label)
    field="progress samples disagreement saturation temperature multiplier floor ceiling shadow spent gap roots waived macro_down downhill macros".split()
    out={}
    for arm in d["names"]:
        rows=[r for x in d["rows"] for r in x["runs"] if r["name"]==arm]
        by_tier=collections.defaultdict(list)
        for r in rows:
            score=r["points"]
            tier="low" if score<30 else "high" if score>48 else "mid"
            by_tier["all"].append(r)
            by_tier[tier].append(r)
            if r["cost"]>.995*r["budget"]:by_tier["near_cap"].append(r)
        out[arm]={}
        for tier,items in by_tier.items():
            phases=collections.defaultdict(list)
            frequency=collections.defaultdict(list)
            for r in items:
                for line in r["stderr"].splitlines():
                    first,*v=line.split()
                    if first=="EPOCH":
                        q=dict(zip(field,map(float,v),strict=True))
                        phases[min(4,int(5*q["progress"]))].append(q)
                    if first=="HEAT":
                        bucket,total,plan,exit,kept,multi,positive=map(int,v)
                        frequency[bucket].append((total,plan,exit,kept,multi,positive))
            table={}
            print(arm,tier,len(items))
            for k,phase in sorted(phases.items()):
                row={key:st.mean(x[key] for x in phase) for key in field}
                row["waived_fraction"]=sum(x["waived"]for x in phase)/max(1,sum(x["downhill"]for x in phase))
                row["macro_rate"]=sum(x["macros"]for x in phase)/max(1,sum(x["roots"]for x in phase))
                table[k]=row
                print(k,*[round(row[p],5) for p in "disagreement saturation multiplier floor ceiling shadow spent gap waived_fraction macro_rate".split()])
            heats={}
            qty=sum(z[0]for seq in frequency.values()for z in seq)
            for k,seq in sorted(frequency.items()):
                total,plan,exit,kept,multi,positive=map(sum,zip(*seq))
                heats[k]=dict(fraction=total/max(1,qty),tried=total,plans=plan,exit=exit/max(1,total),kept=kept/max(1,total),
                              multi=multi/max(1,total),positive=positive/max(1,total))
            if tier=="all":
                for k,y in heats.items():print("heat",4*k,*[round(y[p],5) for p in "fraction exit kept multi positive".split()])
            out[arm][tier]=dict(n=len(items),epochs=table,heat=heats)
    save(label,out)
if __name__=="__main__":globals()[sys.argv[1]](sys.argv[2])
