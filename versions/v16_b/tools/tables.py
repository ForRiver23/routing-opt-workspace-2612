
"""Make the exhaustive table from reviewed raw records. The main README discusses the decision."""
from pathlib import Path
from ledger import verify_all,fopen
from link import HOME
from analyze import read,RESULTS
def fld(value,speed=False):return f"{value:.5f}" if speed else f"{value:+.5f}"
def ci95(values,speed=False):return "["+", ".join(fld(x,speed) for x in values)+"]"
def render(ledger):
    lines=["# v16 B 全部试验明细","",
      "表内正的分差表示候选更高。固定工作量与真实计时的速率比超过 1 表示候选更快。每一对共享同一输入及物理核。各表区间均以模板为簇。真实得分与计数诊断分开统计。低、中、高三档按同一输入上本批第一版本的得分划分。全部正式得分表的第一版本均为 v15 提交包。筛选区间没有校正多重比较，结论以冻结后的汇总表为准。",""]
    names=ledger["variants"]
    names["v15"]["recipe"]="v15 提交包"
    if "frozen" in names:names["frozen"]["recipe"]="v16 B 提交包"
    for label,batch in ledger["batches"].items():
        mode=batch["mode"]
        title={"diagnostic":"状态与计数检查","match":"固定工作量","rate":"真实计时吞吐","score":"正式计时得分"}[mode]
        name=batch["panel"]
        panel=ledger["panels"][name]
        first=panel["start"]
        last=first+panel["qty"]-1
        lines+=["## "+label+" · "+title,"",
           f"批号 {first}–{last}，{batch['n']} 个输入，{batch['outputs']} 份有效答案。顺序种子 {batch['order_seed']}，用时 {batch['duration_sec']:.1f} 秒。"
           +f"[原始记录](results/{label}.json) · [输入散列](results/{name}.json)","",
           "| 代号 | 源码改动 |", "|---|---|"]
        for arm in batch["arms"]:
            recipe=names[arm]["recipe"]
            if arm not in ("v15","frozen"):
                r=fopen(HOME/"src"/(arm+".json"))
                if r["clock"]:recipe+=f" · 每次主计时检查 {r['clock']} μs"
                arm=f"[{arm}](src/{arm}.json)"
            lines.append(f"| {arm} | {recipe} |")
        lines.append("")
        if mode=="diagnostic":
            lines+=["[计数汇总](results/"+label+"_signals.json)",""]
            if (RESULTS/(label+"_trace.json")).is_file():
                stats=read(label+"_trace")
                lines+=[f"[事件校验](results/{label}_trace.json)覆盖 {stats['passes']} 轮退火、{stats['totals']['rotations']:,} 次旋转或等长块交换候选、{stats['totals']['offsets']:,} 次合法偏移候选，轨迹不匹配的输入数为 {len(stats['mismatches'])}。",""]
            continue
        speed=mode in ("match","rate")
        head="倍率" if speed else "例均分差"
        lines+=[f"[分组数据](results/{label}_stats.json)","",
                f"| 候选 − 对照 | {head} | 95% 区间 | 胜 / 负 / 平 | 低 | 中 | 高 | 主生成 | 备用 |"+(" 轨迹差异 |" if mode=="match" else ""),
                "|---|---:|---:|---:|---:|---:|---:|---:|---:|"+("---:|"if mode=="match" else "")]
        for name,q in batch["comparisons"].items():
            test,base=name.split("-")
            ns=" / ".join(map(str,q["wlt"]))
            terms=[f"[{test} / {base}](results/{label}_{test}_{base}.csv)",fld(q["estimate"],speed),ci95(q["ci95"],speed),ns]
            for field,bins in (("tiers",("low","mid","high")),("suites",("fresh","alternate"))):
                for g in bins:terms.append(fld(q[field][g],speed) if g in q[field] else "—")
            if mode=="match":terms+=[str(q["mismatches"])]
            lines+=["| "+" | ".join(terms)+" |"]
        if label=="holdout":lines+=["","原始输入 56 例的单独结果及交叉分层见[冻结比较明细](results/holdout_stats.json)。"]
        lines.append("")
    (HOME/"TRIALS.md").write_bytes(("\n".join(lines)+"\n").encode("utf8"))
if __name__=="__main__":render(verify_all((RESULTS/"holdout.json").exists()))
