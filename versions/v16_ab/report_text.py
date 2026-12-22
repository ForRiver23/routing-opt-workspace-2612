"""Chinese handover in the same format as both contributing tracks."""
from report import *
def readme(f,stats,dev,linux):
    text=[]
    def w(s=''):text.append(s)
    n=f['winner'];packed=f['packed'];r=f['readable']
    q=stats['groups']
    w('# CF 2291A · v16-AB 合并与四方复验')
    w()
    w('本地冻结候选为 **'+n+'**。[提交源码](solver_submit.cpp) · [可读源码](solver.cpp) · [发布数据](release.json) · [逐输入计分](case_results.csv) · [区间图](comparison.html)')
    w()
    w('共 252 个不同输入，196 个于冻结后新生成，56 个固定回归输入各运行两次。四个程序获得 1,232 份答案，全部通过官方评分器、独立整数复算及保存后重放。本轮未访问浏览器，未向 Codeforces 提交。')
    w()
    w('| 对手 | 总分差及 95% 区间 | 例均差及 95% 区间 | 胜 / 负 / 平 | 判断 |')
    w('|---|---:|---:|---:|---|')
    for b in REF:
        z=q[b]['all']['all']
        w(f"| {human(b)} | {effect(z,'delta')} | {effect(z)} | {wlt(z)} | {verdict(z)} |")
    w()
    positive=[human(b) for b in REF if q[b]['all']['all']['mean_ci'][0]>0]
    undecided=[human(b)for b in REF if q[b]['all']['all']['mean_ci'][0]<=0<=q[b]['all']['all']['mean_ci'][1]]
    negative=[human(b)for b in REF if q[b]['all']['all']['mean_ci'][1]<0]
    if positive:w('在本地合并组中，相对 '+'、'.join(positive)+' 的例均分差 95% 区间高于零。')
    if undecided:w('相对 '+'、'.join(undecided)+' 的区间包含零，尚不能确认稳定增分。')
    if negative:w('相对 '+'、'.join(negative)+' 的区间低于零。')
    unseen=q['v16_b']['generated']['all']
    w(f"把新增量与 v16-B 直接对照时，只看 196 个未见输入，例均差为 **{effect(unseen)}**，胜 / 负 / 平为 {wlt(unseen)}。该组{verdict(unseen)}。")
    w('定时搜索的结果受处理器、负载和编译器影响。这里只报告直接配对的本地证据，不能把不同留出组的历史分差相加，也不能把本地总差直接换算为线上 25 题的收益。')
    w()
    w('## 封存与复现')
    w()
    w('| 文件 | LF 字节 | CRLF 字节 | LF SHA-256 |')
    w('|---|---:|---:|---|')
    for path,data in [('solver.cpp',r),('solver_submit.cpp',packed)]:
        w(f"| [{path}]({path}) | {data['bytes_lf']:,} | {data['bytes_crlf']:,} | `"+data['sha256']+'` |')
    w()
    w(f"两份源文件均为纯 ASCII、以 LF 结尾。压缩包转换到 CRLF 后的 SHA-256 为 `"+packed['sha256_crlf']+f"`，距 65,535 字节上限尚有 {65535-packed['bytes_crlf']:,} 字节。")
    w()
    w('冻结时间为 `'+f['frozen_utc']+'`。[冻结清单](freeze.json) 的 SHA-256 为 `'+stats['freeze_sha256']+'`。冻结时对照开发胜者逐字节核对两份源码，重打包一致。复验使用同一份已测可执行文件及三个原始提交包的编译产物，未注入计时或测量逻辑。')
    w()
    w('[相对 v15 的差异](integration.patch) · [相对 v16-B 的差异](against_b.patch) · [完整合并审计](AUDIT.md) · [筛选及留出协议](protocol.json) · [留出种子](check/holdout_plan.json)')
    w()
    w('本目录下执行 `python -B pack_submit.py` 可重打包并核对文件。`python -B verify_release.py` 从保存的清单和原始答案复核冻结、运行计划、逐题计分及统计结果。复核使用当前工作区的原始生成器、独立校验器和输入。')
    w('源码与评分证据另存于 [v16_AB_release.zip](v16_AB_release.zip)，压缩包内提供逐文件 SHA-256 清单。大体积输入矩阵、可执行程序与旧版依赖保留在本地工作区。')
    w()
    w('## 开发集选择')
    w()
    w('600001–600004 主生成与 610001–610004 备用生成共 196 例。对照历史 35,604 个输入摘要无重复。同一题的六个程序在同一核串行执行，每个模板用两对互为逆序的 Williams 方阵行，轮换省略的行对。每个程序在每个顺序位出现 32 或 33 次。')
    w()
    w('| 版本 | 例均得分 | 相对 v15 例均差及 95% 区间 | 相对 v16-B 例均差及 95% 区间 | 诊断最优命中 |')
    w('|---|---:|---:|---:|---:|')
    for name in DEV:
        def rel(base):
            if base==name:return '—'
            p=dev['comparisons']
            if name+'-'+base in p:return effect(p[name+'-'+base]['all']['all'])
            v=p[base+'-'+name]['all']['all']
            return signed(-v['mean'])+' '+interval([-x for x in v['mean_ci'][::-1]])
        hits=str(dev['certified'][name])+'/18'if name in ARMS else '—'
        w(f"| {human(name)} | {dev['means'][name]:.5f} | {rel('v15')} | {rel('v16_b')} | {hits} |")
    w()
    w('预先规定按 Windows 开发集例均分排序。若仅归档版领先但相对最好的精确版差值区间包含零，且未全部命中已知最优，则优先 18/18 的领先精确版。')
    if n==dev['highest']:w('本次最高点估计即为冻结版本。')
    else:w('本次点估计最高为 '+dev['highest']+'，按上述证书保留规则冻结 '+n+'。')
    w()
    w('三个候选均合入 B 的缓存行距、保序 CSR 尾表、非根层补选和 A 的 2048 父本前缀重组。`ab_full` 采用 A 的完整精确求解与 256 轮采样。`ab_arch` 移除精确分支。`ab_fast_exact` 先检查并发宽度，再以 215 毫秒探测预算计数所有可达集合与回溯容量，保留后续加权求解时间，同时改为每 384 轮采样。')
    w()
    w('常规开发组没有触发精确入口。[守卫诊断](check/guard.json) 另测 98 个窄窗口输入与 18 个容量构造输入。两精确版在窄窗口组均有 91 个直接证书，容量组最慢回退从 343.75 毫秒缩短为 46.875 毫秒。不能将常规组差异全部归因于精确分支。')
    w()
    w('Linux 在同 196 个开发输入上另跑四个版本。`ab_fast256` 仅用于固定计数探测逻辑后隔离采样间隔，未参与选版。以下是重复测量，不增加独立样本数。该项沿用 A 的 20,000 次模板自举和种子 22911609。384 轮相对 256 轮的例均差为正，区间包含零，尚不能断言采样间隔本身带来了稳定增分。')
    w()
    w('| Linux 版本差 | 例均差及 95% 区间 | 胜 / 负 / 平 |')
    w('|---|---:|---:|')
    for k,v in linux['pairs'].items():w(f"| {k.replace(' minus ',' − ')} | {effect(v)} | {wlt(v)} |")
    w()
    sample=read('check/sampling.json')['summary']
    slow=sample['ab_fast256']; fast=sample['ab_fast_exact']
    w(f"[采样覆盖诊断](check/sampling.json) 在每个开发模板选 1 例，用测试副本记录各保留父本最近一次降温检查的进度。将 18%–100% 分为十个等宽区间。256 轮和 384 轮分别有 {slow['all_bins']}/49 与 {fast['all_bins']}/49 个输入覆盖全部区间，分别有 {slow['full']}/49 与 {fast['full']}/49 个输入填满 1791 个中间解槽。384 轮各例保留的最早采样最晚出现在 {fast['latest_first']:.2%}，最晚采样最早出现在 {fast['earliest_last']:.2%}。")
    w()
    w('[开发集完整比较](check/dev_stats.json) · [开发逐输入](check/dev_cases.csv) · [Linux 消融](check/linux_dev.json) · [Linux 记录](runs/linux_dev/scored.json)')
    w()
    w('## 冻结后四方留出')
    w()
    w('主生成批号 650001–650004，备用生成批号 660001–660004。两个生成组在冻结后建档且互不重复，对照 '+f"{stats['exposure']['historical_hashes']:,}"+' 个历史及本轮开发摘要无重复。固定回归集来自 v15，其中 18 个已知最优输入曾在冻结前用于诊断。只有新生成的 196 个输入属于未见样本。')
    w()
    w('同一输入上所有程序串行固定到同一逻辑核，优先级 Normal。使用核 2–9、14–17。新样本的每个四例模板中，各版本在每个位置各一次，任意两版本分别先跑两次。原题每轮每个版本在每个位置各 14 次，同题第二轮在原核逆序运行。先将两次分数平均，再以每个不同输入为一个观测值。')
    w()
    w('档位按同题 v15 平均分划分，中档含 30 和 48。差值为 v16-AB 减列出的对手，绝对差不超过 1e−10 记平。固定种子 22911633，每行按模板整簇有放回重采样 50,000 次，取第 2.5 和 97.5 百分位。原始 real01–25 与主生成同编号模板合簇，备用生成 24 簇，其余原题单独计簇，总计 80 簇。总差区间采用每轮各簇总差之和，例均差区间除以该轮的实际样本数量。区间逐项估计，未校正多重比较。')
    w()
    w('| 版本 | 总分 | 例均分 | 已知最优 | 最大 CPU 秒 | CPU ≥5 秒 | 最大外部墙钟秒 | 墙钟 ≥5 秒 | 峰值 MiB |')
    w('|---|---:|---:|---:|---:|---:|---:|---:|---:|')
    for name in FINAL:
        a=stats['resources'][name];v=stats['scores'][name]
        w(f"| {human(name)} | {v:.5f} | {v/252:.5f} | {stats['certified'][name]}/36 | {a['max_cpu']:.5f} | {a['cpu_ge5']} | {a['max_wall']:.5f} | {a['wall_ge5']} | {a['peak_mib']:.2f} |")
    w()
    w('命中证书要求整数千分制收益、风险与原始整数成本三元组完全一致。外部墙钟从创建 Windows 进程前开始，包含挂起、绑核与调度。程序内部沿用 v15 的 `max(CPU, 0.60 × wall)` 和 4.68 秒守卫。')
    w('分档、生成器、已知最优剔除与顺序等分析用于诊断。对手各自分数划档的补充统计以及新生成组的先后顺序差异见 [敏感性数据](check/holdout_stats.json)。')
    w()
    names={'all':'合并','generated':'新生成','fresh':'主生成','alternate':'备用生成','original':'原始回归'}
    tier_names={'all':'全体','low':'<30','mid':'30–48','high':'>48'}
    for b in REF:
        w('### v16-AB 对 '+human(b));w()
        w('| 输入组 | 分档 | 输入 / 簇 | 对手总分 | 合并版总分 | 总分差及 95% 区间 | 例均差及 95% 区间 | 胜 / 负 / 平 |')
        w('|---|---|---:|---:|---:|---:|---:|---:|')
        for suite in SUITES:
            for tier in TIERS:
                if tier not in q[b][suite]:continue
                z=q[b][suite][tier]
                w(f"| {names[suite]} | {tier_names[tier]} | {z['n']} / {z['clusters']} | {z['base']:.5f} | {z['candidate']:.5f} | {effect(z,'delta')} | {effect(z)} | {wlt(z)} |")
        w()
        v=stats['sensitivity'][b]
        w(f"将原题分开计为 105 簇时的例均差为 {effect(v['separate'])}。合并备用生成器的六个大类后共 62 簇，例均差为 {effect(v['families'])}。剔除 18 个已知最优输入后，234 例的例均差为 {effect(v['excluding_known'])}。")
        w()
    w('## 正确性与证据')
    w()
    w('- 三个候选的可读与提交源码均通过 Windows GCC 14.2、GCC 15.2、Clang 22.1.2 以及 Debian GCC 14.2 的 `-std=c++23 -O2 -Wall -Wextra -Werror -Wpedantic` 构建。Linux 编译器输出 64 字节对齐参数的 ABI 提示，无警告。另对胜者两份 CRLF 源码完成 6 次 Windows 构建。')
    w('- 每个候选均在 113 个 N=1…10 的小题上与独立穷举一致，共枚举 34,348,857 个排列，4,390,306 个可行。显示分数最大误差小于 5e−11。强制使用精确分支时 99 个小题得到直接证书，其余回退到穷举。')
    w('- 三个候选各在 49 个混合输入上核对固定时钟下可读版、LF 提交版与 CRLF 提交版输出一致。Clang ASan+UBSan 对全部小题及每版 49 个混合输入均无诊断。三版分别在 196 个压力输入上强制进入应急排程，588 份答案全部合法。')
    w('- 合并后的多父本算子通过 112 个独立线性最优枚举，共 280,641 条可重组路径。胜者另做 98 个提价与碰撞实验，48 例强制所有集合散列相同，最多 2048 个父本。所有返回路径与独立整数计算一致。')
    target=read('check/linux_stress.json')
    w('- [Linux 等价性检查](check/linux_equivalence.json) 中，冻结提交包的 LF 与 CRLF 两个版本产生完全相同的预处理输出与汇编。原始三补丁直接合并版与将所有边表访问集中到访问器后的完整合并版，在 49 个开发模板上固定时钟输出逐字节相同。')
    w(f"- 冻结提交包在 [Linux GCC 14.2 复验](check/linux_stress.json) 中命中 {target['certified']}/36 个已知证书，另有 {target['planted']}/18 个植入最优的容量构造输入达到最优，最大 CPU {target['max_cpu']:.5f} 秒。该组只用于跨平台验证。")
    w('- [验证总表](check/validation.json) · [内核与移动核验](check/geometry.json) · [提价及碰撞](check/sanPrice.json) · [证书逐题结果](check/holdout_original_hits.json) · [完整分层及敏感性](check/holdout_stats.json)')
    w('- [新输入运行](runs/holdout_new/rows.jsonl) · [原始回归运行](runs/holdout_original/rows.jsonl) · [新输入重放](check/holdout_new_replay.json) · [原始回归重放](check/holdout_original_replay.json)')
    w()
    Path('README.md').write_bytes('\n'.join(text).encode('utf8'))
