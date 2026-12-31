#!/usr/bin/env python3
"""tempos.hpp a partir de roteiro.tsv e, se existir, som/palavras.json ([[inicio, fim, palavra], ...] por fala). Sem voz: tempos estimados, para provar as cenas."""
import json, os
D = os.path.dirname(os.path.abspath(__file__)); L = [l for l in open(D + "/roteiro.tsv", encoding="utf-8").read().splitlines() if l.strip()]; f = D + "/som/palavras.json"
if os.path.exists(f): P = json.load(open(f))
else:
    P, t = [], .15
    for l in L:
        W = []
        for w in l.split(): d = .10 + .055 * len(w); W.append([t, t + d, w]); t += d
        P.append(W); t += .35
assert len(P) == len(L) and all(len(a) == len(b.split()) for a, b in zip(P, L))
q = lambda s: int(round(s * 30)); J = D + "/som/anel.json"; nq = int(json.load(open(J))["nq"]) if os.path.exists(J) else q(P[-1][-1][1]) + 6
o = "// tempos.hpp : gerado por gera_tempos.py. I(n) = quadro em que comeca a fala n; w(n, i) = quadro da palavra i da fala n; f(n) = fim da fala n.\n// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (LO) e esses quadros sao o fim do filme (cena P).\n#pragma once\n#include <vector>\n"
o += "inline const std::vector<std::vector<int>> PALAVRAS{%s};\ninline const std::vector<int> FIM{%s};\n" % (",\n".join("{" + ",".join(str(q(w[0])) for w in p) + "}" for p in P), ",".join(str(q(p[-1][1])) for p in P))
tp = q(P[-1][0][0]) - 3
o += "inline int I(int n) { return PALAVRAS[size_t(n)][0]; }\ninline int w(int n, int i) { return PALAVRAS[size_t(n)][size_t(i)]; }\ninline int f(int n) { return FIM[size_t(n)]; }\nconst int T_P = %d, NQ = %d;\nconst int LO = T_P - 9 - NQ;\n" % (tp, nq)
open(D + "/tempos.hpp", "w").write(o); print("NQ", nq, "= %.1f s" % (nq / 30), "| voz" if os.path.exists(f) else "| estimado")
