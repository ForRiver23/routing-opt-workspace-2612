from collections import Counter
import os
import re
import sys

RESERVED = {
    # C++23 keywords
    "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor",
    "bool", "break", "case", "catch", "char", "char8_t", "char16_t", "char32_t",
    "class", "compl", "concept", "const", "consteval", "constexpr", "constinit",
    "const_cast", "continue", "co_await", "co_return", "co_yield", "decltype",
    "default", "delete", "do", "double", "dynamic_cast", "else", "enum",
    "explicit", "export", "extern", "false", "float", "for", "friend", "goto",
    "if", "inline", "int", "long", "mutable", "namespace", "new", "noexcept",
    "not", "not_eq", "nullptr", "operator", "or", "or_eq", "private",
    "protected", "public", "register", "reinterpret_cast", "requires", "return",
    "short", "signed", "sizeof", "static", "static_assert", "static_cast",
    "struct", "switch", "template", "this", "thread_local", "throw", "true",
    "try", "typedef", "typeid", "typename", "union", "unsigned", "using",
    "virtual", "void", "volatile", "wchar_t", "while", "xor", "xor_eq",
    # Fundamental types & entry point
    "int8_t", "int16_t", "int32_t", "int64_t", "uint8_t", "uint16_t",
    "uint32_t", "uint64_t", "size_t", "ptrdiff_t", "__int128", "__int128_t", "main",
    # Standard library & builtins used in solver.cpp
    "std", "chrono", "steady_clock", "time_point", "now", "duration", "count",
    "time_since_epoch",
    "memset", "memcpy", "fread", "stdin", "stdout", "stderr", "printf", "putchar",
    "fprintf", "fflush", "abort",
    "timespec", "clock_gettime", "CLOCK_PROCESS_CPUTIME_ID", "tv_sec", "tv_nsec",
    "min", "max", "swap", "sort", "partial_sort", "nth_element", "fill_n",
    "lower_bound", "upper_bound",
    "clamp", "abs", "log", "exp", "pow", "atan", "sqrt", "pair", "vector",
    "array", "numeric_limits", "push_back", "emplace_back", "clear", "size",
    "empty", "reserve", "resize", "begin", "end", "first", "second",
    "FAST_TARGET", "NOINL", "HOT_NOINL", "FT_", "L_", "M_", "G_", "D_", "c_", "a_", "n_", "h_", "o_",
    "w_", "t_", "f_", "q_", "r_", "l_", "e_", "x_",
    "__attribute__", "noinline", "optimize",
    "__builtin_popcountll", "__builtin_popcount", "__builtin_ctzll",
    "__builtin_ctz", "__builtin_clzll", "__builtin_clz",
}

WORD_MAP = {
    "int": "I",
    "double": "D",
    "for": "O",
    "return": "R",
    "false": "F",
    "const": "C",
    "bool": "B",
    "true": "T",
    "void": "V",
    "else": "E",
    "if": "Q",
    "int64_t": "Z",
    "int32_t": "i3",
    "int16_t": "i1",
    "uint64_t": "u6",
    "uint32_t": "u3",
    "uint8_t": "u1",
    "size_t": "uz",
    "constexpr": "X_",
    "inline": "I_",
    "static": "S_",
    "continue": "N_",
    "break": "K_",
    "while": "W_",
    "auto": "A_",
    "struct": "U_",
    "sizeof": "Q_",
    "push_back": "pb",
    "nth_element": "ne",
    "__builtin_ctzll": "Z_",
    "__builtin_ctz": "z_",
    "__builtin_popcountll": "P_",
    "__builtin_popcount": "p_",
    "memcpy": "m_",
    "memset": "s_",
    "vector": "v_",
    "min": "Y_",
    "max": "H_",
    "clamp": "c_",
    "abs": "a_",
    "NOINL": "n_",
    "HOT_NOINL": "h_",
    "nullptr": "o_",
    "swap": "w_",
    "sort": "t_",
    "fill_n": "f_",
    "partial_sort": "q_",
    "sqrt": "r_",
    "log": "l_",
    "exp": "e_",
    "pow": "x_",
}

PREAMBLE_LINES = [
    "#if defined(__GNUC__)&&!defined(__clang__)",
    "#define n_ __attribute__((noinline))",
    '#define h_ __attribute__((noinline,optimize("O3")))',
    "#else",
    "#define n_",
    "#define h_",
    "#endif",
    "#define O for",
    "#define R return",
    "#define F false",
    "#define C const",
    "#define B bool",
    "#define T true",
    "#define V void",
    "#define E else",
    "#define Q if",
    "#define X_ constexpr",
    "#define I_ inline",
    "#define S_ static",
    "#define N_ continue",
    "#define K_ break",
    "#define W_ while",
    "#define A_ auto",
    "#define U_ struct",
    "#define Q_ sizeof",
    "#define pb push_back",
    "#define ne nth_element",
    "#define Z_ __builtin_ctzll",
    "#define z_ __builtin_ctz",
    "#define P_ __builtin_popcountll",
    "#define p_ __builtin_popcount",
    "#define m_ memcpy",
    "#define s_ memset",
    "#define v_ vector",
    "#define Y_ min",
    "#define H_ max",
    "#define c_ clamp",
    "#define a_ abs",
    "#define o_ nullptr",
    "#define w_ swap",
    "#define t_ sort",
    "#define f_ fill_n",
    "#define q_ partial_sort",
    "#define r_ sqrt",
    "#define l_ log",
    "#define e_ exp",
    "#define x_ pow",
    "#define L_(i,n) for(I i=0;i<(n);++i)",
    "#define M_(i,a,b) for(I i=(a);i<=(b);++i)",
    "#define G_(i,a,b) for(I i=(a);i<(b);++i)",
    "#define D_(i,a,b) for(I i=(a);i>=(b);--i)",
    "namespace{using namespace std;using I=int;using D=double;using Z=int64_t;using i3=int32_t;using i1=int16_t;using u6=uint64_t;using u3=uint32_t;using u1=uint8_t;using uz=size_t;",
]

def strip_comments(src: str) -> str:
    out = []
    i, n = 0, len(src)
    in_str = False
    in_chr = False
    while i < n:
        c = src[i]
        if in_str:
            out.append(c)
            if c == "\\" and i + 1 < n:
                out.append(src[i + 1])
                i += 2
                continue
            if c == '"':
                in_str = False
            i += 1
        elif in_chr:
            out.append(c)
            if c == "\\" and i + 1 < n:
                out.append(src[i + 1])
                i += 2
                continue
            if c == "'":
                in_chr = False
            i += 1
        else:
            if c == '"':
                in_str = True
                out.append(c)
                i += 1
            elif c == "'":
                in_chr = True
                out.append(c)
                i += 1
            elif c == "/" and i + 1 < n and src[i + 1] == "/":
                while i < n and src[i] != "\n":
                    i += 1
            elif c == "/" and i + 1 < n and src[i + 1] == "*":
                i += 2
                while i + 1 < n and not (src[i] == "*" and src[i + 1] == "/"):
                    i += 1
                i += 2
            else:
                out.append(c)
                i += 1
    return "".join(out)

TOKEN_RE = re.compile(
    r'"(?:\\.|[^"\\])*"'
    r"|'(?:\\.|[^'\\])*'"
    r"|0[xX][0-9A-Fa-f]+[uUlL]*"
    r"|[0-9]+(?:\.[0-9]*)?(?:[eE][+-]?[0-9]+)?[uUlLfF]*"
    r"|\.[0-9]+(?:[eE][+-]?[0-9]+)?[fFlL]*"
    r"|[A-Za-z_][A-Za-z0-9_]*"
    r"|<<=|>>=|->|\.{3}|\+\+|--|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|\^=|<<|>>|::"
    r"|[^\s]"
)

def is_ident_char(ch: str) -> bool:
    return ch.isalnum() or ch == "_"

def need_space(cur_line: str, nxt_tok: str) -> bool:
    if not cur_line or not nxt_tok:
        return False
    a = cur_line[-1]
    b = nxt_tok[0]
    if is_ident_char(a) and is_ident_char(b):
        return True
    if a.isdigit() and is_ident_char(b):
        # Only need space if cur_line ends with a numeric literal, or identifier + identifier
        return True
    if a.isdigit() and b == ".":
        # Check if trailing token is a number rather than an identifier like `c2`
        k = len(cur_line) - 1
        while k >= 0 and (cur_line[k].isalnum() or cur_line[k] == "_"):
            k -= 1
        if k + 1 < len(cur_line) and cur_line[k + 1].isdigit():
            return True
    if a == ".":
        if b == ".":
            return True
        if is_ident_char(b) or b.isdigit():
            k = len(cur_line) - 2
            while k >= 0 and (cur_line[k].isalnum() or cur_line[k] == "_"):
                k -= 1
            if k + 1 < len(cur_line) - 1 and cur_line[k + 1].isdigit():
                return True
    pair = a + b
    if pair in ("++", "--", "->", "<<", ">>", "==", "!=", "<=", ">=", "&&", "||", "/*", "//", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "::"):
        return True
    if a in "+-" and b in "+-":
        return True
    if a == "<" and b == ":":
        return True
    return False

def compact(src: str, threshold: int) -> str:
    s = strip_comments(src)
    RESERVED = globals()["RESERVED"] | {"always_inline", "maybe_unused"} | set(re.findall(r"\bstd::([a-zA-Z_]\w*)", s)) | set(re.findall(r"\b__builtin_[A-Za-z_0-9]+", s))
    s = s.replace("#define FAST_TARGET\n", "")
    s = s.replace("#define NOINL __attribute__((noinline))\n", "")
    s = s.replace('#define HOT_NOINL __attribute__((noinline, optimize("O3")))\n', "")
    s = s.replace("#define NOINL\n", "")
    s = s.replace("#define HOT_NOINL\n", "")
    s = s.replace("#if defined(__GNUC__) && !defined(__clang__)\n#else\n#endif\n", "")
    s = re.sub(r"\bFAST_TARGET\b", "", s)
    s = re.sub(r"\bstd::", "", s)
    s = re.sub(r"\bstatic_cast<([A-Za-z_][A-Za-z0-9_]*)>\(", r"\1(", s)
    s = re.sub(r"\bstatic_cast<([A-Za-z0-9_: ]+)>\(", r"(\1)(", s)

    res_all = set(RESERVED) | set(WORD_MAP.values())
    raw_lines = s.splitlines()

    # Split raw_lines into blocks: block 0 = non-method/header/member lines; blocks 1..M = individual Solver methods
    line_blk = [0] * len(raw_lines)
    cur_blk = 0
    nxt_blk_id = 1
    brace_depth = 0
    method_end_depth = None
    method_name_tokens = set()
    pending_hdr_start = None
    pending_mname = None

    for idx, raw_ln in enumerate(raw_lines):
        st = raw_ln.strip()
        if not st or st.startswith("#"):
            continue
        toks = TOKEN_RE.findall(st)
        # Detect top-level single-line or multiline method inside struct (4-space indent, brace_depth == 2 inside namespace+struct)
        if cur_blk == 0 and brace_depth == 2:
            if (
                pending_hdr_start is None
                and raw_ln.startswith("    ")
                and not raw_ln.startswith("        ")
                and "(" in toks
                and "struct" not in toks
            ):
                p_idx = toks.index("(")
                mname = toks[p_idx - 1] if p_idx > 0 else None
                if toks[-1] == "{":
                    if mname:
                        method_name_tokens.add(mname)
                    cur_blk = nxt_blk_id
                    nxt_blk_id += 1
                    method_end_depth = brace_depth
                elif ";" not in toks and "{" not in toks:
                    pending_hdr_start = idx
                    pending_mname = mname
            elif pending_hdr_start is not None:
                if ";" in toks and ("{" not in toks or toks.index(";") < toks.index("{")):
                    pending_hdr_start = None
                    pending_mname = None
                elif toks[-1] == "{":
                    if pending_mname:
                        method_name_tokens.add(pending_mname)
                    cur_blk = nxt_blk_id
                    nxt_blk_id += 1
                    method_end_depth = brace_depth
                    for k_i in range(pending_hdr_start, idx):
                        line_blk[k_i] = cur_blk
                    pending_hdr_start = None
                    pending_mname = None
        line_blk[idx] = cur_blk
        for t in toks:
            if t == "{":
                brace_depth += 1
            elif t == "}":
                brace_depth -= 1
        if cur_blk != 0 and brace_depth == method_end_depth:
            cur_blk = 0
            method_end_depth = None

    freq = {}
    blk_sets = {}
    for idx, raw_ln in enumerate(raw_lines):
        st = raw_ln.strip()
        if not st or st.startswith("#"):
            continue
        b_id = line_blk[idx]
        for tok in TOKEN_RE.findall(st):
            if tok in WORD_MAP:
                continue
            if (tok[0].isalpha() or tok[0] == "_") and tok not in RESERVED:
                freq[tok] = freq.get(tok, 0) + 1
                blk_sets.setdefault(tok, set()).add(b_id)

    # Safe 1-char & 2-char identifiers (never starting with `_`, zero macro collision risk!)
    alpha = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
    alnum = alpha + "0123456789_"
    cands = [c for c in alpha if c not in res_all]
    for c1 in alpha:
        for c2 in alnum:
            nm = c1 + c2
            if nm not in res_all:
                cands.append(nm)
    for c1 in alpha:
        for c2 in alpha:
            for c3 in alnum:
                if len(cands) > len(freq) + 256:
                    break
                nm = c1 + c2 + c3
                if nm not in res_all:
                    cands.append(nm)

    global_idents = []
    local_by_blk = {}
    for ident, cnt in freq.items():
        bs = blk_sets[ident]
        if len(bs) == 1 and 0 not in bs and ident not in method_name_tokens:
            b_id = next(iter(bs))
            local_by_blk.setdefault(b_id, []).append((ident, cnt))
        else:
            global_idents.append((ident, cnt))

    # Rank strictly by frequency kv[1] (optimal rearrangement inequality for fixed target lengths!)
    global_ranked = sorted(global_idents, key=lambda kv: (-kv[1], kv[0]))
    local_ranked_by_blk = {
        b_id: sorted(items, key=lambda kv: (-kv[1], kv[0]))
        for b_id, items in local_by_blk.items()
    }

    one_char = [c for c in cands if len(c) == 1]
    two_plus = [c for c in cands if len(c) >= 2]

    # Choose optimal 1-char split between local_1 and global_1 to minimize total identifier bytes
    best_k1 = 12
    best_cost = 10**18
    for k1 in range(0, len(one_char) + 1):
        g1 = len(one_char) - k1
        cost = sum(cnt * (1 if i < g1 else 2) for i, (_, cnt) in enumerate(global_ranked))
        for items in local_ranked_by_blk.values():
            cost += sum(cnt * (1 if i < k1 else 2) for i, (_, cnt) in enumerate(items))
        if cost < best_cost:
            best_cost = cost
            best_k1 = k1

    local_1 = one_char[-best_k1:] if best_k1 > 0 else []
    global_1 = [c for c in one_char if c not in local_1]
    local_2 = two_plus[:140]
    global_2 = two_plus[140:]
    L_POOL = local_1 + local_2
    G_POOL = global_1 + global_2

    global_map = {ident: G_POOL[i] for i, (ident, _) in enumerate(global_ranked)}

    local_maps = {}
    for b_id, items_ranked in local_ranked_by_blk.items():
        lmap = {}
        for i, (ident, _) in enumerate(items_ranked):
            if i < len(L_POOL):
                lmap[ident] = L_POOL[i]
            else:
                lmap[ident] = G_POOL[len(global_ranked) + i]
        local_maps[b_id] = lmap

    def has_bad_op(ts):
        d = 0
        for x in ts:
            if x in ("(", "[", "{"):
                d += 1
            elif x in (")", "]", "}"):
                d -= 1
            elif d == 0 and x in (",", "&&", "||", "?", ":", "=", "+=", "-=", "|=", "&=", "^="):
                return True
        return False

    def compress_for_tokens(ts):
        res = []
        i = 0
        n = len(ts)
        while i < n:
            if (
                i + 8 < n
                and ts[i] == "O"
                and ts[i + 1] == "("
                and ts[i + 2] == "I"
                and (ts[i + 3][0].isalpha() or ts[i + 3][0] == "_")
                and ts[i + 4] == "="
            ):
                d = 1
                j = i + 2
                semis = []
                while j < n and d > 0:
                    if ts[j] == "(":
                        d += 1
                    elif ts[j] == ")":
                        d -= 1
                        if d == 0:
                            break
                    elif ts[j] == ";" and d == 1:
                        semis.append(j)
                    j += 1
                if d == 0 and j < n and len(semis) == 2:
                    s1, s2 = semis
                    var = ts[i + 3]
                    expr_a = ts[i + 5 : s1]
                    cond = ts[s1 + 1 : s2]
                    step = ts[s2 + 1 : j]
                    if (
                        expr_a
                        and step == ["++", var]
                        and len(cond) >= 3
                        and cond[0] == var
                        and cond[1] in ("<", "<=")
                    ):
                        op = cond[1]
                        expr_b = cond[2:]
                        if expr_b and not has_bad_op(expr_a) and not has_bad_op(expr_b):
                            if op == "<" and expr_a == ["0"]:
                                res.extend(["L_", "(", var, ","] + expr_b + [")"])
                                i = j + 1
                                continue
                            elif op == "<=":
                                res.extend(["M_", "(", var, ","] + expr_a + [","] + expr_b + [")"])
                                i = j + 1
                                continue
                            elif op == "<":
                                res.extend(["G_", "(", var, ","] + expr_a + [","] + expr_b + [")"])
                                i = j + 1
                                continue
                    if (
                        expr_a
                        and step == ["--", var]
                        and len(cond) >= 3
                        and cond[0] == var
                        and cond[1] == ">="
                    ):
                        expr_b = cond[2:]
                        if expr_b and not has_bad_op(expr_a) and not has_bad_op(expr_b):
                            res.extend(["D_", "(", var, ","] + expr_a + [","] + expr_b + [")"])
                            i = j + 1
                            continue
            res.append(ts[i])
            i += 1
        return res

    out_lines = []
    ns_toks = []
    post_toks = []
    in_ns = False
    after_ns = False

    def emit_toks(ts):
        nonlocal out_lines
        cur = ""
        p_depth = 0
        for tok in ts:
            if tok == "(":
                p_depth += 1
            elif tok == ")":
                p_depth = max(0, p_depth - 1)
            sep = " " if need_space(cur, tok) else ""
            cur += sep + tok
            if len(cur) > 8000 and p_depth == 0 and tok in (";", "{", "}"):
                out_lines.append(cur)
                cur = ""
        if cur:
            out_lines.append(cur)

    for idx, raw_ln in enumerate(raw_lines):
        st = raw_ln.strip()
        if not st:
            continue
        if st.startswith("#"):
            if in_ns and ns_toks:
                emit_toks(compress_for_tokens(ns_toks))
                ns_toks = []
            out_lines.append(st)
            continue
        if st == "namespace {":
            out_lines.extend(PREAMBLE_LINES)
            in_ns = True
            continue
        if st.startswith("int main("):
            if ns_toks:
                emit_toks(compress_for_tokens(ns_toks))
                ns_toks = []
            in_ns = False
            after_ns = True
        b_id = line_blk[idx]
        lmap = local_maps.get(b_id)
        for tok in TOKEN_RE.findall(st):
            if in_ns and tok in WORD_MAP:
                tok = WORD_MAP[tok]
            elif (tok[0].isalpha() or tok[0] == "_") and lmap and tok in lmap:
                tok = lmap[tok]
            elif (tok[0].isalpha() or tok[0] == "_") and tok in global_map:
                tok = global_map[tok]
            elif re.fullmatch(r"0\.000+[1-9][0-9]*", tok):
                tok = repr(float(tok)).replace("e-0", "e-")
            elif re.fullmatch(r"[0-9]+\.[0-9]+", tok):
                if tok.startswith("0."):
                    tok = tok[1:]
                t2 = tok.rstrip("0")
                tok = (tok[:1] + ".") if t2 == "." else (t2 if t2 != "" else "0.")
                if tok == "..":
                    tok = "0."
            if in_ns:
                ns_toks.append(tok)
            elif after_ns:
                post_toks.append(tok)
            else:
                out_lines.append(tok)
    if ns_toks:
        emit_toks(compress_for_tokens(ns_toks))
    if post_toks:
        emit_toks(post_toks)
    packed = "\n".join(out_lines) + "\n"

    # Recompute the residual savings until exhausted. Identifiers may not shadow library names.
    # Safe balanced token-phrase #define compression (forbids top-level commas so macro arg counts never shift!)
    def render_seq(seq):
        cur = ""
        for tok in seq:
            if need_space(cur, tok):
                cur += " "
            cur += tok
        return cur

    def is_safe_phrase(seq):
        if seq[0] == "(":
            return False
        d1 = d2 = d3 = 0
        for t in seq:
            if t[0] in ('"', "'") or t in ("#", "##", "\\"):
                return False
            if d1 == 0 and t == ",":
                return False
            if t == "(":
                d1 += 1
            elif t == ")":
                d1 -= 1
                if d1 < 0:
                    return False
            elif t == "[":
                d2 += 1
            elif t == "]":
                d2 -= 1

            elif t == "{":
                d3 += 1
            elif t == "}":
                d3 -= 1
                if d3 < 0:
                    return False
        return d1 == 0 and d3 == 0

    lines = packed.splitlines()
    ns_idx = next((i for i, l in enumerate(lines) if l.startswith("namespace{")), None)
    main_idx = next((i for i, l in enumerate(lines) if l.startswith("int main(")), None)
    if ns_idx is not None and main_idx is not None and len(packed) > threshold:
        ts = TOKEN_RE.findall("\n".join(lines[ns_idx + 1 : main_idx]))
        used = set(TOKEN_RE.findall(packed)) | res_all
        pool = [c1 + c2 for c1 in alpha for c2 in alnum if (c1 + c2) not in used]
        macros = []
        m_depth = {}
        # A body following a control header must not hide a statement
        # boundary. Track that property through every level of the grammar.
        ends_guard = {")","E","else","do"}
        contains_semi = {";"}
        hidden_semi = set()
        base_fixed = sum(len(x) + 2 for x in lines[:ns_idx]) + len(lines[ns_idx]) + sum(len(x) + 2 for x in lines[main_idx:])
        for _ in range(95):
            if not pool:
                break
            cur_est = base_fixed + sum(11 + len(v) for _, v in macros) + len(render_seq(ts))
            if cur_est <= threshold:
                break
            n_ts = len(ts)
            counts = Counter()
            guarded_count = Counter()
            for k in (2,3,4,5,6,7,8,9,10,11,12,14,16,19,23,29,35,46):
                last_p = {}
                for i_t in range(n_ts - k + 1):
                    ng = tuple(ts[i_t : i_t + k])
                    if i_t >= last_p.get(ng, -1):
                        counts[ng] += 1
                        if i_t and ts[i_t-1] in ends_guard:
                            guarded_count[ng]+=1
                        last_p[ng] = i_t + k
            scored = []
            for ng, cnt in counts.items():
                if cnt < 2 or not is_safe_phrase(ng):
                    continue
                if ng[-1] in hidden_semi or any(t in contains_semi for t in ng[:-1]):
                    cnt-=guarded_count.get(ng,0)
                    if cnt<2:continue
                dep = max((m_depth.get(t, 0) for t in ng), default=0)
                if dep >= 3:
                    continue
                s_ng = render_seq(ng)
                gain = cnt * (len(s_ng) - 2.65) - (13 + len(s_ng))
                if gain >= 3:
                    scored.append((gain, ng, s_ng, dep + 1))
            if not scored:
                break
            scored.sort(key=lambda x: -x[0])
            # Pick up to 12 high-gain phrases per round whose token sets don't overlap ambiguously
            picked = []
            busy_bigrams = set()
            for gain, ng, s_ng, ndep in scored:
                if not pool or len(picked) >= 12:
                    break
                bgs = {ng[i : i + 2] for i in range(len(ng) - 1)}
                if bgs & busy_bigrams:
                    continue
                busy_bigrams |= bgs
                mname = pool.pop(0)
                m_depth[mname] = ndep
                if ng[-1] in ends_guard:
                    ends_guard.add(mname)
                if any(t in contains_semi for t in ng):
                    contains_semi.add(mname)
                if ng[-1] in hidden_semi or any(t in contains_semi for t in ng[:-1]):
                    hidden_semi.add(mname)
                macros.append((mname, s_ng))
                picked.append((ng, mname))
            if not picked:
                break
            for ng, mname in picked:
                k = len(ng)
                n_ts = len(ts)
                new_ts = []
                i_t = 0
                while i_t < n_ts:
                    if (i_t + k <= n_ts and tuple(ts[i_t : i_t + k]) == ng
                            and not (mname in hidden_semi and i_t and ts[i_t-1] in ends_guard)):
                        new_ts.append(mname)
                        i_t += k
                    else:
                        new_ts.append(ts[i_t])
                        i_t += 1
                ts = new_ts
        out_lines = lines[:ns_idx] + [f"#define {m} {v}" for m, v in macros] + [lines[ns_idx]]
        emit_toks(ts)
        out_lines.extend(lines[main_idx:])
        packed = "\n".join(out_lines) + "\n"

    return packed

CONTROL=re.compile(r'^(?:Q|O|W_|L_|M_|G_|D_)\(')

def pack_cpp(src, threshold=0):
    body=compact(src,threshold)
    # Follow both the first and last tokens of *nested* object-like macros.
    # A hidden semicolon must also end a single-line conditional's body.
    first, last = {}, {}
    for line in body.splitlines():
        m = re.fullmatch(r"#define (\w+) (.+)", line)
        if m:
            toks = TOKEN_RE.findall(m[2])
            first[m[1]],last[m[1]]=toks[0],toks[-1]
    def follow(x,d):
        seen=set()
        while x in d and x not in seen:
            seen.add(x)
            x=d[x]
        return x
    header = {"if", "for", "while", "else", "L_", "M_", "G_", "D_"}
    lines=[]
    for line in body.splitlines():
        if line.startswith("#"):
            lines.append(line)
            continue
        start=depth=0
        guarded=False
        for token in TOKEN_RE.finditer(line):
            t=token.group()
            if not line[start:token.start()].strip():
                guarded=follow(t,first) in header
            depth+=(t=="(")-(t==")")
            end=follow(t,last)
            if depth==0 and (end in (";","{","}")) and (guarded or token.end()-start>480):
                lines.append(line[start:token.end()])
                start=token.end()
        if start<len(line):lines.append(line[start:])
    clean="\n".join(lines)+"\n"
    assert clean.replace("\n","")==body.replace("\n","")
    assert TOKEN_RE.findall(clean)==TOKEN_RE.findall(body)
    assert [s for s in lines if s.startswith("#")]==[s for s in body.splitlines() if s.startswith("#")]
    assert 'diagnostic' not in clean and 'misleading' not in clean and max(map(len,lines))<1024
    clean="\n".join(t.lstrip(" ") for t in lines)+"\n"
    assert TOKEN_RE.findall(clean)==TOKEN_RE.findall(body)
    return clean

if __name__=='__main__':
    from pathlib import Path
    base=Path(__file__).resolve().parent
    src=(base/'solver.cpp').read_text('ascii')
    out=pack_cpp(src).encode('ascii')
    if len(out)+out.count(b'\n')>=65535:raise ValueError("submission exceeds CRLF limit")
    target=base/'solver_submit.cpp'
    if target.exists():
        if out!=target.read_bytes():raise ValueError("frozen package mismatch")
        print("Reproduced",target)
    else:target.write_bytes(out)
    print("ASCII bytes",len(out),len(out)+out.count(b'\n'))
