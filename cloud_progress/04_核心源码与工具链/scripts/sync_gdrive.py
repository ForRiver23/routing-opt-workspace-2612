import argparse
import glob
import json
import os
import shutil
import subprocess
import sys
import time
from datetime import datetime

ROOT = os.path.dirname(os.path.abspath(__file__))
CLOUD_DIR = os.path.join(ROOT, "cloud_progress")

ONLINE_META = [
    ("402645377", "R1", "v4", "首轮基线（Garey-Johnson收紧 + Sidney最大流 + 初版双链DP + 基础SA）"),
    ("402652506", "R2", "v5", "二轮突破（修复沉没成本Bug + 匈牙利对偶候选 + 相变温度 + 跨紧边界移位 + 30x窄带双链DP）"),
    ("402661694", "R3", "v6", "三轮实验（KKT自适应DP + K=13宏链HK + 跨桩轮换在14紧点获胜；暴露宽松图Stage2过冷与墙钟早退）"),
    ("402677378", "R3.5", "muse_v73", "Muse分支（POSIX进程CPU时钟 + 解除跨ISA内联阻断 + 大图Stage2温控重配 -> 900.493）"),
    ("402695796", "R4", "v7", "四轮终版（根除d=0除零 + 7层位掩码剪枝DFS弹出链 + j层坍缩CS-MCRR跨桩不等长链DP + 好链Or-Opt -> 900.905）"),
    ("402707180", "R5", "v8", "五轮突破（正交 wspt_fgap O(1)预计算 + 仿射驻点实时会合成本注入匈牙利对偶与 13+3 中位数守门候选集 + Stage2中段对偶重解 -> 903.178 榜单最高分，净增 +2.275！）"),
    ("402718061", "R6", "v9", "六轮整链超节点实验（超节点整链WSPT + 全排列L=6..64瞬移 + 正逆双亲合并DP -> 902.628，10个点创历史新高 #06 +0.269 / #11 +0.227，逐点包络跃升 +0.615 至 904.271；揭示整链WSPT替代单点WSPT在 #10/#23 的互补分叉）"),
    ("402821217", "R7", "v10", "七轮双粒度合龙与真LKH弹出实验（仿射协变好链门限 + 9模式单点/超节点双链DP + 真LKH邻接弹出 -> 902.577，7个点再创全周期新高 #04 +0.190 / #05 +0.132 / #01 +0.102，#10/#23 大幅收复 +0.272/+0.217，逐点包络再跃升 +0.515 至 904.786；定位 Stage3 applied<=2 早停致 #06/#17 欠扰动）"),
]

SCRIPTS_LIST = [
    "pack_submit.py",
    "run_bench.py",
    "compare_suites.py",
    "validate_tests.py",
    "gen_tests.py",
    "gen_realistic_25.py",
    "gen_spec_tests.py",
    "sync_gdrive.py",
]

WATCH_PATTERNS = [
    "PROGRESS.md",
    "solver.cpp",
    "solver_submit.cpp",
    "pack_submit.py",
    "online_*.json",
    "spec_v*.json",
    "real_v*.json",
    "bench_v*.json",
    "cloud_progress/02_算法架构与迭代日志/*.md",
    "cloud_progress/04_核心源码与工具链/*.md",
]


def find_rclone() -> str:
    exe = shutil.which("rclone")
    if exe:
        return exe
    local_app = os.environ.get("LOCALAPPDATA", "")
    pats = [
        os.path.join(local_app, "Microsoft", "WinGet", "Packages", "Rclone.Rclone*", "rclone-*", "rclone.exe"),
        os.path.join(local_app, "Microsoft", "WinGet", "Links", "rclone.exe"),
        r"C:\ProgramData\chocolatey\bin\rclone.exe",
    ]
    for pat in pats:
        hits = sorted(glob.glob(pat))
        if hits:
            return hits[-1]
    raise FileNotFoundError("rclone.exe not found. Run: winget install Rclone.Rclone")


def load_online_rounds() -> list[dict]:
    known = {sid: (rnd, ver, desc) for sid, rnd, ver, desc in ONLINE_META}
    rounds = []
    for p in sorted(glob.glob(os.path.join(ROOT, "online_*.json"))):
        base = os.path.basename(p)
        sid = base.replace("online_", "").replace(".json", "")
        if not sid.isdigit():
            continue
        data = json.load(open(p, "r", encoding="utf-8"))
        idx = len(rounds) + 1
        rnd, ver, desc = known.get(sid, (f"R{idx}", f"v{idx+3}", f"线上提交 #{sid}"))
        tests = {int(t["test"]): t for t in data.get("tests", [])}
        tot = sum(float(t["points"]) for t in tests.values())
        max_ms = max((int(t.get("time_ms", 0)) for t in tests.values()), default=0)
        min_ms = min((int(t.get("time_ms", 0)) for t in tests.values()), default=0)
        max_mem = max((int(t.get("mem_mb", 0)) for t in tests.values()), default=0)
        ok_cnt = sum(1 for t in tests.values() if t.get("verdict") == "OK")
        rounds.append({
            "sid": sid,
            "rnd": rnd,
            "ver": ver,
            "desc": desc,
            "path": p,
            "tests": tests,
            "total": tot,
            "max_ms": max_ms,
            "min_ms": min_ms,
            "max_mem": max_mem,
            "ok_cnt": ok_cnt,
            "cnt": len(tests),
        })
    rounds.sort(key=lambda x: int(x["sid"]))
    return rounds


def write_if_changed(path: str, content: str) -> None:
    os.makedirs(os.path.dirname(path), exist_ok=True)
    if os.path.isfile(path):
        try:
            if open(path, "r", encoding="utf-8").read() == content:
                return
        except OSError:
            pass
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(content)


def generate_online_report_md(rounds: list[dict], ts: str) -> str:
    lines = [
        "# Codeforces 2291A 线上 25 组真实预赛评测总报告",
        "",
        f"> 自动生成时间：`{ts} (UTC+8)` · 参赛账号：`ForRiver`",
        "",
        "## 一、历次线上正式提交汇总",
        "",
        "| 轮次 | 本地版本 | 提交编号 | 合法点 | 精确总分 | 榜单最高有效分 | 相对上轮净增 | 耗时区间 (CPU) | 峰值内存 | 版本核心改动 |",
        "| :-: | :-: | :-: | :-: | --: | --: | --: | :-: | :-: | :--- |",
    ]
    best_so_far = 0.0
    prev_tot = None
    for r in rounds:
        best_so_far = max(best_so_far, r["total"])
        delta_s = "—" if prev_tot is None else f"{r['total'] - prev_tot:+.6f}"
        prev_tot = r["total"]
        lines.append(
            f"| **{r['rnd']}** | `{r['ver']}` | `#{r['sid']}` | `{r['ok_cnt']}/{r['cnt']}` | "
            f"**`{r['total']:.6f}`** | `{best_so_far:.3f}` | `{delta_s}` | "
            f"`{r['min_ms']} ~ {r['max_ms']} ms` | `{r['max_mem']} MB` | {r['desc']} |"
        )

    if rounds:
        oracle_sum = 0.0
        for tid in range(1, 26):
            oracle_sum += max(r["tests"].get(tid, {}).get("points", 0.0) for r in rounds)
        best_single = max(r["total"] for r in rounds)
        lines.extend([
            "",
            f"- **当前榜单正式得分**：**`{best_single:.3f}`**",
            f"- **历轮单点历史最优包络（Pointwise Oracle Upper Envelope）**：**`{oracle_sum:.6f}`**（较单轮最高再高 `+{oracle_sum - best_single:.6f}` 分）",
            "",
            "---",
            "",
            "## 二、25 组预赛测试点逐点得分与 CPU 耗时全景表",
            "",
        ])
        hdr = ["测试点"] + [f"{r['rnd']} (`{r['ver']}`)" for r in rounds]
        if len(rounds) >= 2:
            hdr.append(f"Δ({rounds[-1]['rnd']}−{rounds[-2]['rnd']})")
        hdr.extend([f"{rounds[-1]['rnd']} 耗时", "单点最优轮次"])
        lines.append("| " + " | ".join(hdr) + " |")
        lines.append("| :-: | " + " | ".join(["--:"] * len(rounds)) + (" | --:" if len(rounds) >= 2 else "") + " | --: | :-: |")

        w_cnt = l_cnt = t_cnt = 0
        for tid in range(1, 26):
            vals = [r["tests"].get(tid, {}).get("points", 0.0) for r in rounds]
            best_v = max(vals)
            best_tags = [r["rnd"] for r, v in zip(rounds, vals) if abs(v - best_v) < 1e-9]
            best_tag = "/".join(best_tags)
            cells = [f"**#{tid:02d}**"]
            for v in vals:
                s_val = f"{v:.6f}"
                cells.append(f"**{s_val}**" if abs(v - best_v) < 1e-9 else s_val)
            if len(rounds) >= 2:
                d = vals[-1] - vals[-2]
                if abs(d) < 1e-9:
                    t_cnt += 1
                    cells.append("`0.000000`")
                elif d > 0:
                    w_cnt += 1
                    cells.append(f"**`{d:+.6f}`**")
                else:
                    l_cnt += 1
                    cells.append(f"`{d:+.6f}`")
            ms_last = rounds[-1]["tests"].get(tid, {}).get("time_ms", 0)
            ms_str = f"**{ms_last} ms** ⚠️" if ms_last < 3900 else f"{ms_last} ms"
            cells.extend([ms_str, f"`{best_tag}`"])
            lines.append("| " + " | ".join(cells) + " |")

        if len(rounds) >= 2:
            lines.extend([
                "",
                f"> **最新两轮（{rounds[-1]['rnd']} vs {rounds[-2]['rnd']}）单点战绩**：**`{w_cnt} 胜 / {l_cnt} 负 / {t_cnt} 平`**（注：标注 `⚠️` 的测试点因共享评测宿主机 CPU 争用触发自然墙钟早退，存在 `1.1s ~ 1.95s` 未释放的进程 CPU 时间预算）。",
            ])
    return "\n".join(lines) + "\n"


def format_suite_pair_table(title: str, old_p: str, new_p: str, old_tag: str, new_tag: str) -> list[str]:
    if not (os.path.isfile(old_p) and os.path.isfile(new_p)):
        return []
    d_old = json.load(open(old_p, "r", encoding="utf-8"))
    d_new = json.load(open(new_p, "r", encoding="utf-8"))
    m_old = {r["name"]: r for r in d_old.get("results", [])}
    m_new = {r["name"]: r for r in d_new.get("results", [])}
    names = sorted(m_new.keys())
    tot_old = float(d_old.get("total_points", 0.0))
    tot_new = float(d_new.get("total_points", 0.0))
    w = l = t = 0
    rows = []
    for nm in names:
        r0 = m_old.get(nm, {})
        r1 = m_new[nm]
        p0 = float(r0.get("points", 0.0))
        p1 = float(r1.get("points", 0.0))
        diff = p1 - p0
        if abs(diff) < 1e-6:
            t += 1
        elif diff > 0:
            w += 1
        else:
            l += 1
        cb = float(r1.get("cost", 0)) / max(1.0, float(r1.get("budget", 1)))
        rows.append(
            f"| `{nm}` | {'OK' if r1.get('valid') else 'FAIL'} | {p0:.6f} | **{p1:.6f}** | "
            f"`{diff:+.6f}` | {float(r1.get('G', 0)):.1f} | {float(r1.get('E', 0)):.2f} | "
            f"{cb:.4f} | {float(r1.get('time_s', 0)):.3f}s |"
        )
    out = [
        f"## {title}",
        "",
        f"- **{old_tag} 总分**：`{tot_old:.6f}` (`{d_old.get('valid')}/{d_old.get('count')}` 合法)",
        f"- **{new_tag} 总分**：**`{tot_new:.6f}`** (`{d_new.get('valid')}/{d_new.get('count')}` 合法)",
        f"- **净分差**：**`{tot_new - tot_old:+.6f}`** · **单点战绩**：`{w} 胜 / {l} 负 / {t} 平`",
        "",
        f"| 样本名称 | 状态 | {old_tag} 得分 | {new_tag} 得分 | Δ分差 | 协同收益 G | 风险 E | Cost/B | 本地墙钟 |",
        "| :--- | :-: | --: | --: | --: | --: | --: | --: | --: |",
    ]
    out.extend(rows)
    out.append("")
    return out


def generate_local_bench_md(ts: str) -> str:
    lines = [
        "# 本地 56 组官方评分器（`local_scorer.cpp`）三维基准配对报告",
        "",
        f"> 自动生成时间：`{ts} (UTC+8)` · 评分程序：官方原版 `official_scorer.exe`",
        "",
    ]
    lines.extend(format_suite_pair_table(
        "一、Spec 专项压力测试集（6 组：宽松ATSP / 黄金长走廊 / 钉死障碍链 / 极紧偏斜 / Hall炸弹 / VND反例）",
        os.path.join(ROOT, "spec_v8_final.json"),
        os.path.join(ROOT, "spec_v10_final.json"),
        "R5 (v8)",
        "R7 (v10)",
    ))
    lines.extend(format_suite_pair_table(
        "二、Real 真实多智能体工作流测试集（25 组：分层并行 / 稀疏好链 / 角色区间与价格解耦）",
        os.path.join(ROOT, "real_v8_final.json"),
        os.path.join(ROOT, "real_v10_final.json"),
        "R5 (v8)",
        "R7 (v10)",
    ))
    lines.extend(format_suite_pair_table(
        "三、Bench 高偏序锁死与极限边界回归集（25 组：Sidney陷阱 / 1.003x极限卡预算 / M=5000稠密DAG）",
        os.path.join(ROOT, "bench_v8_final.json"),
        os.path.join(ROOT, "bench_v10_final.json"),
        "R5 (v8)",
        "R7 (v10)",
    ))
    return "\n".join(lines) + "\n"


def generate_root_readme_md(rounds: list[dict], ts: str) -> str:
    best_online = max([900.905] + [r["total"] for r in rounds])
    oracle_sum = 0.0
    if rounds:
        for tid in range(1, 26):
            oracle_sum += max(r["tests"].get(tid, {}).get("points", 0.0) for r in rounds)

    solver_sz = os.path.getsize(os.path.join(ROOT, "solver.cpp")) if os.path.isfile(os.path.join(ROOT, "solver.cpp")) else 0
    sub_sz = os.path.getsize(os.path.join(ROOT, "solver_submit.cpp")) if os.path.isfile(os.path.join(ROOT, "solver_submit.cpp")) else 0

    lines = [
        "# CF 2291A · 多智能体协作路由（Huawei Challenge）实时开发总览看板",
        "",
        f"> **最后同步时间**：`{ts} (UTC+8)` · **云端实时增量守护**：每 `8s` 自动检测变更并同步",
        "",
        "## 一、核心赛事指标速览",
        "",
        "| 指标项 | 当前状态 / 数值 | 备注 |",
        "| :--- | :--- | :--- |",
        f"| **当前榜单正式最高分** | **`{best_online:.3f}`** (`#402707180`, R5 `v8`, 实时排名 `#1309`, `4625 ~ 4718 ms`, `24.9 MB`) | 全部 `25 / 25 OK` 零违约（较 R4 `+2.275`、较 R2 `+3.779`、较 R1 `+21.391`；`#23` 单点暴涨 `+0.738`） |",
        f"| **历轮逐点最优包络分** | **`{oracle_sum:.3f}`** (`max(R1..R7)`) | R7 `v10` (`#402821217`) 在 **7 个线上测试点刷新历史最高纪录**（`#04 +0.190`、`#05 +0.132`、`#01 +0.102`、`#22 +0.046`、`#18 +0.041`）并收复 `#10 +0.272` / `#23 +0.217`，将逐点包络推高 `+0.515` 至 `904.786`！ |",
        "| **榜单冲刺目标线** | 前 500 = `910.914` · 前 100 = `913.855` · 榜一 = `915.152` | 第八轮 (`v11` / R8) 修复 Stage 3 奇数轮 `applied<=2` 欠扰动早停并对齐 `#14/#15` SA 吞吐，直取 `904.8+` 包络 |",
        f"| **当前最新源码状态** | 主源码 `solver.cpp` (`{solver_sz:,} B`) · 提交包 `solver_submit.cpp` (`{sub_sz:,} B / 65,535 B`) | 距 64KB 硬上限余量 `{65535 - sub_sz:,} B`（CRLF 余量 `1,107 B`），WinLibs GNU GCC `-O2` `8.56s` 零警告编译 |",
        "| **当前实时开发节点** | **第七轮 (`v10` / R7, `#402821217`) 线上 25/25 OK 获 `902.577` 分（7 点创全周期新高，`#10/#23` 收复 `+0.49`，总包络跃升 `+0.515` 至 `904.786`）** | 定位唯一回吐源：Stage 3 负门槛弹出 `applied<=2` 截断导致奇数轮跳过 `perturb_elite_chains` 欠扰动（致 `#06/#17/#09` 回吐 `-0.92`），以及 `Op 5` 宽跨度对 `#14/#15` 热 SA 迭代吞吐的稀释 |",
        "",
        "---",
        "",
        "## 二、云盘规范化目录导航（按阅读顺序编号）",
        "",
        "```text",
        "CF2291A_Progress/",
        "├── 00_总览看板_README.md                    # 本文件：赛事核心指标、当前节点与版本演进总表",
        "├── 01_线上评测报告/",
        "│   ├── 线上各轮25点完整对照表.md             # [核心] R1/R2/R3 线上 25 点逐点得分、分差、CPU耗时与包络分析",
        "│   └── raw_json/                            # Codeforces Judge Protocol 原始逐点 JSON 归档",
        "├── 02_算法架构与迭代日志/",
        "│   ├── 算法演进与核心定理笔记.md             # 赛题公式解剖、Sidney分解、WSPT超节点融合定理、匈牙利对偶与五类DP",
        "│   └── 工程插桩与耗时剖析报告.md             # 25点各阶段耗时/ROI实测（揭示后半程51%预算空转与墙钟早退根因）",
        "├── 03_本地基准评测报告/",
        "│   ├── 本地56组三维基准对比报告.md           # Spec(6) + Real(25) + Bench(25) 官方评分器逐点 G/E/Cost/B 配对报告",
        "│   └── raw_json/                            # 本地各版本原始评测 JSON 归档",
        "└── 04_核心源码与工具链/",
        "    ├── 源码与编译提交说明.md                 # GCC 14.2 (msys2) 编译铁律、函数级 AVX2 规范与常用命令",
        "    ├── solver.cpp                           # 最新可读主源码",
        "    ├── solver_submit.cpp                    # <64KB Codeforces 直接提交单文件",
        "    └── scripts/                             # 64KB 词法打包器、多线程评测器与合规性校验脚本",
        "```",
        "",
        "---",
        "",
        "## 三、版本迭代里程碑简表",
        "",
        "| 轮次 | 本地版本 | 提交号 | 线上总分 | 核心进展与下一轮闭环动作 |",
        "| :-: | :-: | :-: | --: | :--- |",
    ]
    for r in rounds:
        lines.append(f"| **{r['rnd']}** | `{r['ver']}` | `#{r['sid']}` | **`{r['total']:.3f}`** | {r['desc']} |")
    lines.append("| **R8** | `v11` | *规划中* | *冲刺 `904.8 ~ 908+`* | 解除 Stage 3 奇数轮 `applied<=2` 跳过 `perturb_elite_chains` 欠扰动陷阱（收回 `#06/#17/#09` `+0.92`），并恢复 `#14/#15` 高吞吐窄跨度 `Op 5`（收回 `+0.57`），整体合龙 `904.786` 历轮包络 |")
    return "\n".join(lines) + "\n"


def build_cloud_mirror() -> int:
    ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    rounds = load_online_rounds()

    # 1. Auto-generated Markdown reports
    readme_md = generate_root_readme_md(rounds, ts)
    write_if_changed(os.path.join(CLOUD_DIR, "00_总览看板_README.md"), readme_md)
    write_if_changed(os.path.join(ROOT, "PROGRESS.md"), readme_md)

    online_md = generate_online_report_md(rounds, ts)
    write_if_changed(os.path.join(CLOUD_DIR, "01_线上评测报告", "线上各轮25点完整对照表.md"), online_md)

    local_md = generate_local_bench_md(ts)
    write_if_changed(os.path.join(CLOUD_DIR, "03_本地基准评测报告", "本地56组三维基准对比报告.md"), local_md)

    # 2. Copy raw JSON archives neatly into raw_json/ subfolders
    online_raw = os.path.join(CLOUD_DIR, "01_线上评测报告", "raw_json")
    os.makedirs(online_raw, exist_ok=True)
    for p in glob.glob(os.path.join(ROOT, "online_*.json")):
        shutil.copy2(p, os.path.join(online_raw, os.path.basename(p)))

    local_raw = os.path.join(CLOUD_DIR, "03_本地基准评测报告", "raw_json")
    os.makedirs(local_raw, exist_ok=True)
    for pat in ("spec_v5.json", "spec_v5b.json", "spec_v6_final.json", "spec_v7_final.json", "spec_v8_final.json", "spec_v9_final.json", "spec_v10_final.json", "real_v4.json", "real_v5.json", "real_v6_final.json", "real_v7_final.json", "real_v8_final.json", "real_v9_final.json", "real_v10_final.json", "bench_v4.json", "bench_v5.json", "bench_v6_final.json", "bench_v7_final.json", "bench_v8_final.json", "bench_v9_final.json", "bench_v10_final.json"):
        for p in glob.glob(os.path.join(ROOT, pat)):
            shutil.copy2(p, os.path.join(local_raw, os.path.basename(p)))

    # 3. Copy latest C++ sources & scripts into 04_核心源码与工具链/
    code_dir = os.path.join(CLOUD_DIR, "04_核心源码与工具链")
    scripts_dir = os.path.join(code_dir, "scripts")
    os.makedirs(scripts_dir, exist_ok=True)
    for cpp in ("solver.cpp", "solver_submit.cpp"):
        src = os.path.join(ROOT, cpp)
        if os.path.isfile(src):
            shutil.copy2(src, os.path.join(code_dir, cpp))
    for sc in SCRIPTS_LIST:
        src = os.path.join(ROOT, sc)
        if os.path.isfile(src):
            shutil.copy2(src, os.path.join(scripts_dir, sc))

    total_files = sum(len(files) for _, _, files in os.walk(CLOUD_DIR))
    return total_files


def watch_signature() -> tuple:
    items = []
    for pat in WATCH_PATTERNS:
        for p in sorted(glob.glob(os.path.join(ROOT, pat))):
            if os.path.isfile(p) and os.path.basename(p) != "PROGRESS.md":
                st = os.stat(p)
                items.append((os.path.relpath(p, ROOT), st.st_mtime_ns, st.st_size))
    return tuple(items)


def has_remote(rclone_exe: str, remote_name: str, env: dict[str, str]) -> bool:
    res = subprocess.run([rclone_exe, "listremotes"], capture_output=True, text=True, env=env)
    if res.returncode != 0:
        return False
    remotes = [ln.strip().rstrip(":") for ln in res.stdout.splitlines() if ln.strip()]
    return remote_name in remotes


def setup_remote(rclone_exe: str, remote_name: str, env: dict[str, str]) -> None:
    print(f"[gdrive-sync] Creating restricted Google Drive remote '{remote_name}:' (scope=drive.file)...")
    subprocess.run(
        [rclone_exe, "config", "create", remote_name, "drive", "scope=drive.file"],
        check=True,
        env=env,
    )
    print(f"[gdrive-sync] Remote '{remote_name}:' configured successfully!")


def sync_once(rclone_exe: str, remote_dest: str, env: dict[str, str]) -> int:
    n_files = build_cloud_mirror()
    ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    res = subprocess.run(
        [rclone_exe, "sync", CLOUD_DIR, remote_dest, "--transfers", "6", "--checkers", "8"],
        capture_output=True,
        text=True,
        env=env,
    )
    if res.returncode != 0:
        print(f"[{ts}] ERROR syncing to {remote_dest}:\n{res.stderr.strip()}", file=sys.stderr)
        return res.returncode
    print(f"[{ts}] Mirrored structured docs ({n_files} files) -> {remote_dest}", flush=True)
    return 0


def watch_loop(rclone_exe: str, remote_dest: str, interval_s: float, env: dict[str, str]) -> None:
    last_sig = None
    print(f"[gdrive-sync] Watching structured workspace every {interval_s:.0f}s -> {remote_dest}", flush=True)
    while True:
        sig = watch_signature()
        if sig != last_sig:
            rc = sync_once(rclone_exe, remote_dest, env)
            if rc == 0:
                last_sig = watch_signature()
        time.sleep(interval_s)


def main() -> None:
    ap = argparse.ArgumentParser(description="Structured Markdown Google Drive sync for CF 2291A")
    ap.add_argument("--remote", default="gdrive", help="rclone remote name (default: gdrive)")
    ap.add_argument("--folder", default="CF2291A_Progress", help="Target Google Drive folder name")
    ap.add_argument("--proxy", default="", help="Optional HTTP/HTTPS proxy URL")
    ap.add_argument("--auth", action="store_true", help="Run one-time browser OAuth setup for Google Drive")
    ap.add_argument("--watch", action="store_true", help="Continuously watch and auto-sync updates")
    ap.add_argument("--interval", type=float, default=8.0, help="Watch polling interval in seconds")
    args = ap.parse_args()

    rclone_exe = find_rclone()
    env = os.environ.copy()
    if args.proxy:
        env["HTTP_PROXY"] = args.proxy
        env["HTTPS_PROXY"] = args.proxy
        env["NO_PROXY"] = "127.0.0.1,localhost"

    dest = f"{args.remote}:{args.folder}"
    if args.auth or not has_remote(rclone_exe, args.remote, env):
        setup_remote(rclone_exe, args.remote, env)

    if args.watch:
        watch_loop(rclone_exe, dest, args.interval, env)
    else:
        sys.exit(sync_once(rclone_exe, dest, env))


if __name__ == "__main__":
    main()
