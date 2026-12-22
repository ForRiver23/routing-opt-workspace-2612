import json
import subprocess
import sys

def compare_json(p_old: str, p_new: str, label: str):
    d_old = json.load(open(p_old, encoding="utf-8"))
    d_new = json.load(open(p_new, encoding="utf-8"))
    m_old = {r["name"]: r for r in d_old["results"]}
    m_new = {r["name"]: r for r in d_new["results"]}
    names = sorted(m_new.keys())
    print(f"\n=== {label} ===")
    print(f"Old ({p_old}): {d_old['total_points']:.6f} ({d_old['valid']}/{d_old['count']})")
    print(f"New ({p_new}): {d_new['total_points']:.6f} ({d_new['valid']}/{d_new['count']})")
    diff = d_new["total_points"] - d_old["total_points"]
    print(f"Net Gain: {diff:+.6f} pts ({diff/max(1,len(names)):+.6f} pt/test)")
    wins, losses = 0, 0
    for nm in names:
        o = m_old.get(nm, {}).get("points", 0.0)
        n = m_new[nm].get("points", 0.0)
        d = n - o
        if d > 1e-4:
            wins += 1
        elif d < -1e-4:
            losses += 1
        print(
            f"  {nm:34s}: {o:10.6f} -> {n:10.6f} ({d:+9.6f}) | "
            f"G: {m_old.get(nm,{}).get('G',0):8.1f}->{m_new[nm].get('G',0):8.1f} | "
            f"E: {m_old.get(nm,{}).get('E',0):6.2f}->{m_new[nm].get('E',0):6.2f} | "
            f"t={m_new[nm].get('time_s',0):.3f}s"
        )
    print(f"Record: {wins} wins, {losses} losses, {len(names)-wins-losses} ties")

if __name__ == "__main__":
    if len(sys.argv) == 4:
        compare_json(sys.argv[1], sys.argv[2], sys.argv[3])
