
"""Render the short technical handoff from the verified release record."""
import json,sys,math
from pathlib import Path
from link import HOME
from analyze import read
from ledger import fopen

def s(x):return f"{x:+.5f}"
def span(x,speed=False):
    a,b=x
    return f"[{a:.5f}, {b:.5f}]" if speed else f"[{s(a)}, {s(b)}]"
def wlt(q):return " / ".join(map(str,[q["wins"],q["losses"],q["ties"]]))
def comparison(q):return s(q["mean"])+" "+span(q["mean_ci95"])
def stat(label,key):
    q=read(label+"_stats")["pairs"][key]
    return q["groups"]["all"]
def tabular(groups):
    lines=["| 分组 | 输入 / 簇 | v15 均分 | 候选均分 | 例均差及 95% 区间 | 净差 | 胜 / 负 / 平 |",
           "|---|---:|---:|---:|---:|---:|---:|"]
    for label,q in groups:
        lines.append(f"| {label} | {q['n']} / {q['clusters']} | {q['base_mean']:.5f} | {q['test_mean']:.5f} | {comparison(q)} | {s(q['net'])} | {wlt(q)} |")
    return "\n".join(lines)
def full_document(d):
    f=d["release"]
    sel=d["selection"]
    search=sel["search"]
    assert search in ("","elastic","tailrank")
    pkg=f["packed"]
    hold=d["holdout"]
    group=hold["scores"]["groups"]
    sensitivity=hold["sensitivity"]
    c=sensitivity["groups"]
    leave=sensitivity["drop_one_template_mean"]
    other=sensitivity["alternative_clustering"]
    amt=group["all"]
    ver=d["checks"]
    stable=d["pooled"]["scores"]
    q=d["throughput"]
    release_name=f["arm"]
    pp=d["environment"]
    estimate=c["generated"]
    stamp=f["at"][:19].replace("T"," ")
    if amt["mean_ci95"][0]>0:verdict="整体区间高于零。"
    elif amt["mean_ci95"][1]<0:verdict="整体区间低于零，建议保留 v15。"
    else:verdict="整体区间包含零，单轮保留组不足以确认稳定增分。"
    if estimate["mean_ci95"][0]<=0<=estimate["mean_ci95"][1]:verdict+="196 个新生成输入单独统计时区间也包含零。" if amt["mean_ci95"][0]<=0<=amt["mean_ci95"][1] else "196 个新生成输入单独统计时区间包含零。"
    pieces=[
        "# Codeforces 2291A · v16 Track B", "",
        f"冻结版本 §{release_name}§ 保留原图顺序，减少冗余依赖检查，并在 Op 2 非根层补查重复抽取的候选。252 个输入两版共 {hold['valid']} 份答案全部合法，相对 v15 例均 **{s(amt['mean'])}**，按模板聚类的 95% 区间为 **{span(amt['mean_ci95'])}**，净差 {s(amt['net'])}。{verdict}未在线提交。","",
        f"只看 {estimate['n']} 个新生成输入，例均差为 {comparison(estimate)}。全组 {amt['wins']} 胜、{amt['losses']} 负、{amt['ties']} 平。超过 48 分的 {group['high']['n']} 例贡献了总净差的 {group['high']['net']/amt['net']:.1%}。低于 30 分的估计区间包含零，尚不能确认该档稳定增分。","",
        "[可读源码](solver.cpp) · [提交包](solver_submit.cpp) · [相对 v15 的总补丁](track_b.patch) · [冻结记录](freeze.json) · [机器可读结果](release.json)","",
        "## 包与合并","",
        "| 文件 | LF 字节 | CRLF 字节 | SHA-256，按 LF |","|---|---:|---:|---|"]
    for file,k in (("solver.cpp","readable"),("solver_submit.cpp","packed"),("v15 原提交包","v15")):
        x=f[k]
        pieces.append(f"| {file} | {x['bytes_lf']:,} | {x['bytes_crlf']:,} | §{x['sha256']}§ |")
    pieces+=["",f"组件顺序为 §{f['recipe']}§。提交包为纯 ASCII，按 CRLF 距 65,535 字节上限还剩 **{pkg['headroom']:,} 字节**。CRLF 版本的 SHA-256 为 §{pkg['sha256_crlf']}§。沿用 v15 的打包器和 4.68 秒计时器。","",
        "1. 在原 CSR 缓冲区尾部另存仍可能逆序的依赖。窗口已保证 §r[u] ≤ l[v]§ 时，两个不同点无法同槽，故该弧不必再次参与移动检查。完整图和邻居顺序均保留。两个新增起始下标表共 4,104 字节。",
        "2. 每行用奇数个缓存行存放 64 位边数据，保留哨兵列。同步修改初始化、预取、读写路径。将部分区间判断改为无符号差比较，逆向扫描的松弛量保留 16 位。候选宽度和深度未缩减。"]
    if search=="elastic":
        pieces+=["3. 以最近一个采样窗口的边更替率调节正热度强度。估计值为 §1 − Σp² / (N−1)§，与进度曲线 §0.069 + 0.62(1−t)^1.45§ 比较。强度取 §clamp(0.4 + 1.4 × 偏差, 0.20, 0.63)§，更替率偏高时加强近期边的延续，偏低时减弱。"]
    elif search=="tailrank":
        pieces+=["3. 仅在 Op 2 非根层且当前最佳键值不超过 −0.00020 时，若抽中了已检查过的名次，改查同一侧前十名中尚未检查的最高名次。无需额外随机抽样，根层行为不变。"]
    else:
        pieces+=["3. 保持 v15 的搜索策略、信息素、切口、候选选择、接受阈值和预算控制不变。实际时钟下可完成的步数增加，最终路线仍可能不同。"]
    pieces+=["",
        "按 [modules.json](modules/modules.json) 的顺序应用组件补丁，可在最后追加仅涉及注释的补丁。总补丁已包含全部改动。另有[独立加速补丁与适用条件](ENGINE.md)。对另一份兼容可读源码执行 §python -B tools/compose.py --source 路径§ 时，脚本核对文本锚点，只把结果写入本目录的 §tmp/combined_candidate.cpp§。与 Track A 组合后的得分和体积须另行测量。","",
        "## 冻结后保留组","",
        f"于 {stamp} UTC 冻结，再从打包散列派生批号 {f['seed']}–{f['seed']+3}。196 例新样本与全部 {hold['panel']['prior_hashes']:,} 个历史及开发散列无交集。另 56 例来自既有回归集。按同例 v15 得分划档，区间来自分层重抽模板簇 20,000 次。下表分组有交集，净差不能跨行相加。","",
        tabular([("全部",amt),("新生成合计",estimate),("主生成",group["fresh"]),("备用生成",group["alternate"]),("原始回归",group["original"]),("低于 30",group["low"]),("30 至 48",group["mid"]),("超过 48",group["high"])]),"",
        f"总净差 95% 区间为 {span(amt['net_ci95'])}。候选先跑和后跑各 {c['test_first']['n']} 例，例均差分别为 {s(c['test_first']['mean'])} 与 {s(c['test_last']['mean'])}。逐一移除单个模板后，例均差范围为 {s(leave['minimum'])} 至 {s(leave['maximum'])}。","",
        f"主分析将回归集各例单独计簇。事后把 25 个原始 real 输入与同编号新样本合并，80 簇区间为 {span(other['linked_originals']['mean_ci95'])}。再把备用生成器按六类合并，62 簇区间为 {span(other['linked_and_alt_families']['mean_ci95'])}。仅在新输入中按同样的六类合并，31 簇区间为 {span(other['generated_alt_families']['mean_ci95'])}。","",
        "[逐例 CSV](results/holdout_frozen_v15.csv) · [全部分层](results/holdout_stats.json) · [留一模板与顺序敏感性](results/holdout_sensitivity.json) · [原始输出](results/holdout.json)","",
        "## Op 2 吞吐","",
        "| 对照方式 | 输入 | 对照每秒 | 候选每秒 | 配对倍率 | 95% 区间 | 低 / 中 / 高倍率 |",
        "|---|---:|---:|---:|---:|---:|---:|"]
    for tag,title in [("matched","固定工作量"),("live","原计时器")]:
        mode=q[tag]
        h=mode["groups"]
        t=h["all"]
        tiers=" / ".join(f"{h[k]['geo']:.4f}" for k in ("low","mid","high"))
        pieces.append(f"| [{title}](results/{mode['label']}_stats.json) | {t['n']} | {t['base_mean']:,.0f} | {t['test_mean']:,.0f} | {t['geo']:.5f}× | {span(t['geo_ci95'],True)} | {tiers} |")
    tr=ver["trace"]
    trace_numbers=tr["totals"]
    fixedbase={"elastic":"仅启用相同更替率反馈的对照","tailrank":"仅启用非根层补选的对照","":"原始 v15 算法"}[search]
    pooled_speed=d["pooled"]["stable_speed"]["groups"]["all"]
    pooled_live=d["pooled"]["stable_live"]["groups"]["all"]
    parts=q["factorial"]["comparisons"]
    def part_rate(key):
        g=parts[key]["groups"]["all"]
        return f"{g['geo']:.5f}× {span(g['geo_ci95'],True)}"
    pieces+=["",f"固定工作量与{fixedbase}比较，逐轮计数、随机状态、目标统计和最终路线均一致。真实计时对照为 v15。速率分母为整段主退火的进程 CPU 秒，分子为 Op 2 根提案数。两列平均速率为算术均值，倍率为同一输入速率比的几何均值。","",
        f"另外对 {tr['inputs']} 个输入共 {tr['passes']} 轮退火比对事件数与双滚动摘要。基线轨迹记录 {trace_numbers['rotations']:,} 次旋转或等长块交换候选、{trace_numbers['offsets']:,} 次有效偏移、{trace_numbers['moves']:,} 次实际应用或撤销，摘要差异 {len(tr['mismatches'])}。见[事件记录](results/{sel['audit']}_trace.json)。","",
        f"保序加速本身在两批共 {pooled_speed['n']} 个[固定工作量输入](results/same_work.json)上的配对倍率为 **{pooled_speed['geo']:.5f}×**，区间 {span(pooled_speed['geo_ci95'],True)}。同一改动在三批共 {pooled_live['n']} 个[真实计时输入](results/stable_live.json)上的倍率为 **{pooled_live['geo']:.5f}×**，区间 {span(pooled_live['geo_ci95'],True)}。","",
        "另用 98 例[同工作量组件对照](results/speed09_stats.json)拆分收益。各组逐轮计数和输出均一致。","",
        "| 改动 | 相对 v15 的倍率与 95% 区间 |","|---|---:|",
        f"| 行距、区间比较与松弛量 | {part_rate('uP-u0')} |",
        f"| 保序筛选 | {part_rate('uT-u0')} |",
        f"| 两者组合 | {part_rate('u2-u0')} |","",
        f"两者组合相对单独保序筛选为 {part_rate('u2-uT')}，相对单独行距与扫描改动为 {part_rate('u2-uP')}。此处按执行速率比较，正式计时分差见下表。","",
        "## 开发集选择","",
        "每种方案只与同输入、同核心、同预算的对照比较。以下四组各用 196 例，组间不复用输入。区间按模板成簇，探索性多次比较未校正。","",
        "| 组 | 候选 | 对照 | 例均分差与 95% 区间 | 主生成 | 备用生成 |",
        "|---|---|---|---:|---:|---:|"]
    names={"v15":"v15","pa":"原地依赖筛选","pb":"布局和扫描比较","pc":"原地筛选组合","ta":"保序依赖筛选","tc":"保序筛选组合","ha":"更替率反馈","te":"保序组合加反馈","hr":"非根层补选","c4":"保序组合加补选"}
    for label,pairs in (("combo01",["pa-v15","pb-v15","pc-v15","pc-pa","pc-pb"]),("combo02",["pc-v15","tc-v15","tc-pc","ha-v15","te-v15","te-tc","te-ha"]),("combo03",["ta-v15","pb-v15","tc-v15","tc-ta","tc-pb","te-v15","te-tc","te-ta","te-pb"]),("combo04",["tc-v15","hr-v15","c4-v15","c4-tc","c4-hr"])):
        trial=read(label+"_stats")
        for key in pairs:
            a,b=key.split("-")
            block=trial["pairs"][key]["groups"]
            pieces.append(f"| [{label}](results/{label}_stats.json) | {names[a]} | {names[b]} | {comparison(block['all'])} | {s(block['fresh']['mean'])} | {s(block['alternate']['mean'])} |")
    increments=stable["te-tc"]["groups"]
    pieces+=["",f"第 2 至 4 组共 588 例，保序组合对 v15 为 {comparison(stable['tc-v15_all']['groups']['all'])}。第 3 组中，保序组合相对单独保序筛选为 {comparison(stat('combo03','tc-ta'))}，相对单独布局改动为 {comparison(stat('combo03','tc-pb'))}。尚无法确认组合在分数上同时胜过两个组件。","",
        f"第 2、3 组共 392 例，保序组合加反馈对 v15 为 {comparison(stable['te-v15']['groups']['all'])}，反馈相对同一引擎的增量为 {comparison(increments['all'])}。该增量在低、中、高分档分别为 {comparison(increments['low'])}、{comparison(increments['mid'])}、{comparison(increments['high'])}。分档用于归因，不用于决定具体输入的运行策略。","",
        f"非根层补选在第 4 组独立复验中的增量为 {comparison(stat('combo04','c4-tc'))}。加上首轮筛选共 294 例的探索性估计为 {comparison(stable['c4-tc']['groups']['all'])}。{sel['reason_zh']} 见[合并估计](results/combined_evidence.json)。","",
        "### 其他对照","",
        "| 方案 | 例均分差与 95% 区间 |","|---|---:|"]
    for name,label,key in [
        ("质量加权 EMA 与精英共识","memory01","m1-v15"),("叠加停滞后短时反向热度","memory01","m2-v15"),
        ("p(1−p) 切口与失败计数","memory01","m3-v15"),("立即归档真实改善前缀","true01","t1-v15"),
        ("真实目标决定是否延长链","true01","t2-v15"),("取消出口热度","true01","t3-v15"),
        ("前两层扩展偏移量 1、2","breadth01","h1-v15"),("紧约束处额外偏移","breadth01","h2-v15"),
        ("严格根节点双分支","breadth01","h4-v15"),("宽松模式下重试第二分支","roots01","b2-v15"),
        ("64 项历史接受","macro01","a2-v15"),("平滑预算控制","macro01","a3-v15"),
        ("按链长改变补偿，首轮","macro01","a4-v15"),("按链长改变补偿，复验","macro02","a4-v15"),
        ("更替率反馈相对同引擎，首轮","engine01","e5-e0"),
        ("反向更替率反馈相对同引擎","engine01","e6-e0"),
        ("非根层补选相对保序引擎，首轮","engine02","c4-tc"),
        ("先检查改善上界再真实归档，相对保序引擎","engine02","c5-tc")]:
        pieces.append(f"| [{name}](results/{label}_stats.json) | {comparison(stat(label,key))} |")
    pieces+=["", "机制与计数见[搜索诊断](SEARCH.md)。其余方向、固定步长设置、编译与核验记录见[完整试验表](TRIALS.md)、[实验协议](PROTOCOL.md)及[数据台账](results/ledger.json)。","",
      "## 正确性与资源",""]
    ex=ver["exact"]["totals"]
    geo=ver["geometry"]["totals"]
    scans=ver["scan_replay"]["totals"]
    state=ver["audited_state"][sel["audit_arm"]]
    test=hold["resources"]["frozen"]
    pieces+=[
        f"- {pp['os']}，{pp['compiler']}。可读版和打包版通过 §-std=c++23 -O2 -Wall -Wextra -Werror -Wpedantic§ 检查。仅关闭 psABI 信息提示。Windows GCC 14.2、GCC 15.2、Clang 22.1.2 均串行编译[可读版](results/windows_readable.json)和[提交包](results/windows.json)，零诊断。每种编译器各验证 5 个小例的两版排列与 Linux 一致，另对提交包验证了 1 个计时大例的合法性。",
        f"- [固定时钟对照](results/parity.json)共 {ver['parity']['checks']} 例，可读版与打包版输出全部一致。非根层补选改变搜索轨迹，与原版提交包不同 {len(ver['parity']['v15_diff'])} 例。[短语压缩前后](results/assembly.json)和[替换为 CRLF 后](results/crlf.json)的预处理记号和固定随机种子汇编散列完全相同。",
        f"- [N 为 1 至 10 的穷举](results/exact.json)共 {ex['cases']} 例，独立检查 {ex['permutations']:,} 个排列，其中 {ex['feasible']:,} 个合法。可读、打包及 ASan/UBSan 版均达最优，官方输出舍入后最大绝对差 {ex['max_error']:.3g}。更大规模没有全局最优保证。",
        f"- [ASan 与 UBSan](results/sanitizer.json)另跑 {ver['sanitizer']['checks']} 例，零诊断。[强制截止](results/emergency.json)共 {ver['emergency']['checks']} 例，实际进入应急排程 {ver['emergency']['calls']} 例，输出全部合法。",
        f"- [内核核验](results/geometry.json)检查 {geo['address_checks']:,} 个合法地址和 {geo['signed_delta_checks']:,} 组带符号增量。在 {geo['cases']} 个开发输入上，约简图共 {geo['arcs']:,} 条边，移动检查可以跳过其中 {geo['removed']:,} 条（{geo['removed']/geo['arcs']:.2%}），含端点相接的 {geo['equal']:,} 条。另在 {geo['boundary']['graphs']:,} 组边界情形上对照移动合法性。",
        f"- [直接枚举比对](results/scan_replay.json)从两份代码抽取同一段候选循环，覆盖 {scans['boundaries']:,} 组相接或分离窗口及 {scans['random']:,} 个随机图。{scans['joins']:,} 组有向接边和 {scans['locals']:,} 组短旋转的候选与顺序相同。含 {scans['brute_force']:,} 组与独立合法性枚举逐项相同。",
        f"- [状态复算](results/{sel['audit']}_signals.json)对该版本累计检查 {state['state_checks']:,} 次，包含 {state['inverse']:,} 次逆向操作。独立 [45 位精度评分](results/rescore.json)校验 {ver['rescore']['checks']:,} 份输出，最大绝对分差 {ver['rescore']['max_error']:.3g}。",
        f"- 保留组候选最高 CPU 用时 {test['max_cpu']:.4f} 秒，最高墙钟用时 {test['max_wall']:.4f} 秒，墙钟 p95 为 {test['wall_p95']:.4f} 秒，最大常驻内存 {test['max_rss_kib']:,} KiB。按 CPU 计达到 5 秒的输入有 {test['cpu_5']} 个，按墙钟计有 {test['wall_5']} 个。",
        "", "单次计时退火会受机器、编译器和调度影响。新生成输入与原始回归集不能代替线上隐藏输入，本次没有估算线上名次。",""]
    return "\n".join(pieces).replace("§",chr(96))
if __name__=="__main__":
    data=fopen(HOME/"release.json")
    text=full_document(data)
    (HOME/"README.md").write_bytes(text.encode("utf8"))
    print("README",len(text.encode("utf8")),"bytes")
