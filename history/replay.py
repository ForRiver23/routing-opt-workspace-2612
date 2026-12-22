"""Local repeatability check of unmodified submission archives. No network access."""
import argparse
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import random
import subprocess
import tempfile
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
VERSIONS = (8, 9, 10)
FLAGS = ["-std=c++23", "-O2"]


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--compiler", required=True)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--output", type=Path, default=HERE / "replay.json")
    args = ap.parse_args()
    if args.output.exists():
        ap.error("Select a new --output to retain the previous results")
    gcc = Path(args.compiler).resolve(strict=True)
    env = os.environ.copy()
    env["PATH"] = str(gcc.parent) + os.pathsep + env["PATH"]
    sources = {str(v): ROOT / f"solver_submit_v{v}_backup.cpp" for v in VERSIONS}
    sources["judge"] = ROOT / "official_scorer" / "files" / "local_scorer.cpp"
    paths = []
    for folder, pattern in [("tests", "spec*.in"), ("tests_real", "real*.in"), ("tests", "bench*.in")]:
        paths.extend(sorted((ROOT / folder).glob(pattern)))
    assert len(paths) == len({p.stem for p in paths}) == 56
    data = {
        "compiler": subprocess.check_output([gcc, "--version"], text=True).splitlines()[0],
        "flags": FLAGS, "jobs": args.jobs,
        "source_sha256": {p.relative_to(ROOT).as_posix(): sha(p) for p in sources.values()},
        "input_sha256": {p.stem: sha(p) for p in paths},
        "runs": [],
    }
    print(data["compiler"], flush=True)
    with tempfile.TemporaryDirectory(prefix="cf2291-history-") as tmp:
        folder = Path(tmp)
        def build(key):
            binary = folder / (key + ".exe")
            subprocess.run([gcc, *FLAGS, sources[key], "-o", binary], check=True, env=env)
            return binary
        with concurrent.futures.ThreadPoolExecutor(max_workers=min(3, args.jobs)) as pool:
            bins = dict(zip(sources, pool.map(build, sources)))
        print("Rebuilt all three versions and the scorer", flush=True)

        def score_case(job):
            index, path, repeat = job
            # Each version occupies each execution position exactly once per case.
            offset = (index + repeat) % 3
            order = VERSIONS[offset:] + VERSIONS[:offset]
            if index % 2:
                order = order[::-1]
            out = folder / (path.stem + ".out")
            results = []
            for v in order:
                with path.open("rb") as inp, out.open("wb") as answer:
                    t0 = time.perf_counter()
                    subprocess.run([bins[str(v)]], stdin=inp, stdout=answer, env=env,
                                   timeout=15, check=True)
                    elapsed = time.perf_counter() - t0
                check = subprocess.run([bins["judge"], path, out], env=env, text=True,
                                       capture_output=True, timeout=10)
                if check.returncode not in (0, 1):
                    raise RuntimeError(check.stderr)
                info = dict(line.split(": ", 1) for line in check.stdout.splitlines() if ": " in line)
                row = dict(name=path.stem, version=v, repeat=repeat + 1, time_s=round(elapsed, 6),
                           valid=info["valid"] == "yes", points=float(info["points"]),
                           answer_sha256=sha(out))
                if row["valid"]:
                    cost, budget = map(int, info["cost"].split("/"))
                    row.update(cost=cost, budget=budget, G=float(info["gain"]), E=float(info["risk"]))
                else:
                    row["reason"] = info.get("reason")
                results.append(row)
            return results

        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
            for repeat in range(3):
                jobs = [(i, p, repeat) for i, p in enumerate(paths)]
                random.Random(2291 + repeat).shuffle(jobs)
                for rows in pool.map(score_case, jobs):
                    data["runs"].extend(rows)
                    if len(data["runs"]) % 42 == 0:
                        print(f'{len(data["runs"])}/504', flush=True)
                print("repeat", repeat+1, {v: round(sum(r["points"] for r in data["runs"]
                      if r["repeat"] == repeat+1 and r["version"] == v), 6) for v in VERSIONS}, flush=True)
                progress = args.output.with_suffix(".partial.json")
                progress.write_text(json.dumps(data, indent=2), encoding="utf-8")
    assert len(data["runs"]) == 504
    progress.rename(args.output)
    print("Saved", args.output, flush=True)


if __name__ == "__main__":
    main()
