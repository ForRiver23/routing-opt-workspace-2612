# Multi-Agent Collaboration Routing — Cloud Development Workspace (`v4 → v16_ab`)

Self-contained C++23 heuristic optimization workspace, benchmark suite, official scorer, packer toolchain, and complete experimental & online Judge Protocol archive (`v4` through `v16_a`, `v16_b`, and merged `v16_ab`).

---

## 1. Quickstart for Cloud Linux / Windows Development

### Build Official Scorer & Current Best Online Solver (`v15`, `913.101` pts)
```bash
# 1. Compile official local scorer
g++ -std=c++23 -O2 -Wall -Wextra official_scorer/files/local_scorer.cpp -o official_scorer_bin

# 2. Compile readable root solver (v15) or any version in versions/
g++ -std=c++23 -O2 -Wall -Wextra -Werror -Wpedantic -Wno-psabi solver.cpp -o solver_bin

# 3. Run on a single benchmark instance and score
./solver_bin < tests_real/real23_n480_coupled_workflow.in > /tmp/test.out
./official_scorer_bin tests_real/real23_n480_coupled_workflow.in /tmp/test.out

# 4. Run full 56-test local benchmark suite (25 bench + 6 spec + 25 real)
python3 run_bench.py --solver ./solver_bin --scorer ./official_scorer_bin --pattern "tests/*.in" --jobs 8
python3 run_bench.py --solver ./solver_bin --scorer ./official_scorer_bin --pattern "tests_real/*.in" --jobs 8

# 5. Pack readable solver.cpp -> < 65,535 B pure-ASCII submission file
python3 tools/pack_submit_v16.py
```

### Runtime & Submission Constraints
- **Compiler Target**: `GNU G++23 14.2 (64-bit)` (`-std=c++23 -O2`). Note `#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt,fma")` and `HOT_NOINL` (`optimize("O3")`) are active inside the source.
- **Limits**: `5.0 s` time limit (internal guard `max(CPU, 0.60 * wall) >= 4.68 s`), `256 MB` memory, strict source size **`< 65,535` bytes** (both LF & CRLF, pure ASCII).
- **Scoring Formula** (`official_scorer/files/local_scorer.cpp`):
  $$\text{Points} = 100 \cdot \frac{\sum q_i + G}{\sum q_i + 100(N-1)} \cdot e^{-C/B} \cdot e^{-0.002 E}$$
  subject to hard precedence edges ($u \prec v$), position windows ($l_u \le \text{pos}[u] \le r_u$), and hard token budget ($C \le B$, where $C = \sum_{k=1}^N (p^{\text{in}}_{\pi_k} \cdot \text{context}_k + p^{\text{out}}_{\pi_k} \cdot O_{\pi_k})$).

---

## 2. Repository Layout

| Path | Contents |
|---|---|
| `solver.cpp` / `solver_submit.cpp` | Current online highest-total baseline (**v15**, `#403120788`, **`913.101`**, `56,580 B` LF / `56,982 B` CRLF) |
| `versions/v16_a/` | **v16 Track A** (`+4.847` net / 252 holdouts, `36/36` certified optima): 2,048-parent Zobrist prefix-set DAG DP (`archive.patch`) + narrow-window rolling 64-bit exact frontier DP (`exact.patch`) |
| `versions/v16_b/` | **v16 Track B** (`+6.130` net / 252 holdouts, `#403142984` `913.041` online probe w/ **5 new all-time test records**): `91.03%` window-implied CSR dependency filtering (`1.201x` pure speed) + odd cache-line `edge_pitch` + `Op 2` non-root duplicate-draw fallback (`track_b.patch`) |
| `versions/v16_ab/` | **v16 A+B Merged Candidate (`ab_fast_exact`, `60,308 B` LF / `60,714 B` CRLF)**: Combines Track B `c4` + Track A `2048-archive` + fast-bailout narrow-window exact DP (`+0.0250/case` over v15 and `18/18` certified optima on 196-case 6-way dev shoot-out) |
| `versions/v11..v15/` & `versions/backups/` | Complete readable & packed `.cpp` sources, `README.md` validation reports, `release.json` manifests, and ablation CSVs across `v4..v15` |
| `v15_analysis/` | Dual-model mathematical & empirical bottleneck reports (`astra/` & `carbon/`), including 3/4-cycle anti-WSPT conflict packing lower bound & Hungarian Lagrangian upper bound (`bound_analyzer.cpp`, `bounds_252.csv`) |
| `online_protocols/` | Exact 25-test Judge Protocol JSONs (`online_402645377.json` .. `online_403142984.json`) |
| `tests/` & `tests_real/` | 56 local benchmark instances (`bench01..25`, `spec01..06`, `sample1..2`, `real01..25`) |
| `tools/` | `pack_submit_v16.py` (`__int128_t`-safe phrase packer), `generate_v15.py`, `varied.py` (49-template instance generators) |
| `VERSIONS_RESULTS.md` | Detailed per-version online & local test results, per-test 25-point table, and proven vs disproven mechanisms |

---

## 3. Online Evaluation Summary (`v4 → v16_b`, 25 Official Tests)

| Version | Submission ID | Displayed Score | Exact Sum | Time Range (ms) | Peak Mem (MB) | Rank (at time) | Cumulative Envelope | Key Architectural Milestone |
|---|---:|---:|---:|---|---:|---|---:|---|
| **v4** | `402645377` | **`881.788`** | `881.788750` | `3812–4484` | `10` | — | `881.788` | Initial baseline (WSPT + basic SA) |
| **v5** | `402652506` | **`899.403`** | `899.400316` | `3468–4515` | `20` | — | `899.403` | Hungarian seed + tightened windows + two-chain DP |
| **v6** | `402661694` | **`898.959`** | `898.959071` | `3046–4593` | `21` | — | `900.514` | Early multi-stage exploration experiment |
| **v7** | `402695796` | **`900.905`** | `900.904646` | `4593–4718` | `21` | — | `901.675` | Sidney max-flow decomposition + macro-chain Held-Karp DP |
| **v8** | `402707180` | **`903.178`** | `903.179357` | `4625–4718` | `24` | #1475 | `903.656` | Bidirectional parent-merge DP + WSPT rank-gap fusion |
| **v9** | `402718061` | **`902.628`** | `902.626609` | `4625–4718` | `24` | — | `904.271` | Cost-repair & schedule tuning |
| **v10** | `402821217` | **`902.577`** | `902.575852` | `4609–4734` | `24` | — | `904.786` | Expanded local search operators |
| **v11** | `402868896` | **`906.032`** | `906.030602` | `4609–4718` | `25` | #1217 / 6594 | `906.487` | LAP-guided b_crit constructor + 9-mode banded two-chain DP |
| **v12** | `402905423` | **`910.859`** | `910.858506` | `3046–4609` | `23` | #671 / 6674 | `910.865` | 19-step variable-depth Op 2 chain repair (+4.827 jump) |
| **v13** | `402933093` | **`911.734`** | `911.734394` | `3343–4718` | `24` | #517 / 6709 | `912.029` | Live meeting-cost pricing + offset block swap across barriers + CPU/wall timer fix |
| **v14** | `402963067` | **`912.226`** | `912.226044` | `4468–4718` | `24` | #467 / 6773 | `912.560` | Sinkhorn row/col scaling opportunity prices + adaptive acceptance target (Top 500) |
| **v15** | `403120788` | **`913.101`** | `913.100903` | `4656–4734` | `25` | #360 / 7164 | `913.375` | Directed-edge frequency guidance + multi-cut acceptance bonus + LCS merge_gaps + eqf12 kernel (Current Best Online) |
| **v16_b** | `403142984` | **`913.041`** | `913.041556` | `4656–4718` | `25` | probe | `913.487` | 91% window-implied CSR arc filtering (1.20x speed) + odd cache-line pitch + Op 2 non-root fallback (5 new test records; envelope -> 913.487) |

---

## 4. Latest Offline Holdout & Merge Results (`v15 → v16_a / v16_b / v16_ab`)

### 4.1 Independent & 4-Way 252-Case Post-Freeze Holdouts (vs `v15`)
| Candidate | Packed Size (LF / CRLF) | Overall 252 Net (Mean & 95% CI vs `v15`) | Win / Loss / Tie | Fresh+Alt 196 Mean | Original 56 Mean | `< 30` Tier | `30–48` Tier | `> 48` Tier | Certified Optima |
|---|---|---|:---:|---:|---:|---:|---:|---:|---:|
| **`v16_a` (`headDeep`)** | `59,706 / 60,116 B` | **`+4.8467`** (`+0.01923 [+0.0110, +0.0280]`) | `146 / 85 / 21` | `+0.02004` | `+0.01641` | `+0.00901` | `+0.01332` | `+0.04176` | **`36 / 36` (100%)** |
| **`v16_b` (`c4`)** | `56,905 / 57,315 B` | **`+6.1304`** (`+0.02433 [+0.0131, +0.0366]`) | `140 / 92 / 20` | `+0.02341` | `+0.02752` | `+0.00681` | `+0.01305` | `+0.06500` | `26 / 36` |
| **`v16_ab` (`ab_fast_exact`)** | `60,308 / 60,714 B` | **`+6.5101`** (`+0.02583 [+0.0161, +0.0358]`) | **`164 / 68 / 20`** | **`+0.02921`** | `+0.01401` | **`+0.01501`** | **`+0.02227`** | **`+0.04447`** | **`36 / 36` (100%)** |

> **4-Way Direct Paired Holdout (`versions/v16_ab/README.md`, 252 inputs / 1,232 runs)**:
> - `v16_ab − v15`: **`+6.51011 [+3.88112, +9.36981]`** (`+0.02583/case [+0.01611, +0.03580]`, `164 W / 68 L / 20 T`, 95% CI > 0 across all 3 score tiers!)
> - `v16_ab − v16_a`: **`+4.07685 [+1.96580, +6.39121]`** (`+0.01618/case [+0.00807, +0.02471]`, `142 W / 85 / 25 T`, 95% CI > 0)
> - `v16_ab − v16_b`: **`+2.37435 [+0.10966, +4.57603]`** (`+0.00942/case [+0.00042, +0.01797]`, `152 W / 83 L / 17 T`, 95% CI > 0)

### 4.2 `v16_ab` 6-Way Same-Core Development Shoot-Out (196 Fresh Inputs, `versions/v16_ab/freeze.json`)
| Arm | Mean Score (196 cases) | Delta vs `v15` | Delta vs `v16_b` | Certified Optima (`18` cases) | Notes |
|---|---:|---:|---:|---:|---|
| `v15` | `39.84713` | `+0.00000` | `-0.01834` | `13–14 / 18` | Online `913.101` baseline |
| `v16_a` | `39.85038` | `+0.00325` | `-0.01509` | `18 / 18` | 2,048-parent prefix-set DP + narrow-window exact DP |
| `v16_b` | `39.86547` | `+0.01834` | `+0.00000` | — | 91% window-implied arc filter + odd pitch + non-root fallback |
| `ab_full` | `39.86693` | `+0.01980` | `+0.00146` | `18 / 18` | Naive union (`v16_b` + `archive` + `exact`) |
| **`ab_fast_exact` (Frozen `v16_ab`)** | **`39.87216`** | **`+0.02503`** | **`+0.00668`** | **`18 / 18`** | **Fast-bailout exact DP + 2,048-parent archive + `v16_b` (`60,714 B` CRLF)** |
| **`ab_arch`** | **`39.87403`** | **`+0.02690`** | **`+0.00856`** | `13 / 18` | `v16_b` + `2,048`-parent archive (no narrow-window exact DP) |

---

## 5. Per-Test Online Trajectory (`#01 .. #25`)

| Test | v4 | v8 | v11 | v12 | v13 | v14 | v15 | v16_b | Best (`v4..v16_b`) | Holder | `v16_b - v15` |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|:---:|---:|
| `#01` | 46.9484 | 47.4043 | 47.5463 | 47.9724 | 48.0951 | 48.1062 | 48.1417 | 48.1823 | **48.1823** | `v16_b` | `+0.0406` |
| `#02` | 42.4373 | 43.1715 | 43.5905 | 43.8306 | 43.8731 | 43.9511 | 43.9363 | 43.9505 | **43.9511** | `v14` | `+0.0142` |
| `#03` | 33.4551 | 34.5430 | 34.7105 | 35.0091 | 35.0143 | 35.0899 | 35.2127 | 35.1531 | **35.2127** | `v15` | `-0.0596` |
| `#04` | 31.9872 | 32.6358 | 32.8170 | 33.1098 | 33.0440 | 33.0564 | 33.1303 | 33.1268 | **33.1303** | `v15` | `-0.0035` |
| `#05` | 29.2337 | 29.8586 | 29.8795 | 30.0149 | 29.9981 | 30.0382 | 30.0765 | 30.0348 | **30.0765** | `v15` | `-0.0417` |
| `#06` | 36.8791 | 38.1822 | 38.4255 | 38.6619 | 38.6215 | 38.6622 | 38.7454 | 38.7359 | **38.7454** | `v15` | `-0.0095` |
| `#07` | 32.0729 | 32.0924 | 32.0924 | 32.1150 | 32.1150 | 32.1150 | 32.0924 | 32.1150 | **32.1150** | `v5` | `+0.0225` |
| `#08` | 39.4125 | 39.6701 | 39.7195 | 39.8219 | 39.8332 | 39.8477 | 39.8292 | 39.8300 | **39.8477** | `v14` | `+0.0008` |
| `#09` | 28.7845 | 29.2173 | 29.2499 | 29.4028 | 29.3668 | 29.3731 | 29.3876 | 29.4020 | **29.4028** | `v12` | `+0.0144` |
| `#10` | 32.7776 | 36.4732 | 36.8235 | 37.1706 | 37.5290 | 37.6695 | 37.8699 | 37.8326 | **37.8699** | `v15` | `-0.0374` |
| `#11` | 45.8267 | 46.5499 | 46.5934 | 46.9463 | 46.9801 | 46.8941 | 46.9276 | 46.9413 | **46.9801** | `v13` | `+0.0136` |
| `#12` | 27.2679 | 27.4743 | 27.5475 | 27.5421 | 27.5438 | 27.5480 | 27.5397 | 27.5068 | **27.5480** | `v14` | `-0.0329` |
| `#13` | 25.2395 | 25.3466 | 25.3706 | 25.4573 | 25.4574 | 25.4627 | 25.4642 | 25.4690 | **25.4690** | `v16_b` | `+0.0048` |
| `#14` | 45.2713 | 46.4106 | 46.4026 | 46.8531 | 46.8992 | 46.9472 | 47.0003 | 46.9310 | **47.0003** | `v15` | `-0.0693` |
| `#15` | 42.2108 | 44.0003 | 44.0187 | 44.4519 | 44.5885 | 44.6432 | 44.6796 | 44.6582 | **44.6796** | `v15` | `-0.0213` |
| `#16` | 35.6257 | 36.0713 | 36.1006 | 36.1107 | 36.1044 | 36.1275 | 36.1125 | 36.1206 | **36.1275** | `v14` | `+0.0081` |
| `#17` | 32.2260 | 33.0126 | 33.1028 | 33.4594 | 33.3511 | 33.4595 | 33.5223 | 33.5115 | **33.5223** | `v15` | `-0.0108` |
| `#18` | 29.2807 | 29.9388 | 29.9641 | 30.1414 | 30.1746 | 30.2170 | 30.1691 | 30.1507 | **30.2170** | `v14` | `-0.0184` |
| `#19` | 39.3644 | 40.1609 | 40.2665 | 40.3833 | 40.4548 | 40.4405 | 40.4402 | 40.4831 | **40.4831** | `v16_b` | `+0.0429` |
| `#20` | 29.2809 | 29.2809 | 29.2809 | 29.2809 | 29.2809 | 29.2809 | 29.2809 | 29.2809 | **29.2809** | `v4` | `+0.0000` |
| `#21` | 40.6445 | 41.0305 | 41.1274 | 41.1961 | 41.2246 | 41.2111 | 41.2066 | 41.2336 | **41.2336** | `v16_b` | `+0.0270` |
| `#22` | 29.1347 | 29.5644 | 29.7255 | 29.8587 | 29.8808 | 29.8669 | 29.8795 | 29.9113 | **29.9113** | `v16_b` | `+0.0318` |
| `#23` | 31.6809 | 35.6249 | 36.1213 | 36.4518 | 36.7017 | 36.5798 | 36.8611 | 36.8583 | **36.8611** | `v15` | `-0.0027` |
| `#24` | 47.4091 | 47.7368 | 47.7671 | 47.8097 | 47.8106 | 47.8133 | 47.8146 | 47.8133 | **47.8146** | `v15` | `-0.0012` |
| `#25` | 27.3371 | 27.7283 | 27.7872 | 27.8069 | 27.7915 | 27.8251 | 27.7807 | 27.8090 | **27.8251** | `v14` | `+0.0283` |

See [`VERSIONS_RESULTS.md`](VERSIONS_RESULTS.md) and [`PROGRESS.md`](PROGRESS.md) for complete ablation logs and disproven hypotheses (so cloud experiments do not repeat dead ends).
