"""Rebuild the historical tables. Run after replay.py, with the same inputs."""
from collections import Counter, defaultdict
from decimal import Decimal as D, ROUND_HALF_UP
from datetime import datetime, timezone, timedelta
from hashlib import sha256
from pathlib import Path
from statistics import mean, median
import json
import math
import re
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT))
from gen_realistic_25 import REAL_SPECS

VERSIONS = range(4, 11)
RECENT = (8, 9, 10)
IDS = dict(zip(VERSIONS, (402645377, 402652506, 402661694, 402695796,
                          402707180, 402718061, 402821217)))
SUITES = {"spec": 6, "real": 25, "bench": 25}
POINTS = range(1, 26)
ZERO = D(0)


def load(path):
    return json.loads(path.read_text(encoding="utf-8-sig"), parse_float=D)


def td(x):
    return x.quantize(D(".001"), rounding=ROUND_HALF_UP)


def tally(diffs):
    return "/".join(str(sum(test(d) for d in diffs)) for test in
                    (lambda d: d > 0, lambda d: d < 0, lambda d: d == 0))


def base_file(s, v):
    return ROOT / (f"{s}_v{v}" + ("_final" if v >= 6 else "") + ".json")


def read_inputs():
    inputs, groups = {}, {}
    for spec in REAL_SPECS:
        groups[f"real{spec.idx:02}_{spec.name}"] = spec.matrix_type
    for s, n in SUITES.items():
        folder = ROOT / ("tests_real" if s == "real" else "tests")
        paths = sorted(folder.glob(s + "*.in"))
        assert len(paths) == n
        for path in paths:
            with path.open(encoding="utf-8") as f:
                size, _, budget = map(int, next(f).split())
                q = sum(D(next(f).split()[0]) for _ in range(size))
            inputs[path.stem] = size, budget, q, sha256(path.read_bytes()).hexdigest()
    assert set(groups) == {k for k in inputs if k.startswith("real")}
    return inputs, groups


def factors(inp, x):
    n, budget, q, _ = inp
    assert x["valid"] and x["budget"] == budget and 0 <= x["cost"] <= budget
    u = q + 100 * (n - 1)
    qual = float((q + x["G"]) / u) if u else 1.0
    return math.log(qual), -0.002 * float(x["E"]), -x["cost"] / budget


def audit_local(inputs, row):
    if row["valid"]:
        result = 100 * math.exp(sum(factors(inputs[row["name"]], row)))
        assert abs(result - float(row["points"])) < 5.1e-11, (row["name"], result)
    else:
        assert row["points"] == 0


def decompose(inp, after, before):
    # A logarithmic mean converts the three differences in log score to points.
    a, b = factors(inp, after), factors(inp, before)
    delta = [x - y for x, y in zip(a, b)]
    d = sum(delta)
    weight = 100 * math.exp(sum(b)) * (math.expm1(d) / d if d else 1.0)
    result = [x * weight for x in delta]
    assert abs(sum(result) - float(after["points"] - before["points"])) < 1.1e-10
    return result


def online_history():
    records, scores, displayed, discrepancy = {}, {}, {}, {}
    api = {x["id"]: x for x in load(HERE / "contest_status.json")}
    for v, sub in IDS.items():
        meta = load(ROOT / f"online_{sub}.json")
        assert int(meta["submission_id"]) == sub and meta.get("version", f"v{v}") == f"v{v}"
        rows = {x["test"]: x for x in meta["tests"]}
        assert len(meta["tests"]) == 25 and set(rows) == set(POINTS)
        assert all(x["verdict"] == "OK" for x in rows.values())
        scores[v] = {i: r["points"] for i, r in rows.items()}
        records[v] = rows
        total = sum(scores[v].values())
        error = meta.get("total_points", meta.get("total_points_exact")) - total
        if error:
            discrepancy[v] = error
        entry = api[sub]
        assert entry["handle"] == "ForRiver" and entry["problem"] == "A" and entry["passedTestCount"] == 25
        display = entry["points"]
        assert display == sum(map(td, scores[v].values()))
        assert meta.get("displayed_points", meta.get("total_points_cf_displayed", display)) == display
        displayed[v] = display
    return records, scores, displayed, discrepancy


def local_history(inputs):
    archives = {}
    for s, n in SUITES.items():
        expected = {k for k in inputs if k.startswith(s)}
        for path in sorted(ROOT.glob(f"{s}_*.json")):
            version = re.match(r"\w+_v(\d+)", path.stem)
            if version and int(version[1]) > max(VERSIONS):
                continue
            m = load(path)
            rows = {x["name"]: x for x in m["results"]}
            assert set(rows) == expected and len(m["results"]) == m["count"] == n
            assert sum(x["valid"] for x in rows.values()) == m["valid"]
            assert abs(sum(x["points"] for x in rows.values()) - m["total_points"]) < D("1e-8")
            for x in rows.values():
                audit_local(inputs, x)
            archives[path] = rows
    chosen = {v: {k: x for s in SUITES for k, x in archives[base_file(s, v)].items()}
              for v in VERSIONS}
    return archives, chosen


def repeats(inputs):
    replay = load(HERE / "replay.json")
    assert replay["input_sha256"] == {k: a[-1] for k, a in inputs.items()}
    for path, digest in replay["source_sha256"].items():
        assert sha256((ROOT / path).read_bytes()).hexdigest() == digest
    runs = {}
    for row in replay["runs"]:
        audit_local(inputs, row)
        key = row["repeat"], row["version"], row["name"]
        assert key not in runs
        runs[key] = row
    assert set(runs) == {(r, v, k) for r in (1, 2, 3) for v in RECENT for k in inputs}
    return replay, runs


def columns(lines, heads):
    lines += ["", "| " + " | ".join(heads) + " |",
              "|:---|" + " ---: |" * (len(heads) - 1)]


def add(lines, *values):
    lines.append("| " + " | ".join(map(str, values)) + " |")


def report():
    inputs, groups = read_inputs()
    records, online, display, errors = online_history()
    archives, local = local_history(inputs)
    replay, runs = repeats(inputs)
    copies = list((ROOT / "cloud_progress").glob("*/raw_json/*.json"))
    assert all(p.read_bytes() == (ROOT / p.name).read_bytes() for p in copies)
    print("local files, observations, duplicate files", len(archives), sum(map(len, archives.values())), len(copies))
    print("header minus sum", errors)
    print("replay", len(runs), Counter(x["valid"] for x in runs.values()))
    status = sorted(load(HERE / "contest_status.json"),key=lambda x:x["id"])
    versions = {num: f"v{v}" for v,num in IDS.items()}
    dtz = timezone(timedelta(hours=8))
    lines = ["# CF 2291A 逐点对照与复算记录", "", "## v11 开发前的账户记录", "",
             "数据取自 [Codeforces 公开接口](https://codeforces.com/api/contest.status?contestId=2291&handle=ForRiver&from=1&count=100)，"
             "可查看[查询时保存的关键字段](contest_status.json)。提交时间用北京时间。"
             "提交号与本地版本能一一对应的七次列为主线，其余保留独立记录。"]
    columns(lines, ["时间","提交号","版本","评测结果","通过数","页面分","最长耗时 ms"])
    for x in status:
        sub = x["id"]
        assert x["handle"] == "ForRiver" and x["problem"] == "A"
        stamp = datetime.fromtimestamp(x["creationTimeSeconds"], dtz).strftime("%m-%d %H:%M:%S")
        add(lines, stamp, f"[{sub}](https://codeforces.com/contest/2291/submission/{sub})",
            versions.get(sub,"—"),x["verdict"],x["passedTestCount"],
            f"{x['points']:.3f}" if x["points"] is not None else "—",x["timeConsumedMillis"])
    lines += ["","## 线上七轮","",
              "页面分采用官方接口数值。七轮都与各点先舍入到三位再求和的结果一致。本文分差与逐点合计均保留原始精度计算。胜、负、平依次列出，无容差。"]
    columns(lines, ["版本", "提交号", "页面分", "逐点合计", "较上轮", "胜/负/平", "严格创新高", "逐点最高之和", "平均耗时 ms"])
    best = {}
    for v in VERSIONS:
        scores = online[v]
        diffs = [scores[i] - online[v-1][i] for i in POINTS] if best else []
        new = sum(scores[i] > best[i] for i in POINTS) if best else "—"
        best = {i: max(scores[i], best.get(i, ZERO)) for i in POINTS}
        add(lines, f"v{v}", IDS[v], display.get(v, "—"), f"{sum(scores.values()):.6f}",
            f"{sum(diffs):+.6f}" if diffs else "—", tally(diffs) if diffs else "—", new,
            f"{sum(best.values()):.6f}", f"{mean(x['time_ms'] for x in records[v].values()):.2f}")
    lines += ["", "## 线上 25 点", "", "按 v10 距该点七轮最高分的差距降序排列。末列为正数或零。"]
    columns(lines, ["点", *[f"v{v}" for v in VERSIONS], "最高版本", "v10−v8", "v10−v9", "最高−v10"])
    order = sorted(POINTS, key=lambda i: online[10][i] - best[i])
    for i in order:
        winners = [v for v in VERSIONS if online[v][i] == best[i]]
        add(lines, f"#{i:02}", *[f"{online[v][i]:.5f}" for v in VERSIONS],
            "全平" if len(winners) == 7 else "/".join(f"v{v}" for v in winners),
            *[f"{online[10][i]-online[v][i]:+.5f}" for v in (8, 9)], f"{best[i]-online[10][i]:.5f}")
    lines += ["", "## 本地历史归档", "", "v4、v5 取无后缀文件，v6 至 v10 取 final。v4 的 spec05 超时记零。"]
    columns(lines, ["版本", *SUITES, "合计", "较上轮", "有效数", "线上变化"])
    prev = None
    for v in VERSIONS:
        totals = [sum(x["points"] for k, x in local[v].items() if k.startswith(s)) for s in SUITES]
        add(lines, f"v{v}", *[f"{a:.6f}" for a in totals], f"{sum(totals):.6f}",
            f"{sum(totals)-prev:+.6f}" if prev else "—", sum(x["valid"] for x in local[v].values()),
            f"{sum(online[v].values())-sum(online[v-1].values()):+.6f}" if prev else "—")
        prev = sum(totals)
    sections = {s: [k for k in inputs if k.startswith(s)] for s in SUITES}
    sections["合计"] = list(inputs)
    for group in sorted(set(groups.values())):
        sections[group] = [k for k in groups if groups[k] == group]
    lines += ["", "## 历史分差拆解", "", "各行均为分数贡献。最后六行按 Real 生成器的矩阵类型拆分，与 Real 行范围重叠。"]
    for a, b in [(10, 8), (9, 8), (10, 9)]:
        lines += ["", f"### v{a} 减 v{b}"]
        columns(lines, ["组别", "胜/负/平", "协同 G", "风险 E", "成本占比", "净分差"])
        for label, keys in sections.items():
            diffs = [local[a][k]["points"] - local[b][k]["points"] for k in keys]
            parts = zip(*(decompose(inputs[k], local[a][k], local[b][k]) for k in keys))
            add(lines, label, tally(diffs), *[f"{sum(x):+.5f}" for x in parts], f"{sum(diffs):+.5f}")
    lines += ["", "## 同机复跑", "", f"每格为一整套测试的总分。使用 {replay['compiler']}，"
              f"参数 {' '.join(replay['flags'])}，并发 {replay['jobs']}。原输入与源码的 SHA-256 已核对。"]
    columns(lines, ["套件", "轮次", "v8", "v9", "v10", "v9−v8", "v10−v8", "v10−v9"])
    rep = (1, 2, 3)
    for label, keys in sections.items():
        scores = [[sum(runs[r, v, k]["points"] for k in keys) for v in RECENT] for r in rep]
        avg = [mean(col) for col in zip(*scores)]
        for i, row in zip((*rep, "均值"), [*scores, avg]):
            a, b, c = row
            add(lines, label, i, *[f"{x:.6f}" for x in row],
                *[f"{x:+.6f}" for x in [b-a, c-a, c-b]])
    lines += ["", "## 56 例逐项复核", "",
              "前三列分数为历史归档，变化均以 v8 为基线。复跑列是同一轮 v10 减 v8，未取各次最大值。"]
    columns(lines, ["样本", "v8", "v9", "v10", "原差", "复跑 1", "复跑 2", "复跑 3", "复跑均差"])
    for label in SUITES:
        for k in sections[label]:
            diff = [runs[r, 10, k]["points"] - runs[r, 8, k]["points"] for r in rep]
            add(lines, k, *[f"{local[v][k]['points']:.4f}" for v in RECENT],
                f"{local[10][k]['points'] - local[8][k]['points']:+.4f}",
                *[f"{x:+.4f}" for x in diff + [mean(diff)]])
    lines += ["", "## 核验范围", "",
              f"- 线上按编号对齐七轮共 {len(POINTS) * len(VERSIONS)} 条记录。v6 文件头较逐点和多 {errors[6]:.10f} 分，按逐点和计算。",
              f"- 已逐项校验 {len(archives)} 份本地记录中的 {sum(map(len, archives.values()))} 个观察值。"
              f"其中选入主表 {sum(map(len, local.values()))} 条，未把其他试验版当作独立轮次。",
              f"- 镜像目录中的 {len(copies)} 个 JSON 和根目录原件逐字节一致，均不重复计入。",
              "- 评分分解使用对数平均。对同一实例，分别求质量因子、风险因子、成本因子的对数变化，乘以新旧分数的对数平均。三项之和等于分差，显示舍入前各点残差小于 1.1 × 10⁻¹⁰。",
              "- 本地数据的分数按输入 Q、N、预算与记录中的 G、E、成本重算，失败项检查分数为零。计时来自本机墙钟，不能直接换算为 Codeforces CPU 时间。",
              "- [本地复跑原始值](replay.json) · [复跑脚本](replay.py) · [核算脚本](analyze.py)"]
    (HERE / "对照明细.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("Verified arithmetic, time series, input and replay provenance")


if __name__ == "__main__":
    report()
