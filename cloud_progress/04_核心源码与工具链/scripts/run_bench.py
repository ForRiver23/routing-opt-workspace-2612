import argparse
import glob
import json
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor, as_completed

def parse_official_scorer_output(text: str):
    lines = [ln.strip() for ln in text.strip().splitlines() if ln.strip()]
    data = {"valid": False, "points": 0.0, "reason": ""}
    for ln in lines:
        if ln.startswith("valid:"):
            data["valid"] = (ln.split(":", 1)[1].strip() == "yes")
        elif ln.startswith("reason:"):
            data["reason"] = ln.split(":", 1)[1].strip()
        elif ln.startswith("cost:"):
            parts = ln.split(":", 1)[1].strip().split("/")
            data["cost"] = int(parts[0].strip())
            data["budget"] = int(parts[1].strip())
        elif ln.startswith("gain:"):
            data["G"] = float(ln.split(":", 1)[1].strip())
        elif ln.startswith("risk:"):
            data["E"] = float(ln.split(":", 1)[1].strip())
        elif ln.startswith("points:"):
            data["points"] = float(ln.split(":", 1)[1].strip())
    return data

def score_existing(test_path: str, out_path: str, scorer_exe: str):
    base = os.path.splitext(os.path.basename(test_path))[0]
    sc = subprocess.run(
        [scorer_exe, test_path, out_path],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    if sc.returncode not in (0, 1):
        return {"name": base, "valid": False, "points": 0.0, "time_s": 0.0, "reason": sc.stderr.strip()}
    info = parse_official_scorer_output(sc.stdout)
    info["name"] = base
    info["time_s"] = 0.0
    return info

def run_single(test_path: str, solver_exe: str, scorer_exe: str, out_dir: str):
    base = os.path.splitext(os.path.basename(test_path))[0]
    out_path = os.path.join(out_dir, f"{base}.out")

    with open(test_path, "rb") as fin, open(out_path, "wb") as fout:
        t0 = time.perf_counter()
        try:
            proc = subprocess.run(
                [solver_exe],
                stdin=fin,
                stdout=fout,
                stderr=subprocess.PIPE,
                timeout=10.0,
            )
            elapsed = time.perf_counter() - t0
        except subprocess.TimeoutExpired:
            elapsed = time.perf_counter() - t0
            return {
                "name": base,
                "valid": False,
                "points": 0.0,
                "time_s": elapsed,
                "reason": "TimeoutExpired (>10.0s)",
            }

    if proc.returncode != 0:
        return {
            "name": base,
            "valid": False,
            "points": 0.0,
            "time_s": elapsed,
            "reason": f"RuntimeError(rc={proc.returncode}): {proc.stderr.decode('utf-8', 'replace')[:120]}",
        }

    sc = subprocess.run(
        [scorer_exe, test_path, out_path],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    if sc.returncode not in (0, 1):
        return {
            "name": base,
            "valid": False,
            "points": 0.0,
            "time_s": elapsed,
            "reason": f"ScorerError: {sc.stderr.strip()}",
        }
    info = parse_official_scorer_output(sc.stdout)
    info["name"] = base
    info["time_s"] = elapsed
    return info

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--solver", default="solver.exe")
    parser.add_argument("--scorer", default="official_scorer.exe")
    parser.add_argument("--pattern", default="tests/bench*.in")
    parser.add_argument("--jobs", type=int, default=1)
    parser.add_argument("--score-only", action="store_true")
    parser.add_argument("--save-json", default="")
    args = parser.parse_args()

    root = os.path.dirname(os.path.abspath(__file__))
    solver_exe = os.path.abspath(os.path.join(root, args.solver))
    scorer_exe = os.path.abspath(os.path.join(root, args.scorer))
    out_dir = os.path.join(root, "outputs")
    os.makedirs(out_dir, exist_ok=True)

    tests = sorted(glob.glob(os.path.join(root, args.pattern)))
    if not tests:
        print("No tests matched:", args.pattern)
        sys.exit(1)

    results = []
    if args.score_only:
        for tp in tests:
            base = os.path.splitext(os.path.basename(tp))[0]
            results.append(score_existing(tp, os.path.join(out_dir, f"{base}.out"), scorer_exe))
    elif args.jobs <= 1:
        for tp in tests:
            results.append(run_single(tp, solver_exe, scorer_exe, out_dir))
    else:
        with ThreadPoolExecutor(max_workers=args.jobs) as ex:
            futs = {ex.submit(run_single, tp, solver_exe, scorer_exe, out_dir): tp for tp in tests}
            for fut in as_completed(futs):
                results.append(fut.result())
        results.sort(key=lambda r: r["name"])

    print(f"{'Test':34s} | {'Valid':5s} | {'Points':14s} | {'Time(s)':7s} | {'Gain(G)':10s} | {'Risk(E)':8s} | {'Cost/B':7s} | Note")
    print("-" * 110)
    total_pts = 0.0
    valid_cnt = 0
    max_time = 0.0
    for r in results:
        v = r.get("valid", False)
        pts = r.get("points", 0.0)
        tm = r.get("time_s", 0.0)
        max_time = max(max_time, tm)
        if v:
            valid_cnt += 1
            total_pts += pts
            cb = r.get("cost", 0) / max(1, r.get("budget", 1))
            note = "TLE>5s!" if tm > 5.0 else ""
            print(
                f"{r['name']:34s} | {'OK':5s} | {pts:14.10f} | {tm:7.3f} | "
                f"{r.get('G',0):10.3f} | {r.get('E',0):8.3f} | {cb:7.4f} | {note}"
            )
        else:
            print(f"{r['name']:34s} | {'FAIL':5s} | {0.0:14.10f} | {tm:7.3f} | {'-':10s} | {'-':8s} | {'-':7s} | {r.get('reason','')}")
    print("-" * 110)
    print(f"Valid: {valid_cnt}/{len(results)} | Total Points: {total_pts:.10f} (Avg: {total_pts/len(results):.6f}) | Max Time: {max_time:.3f}s")

    if args.save_json:
        with open(os.path.join(root, args.save_json), "w", encoding="utf-8") as f:
            json.dump({"total_points": total_pts, "valid": valid_cnt, "count": len(results), "results": results}, f, indent=2)

if __name__ == "__main__":
    main()
