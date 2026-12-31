#!/bin/sh
# motor_horizontal.sh DESTINO : copia o motor rickclips-style-cpp (que fica intacto) e troca a tela de 1080 x 1920 para 1920 x 1080.
# Depois: DESTINO/historia.sh prova|medir|som|rascunho|final PASTA. CENARIO=.667 SALTA=1 no final corta o tempo a menos de metade (ver biblioteca/leve.hpp).
set -e
D=${1:?diga a pasta de destino}; O=$(cd "$(dirname "$0")/../rickclips-style-cpp" && pwd); rm -rf "$D/cpp"; mkdir -p "$D"; cp -r "$O/cpp" "$O/fontes" "$O/tex" "$O/passa" "$O/historia.sh" "$D/"; cp "$O/../historias-brasil/biblioteca/leve.hpp" "$D/cpp/"; cd "$D/cpp"
python3 - <<'P'
import re
def t(f, *pares):
    s = open(f, encoding="utf-8").read()
    for a, b, n in pares:
        assert s.count(a) == n, (f, a, s.count(a)); s = s.replace(a, b)
    open(f, "w", encoding="utf-8").write(s)
t("camera.hpp", ("/ k + 540, c.f * y / k + 960", "/ k + 960, c.f * y / k + 540", 1))
t("foto.hpp", ("lround(1080 * esc)), H = int(std::lround(1920 * esc))", "lround(1920 * esc)), H = int(std::lround(1080 * esc))", 1), ("/ esc - 540) / c.f, v = ((y + tiro[s].y) / esc - 960) / c.f", "/ esc - 960) / c.f, v = ((y + tiro[s].y) / esc - 540) / c.f", 1), ("(x / esc - 540) / c0.f * z, (y / esc - 960) / c0.f * z", "(x / esc - 960) / c0.f * z, (y / esc - 540) / c0.f * z", 1))
t("efeitos.hpp", ("e = W / 1080.", "e = W / 1920.", 1), ("return m < 540 && x > -m && x < 1080 + m ? limita(x, m, 1080 - m) : x", "return m < 960 && x > -m && x < 1920 + m ? limita(x, m, 1920 - m) : x", 1), ("900 * k), X", "900 * k), X", 0), ("txt, t * k, 900 * k)", "txt, t * k, 1600 * k)", 1), ("letra(c, txt, 0, 0, t, cor, 900)", "letra(c, txt, 0, 0, t, cor, 1600)", 1))
t("compoe.hpp", ("#include \"foto.hpp\"", "#include \"foto.hpp\"\n#include \"leve.hpp\"", 1), ("Placa L = fotografa(w, P, q, e, g)", "Placa L = leve::placa(w, P, q, e, g)", 1))
t("compoe.hpp", ("(float(x / e) - 540) / 760, Y = (float(y / e) - 960) / 1250", "(float(x / e) - 960) / 1300, Y = (float(y / e) - 540) / 740", 1), ("lround(1080 * e_))), H(int(std::lround(1920 * e_)))", "lround(1920 * e_))), H(int(std::lround(1080 * e_)))", 1), ("(h_ ? -118. : 208.)", "(h_ ? -210. : 117.)", 1))
# filme comprido: larga os objetos de transicao ja usados, senao a montagem passa dos 10 GB
t("compoe.hpp", ("std::lock_guard<std::mutex> g(mx); return obj[ch] = r;", "std::lock_guard<std::mutex> g(mx); if (obj.size() > 40) obj.clear(); return obj[ch] = r;", 1))
t("ator.hpp", ("((x / e - 540) / C.f) + C.R.b.z * ((y / e - 960) / C.f)", "((x / e - 960) / C.f) + C.R.b.z * ((y / e - 540) / C.f)", 1), ("std::fabs(v.p.x - 540) < meio", "std::fabs(v.p.x - 960) < meio", 1), ("v.p.y < 2300", "v.p.y < 1500", 1))
t("legenda.hpp", ("TAM = 77, CONDENSA = .92, BASE = 1376", "TAM = 62, CONDENSA = .94, BASE = 1000", 1), ("min(1., 1000 /", "min(1., 1700 /", 1), ("540 * e", "960 * e", 2))
t("som.hpp", ("V2{x + 540., y + 960.}", "V2{x + 960., y + 540.}", 1))
t("historia.hpp", ("Canvas cv(360 * n, 640 * m)", "Canvas cv(640 * n, 360 * m)", 1), ("redimensiona(a, 360, 640); int x0 = int(i % n) * 360, y0 = int(i / n) * 640; for (int y = 0; y < 640; y++) for (int x = 0; x < 360; x++)", "redimensiona(a, 640, 360); int x0 = int(i % n) * 640, y0 = int(i / n) * 360; for (int y = 0; y < 360; y++) for (int x = 0; x < 640; x++)", 1), ("int n = min(6,", "int n = min(3,", 1), ('filme(h, p, 1, p.raios', 'filme(h, p, getenv("ESCALA") ? atof(getenv("ESCALA")) : 1, p.raios', 1), ("for (double x : {-300., 0., 300.}) for (double y : {-500., 0., 500.})", "for (double x : {-500., 0., 500.}) for (double y : {-300., 0., 300.})", 1))
P
sed -i 's/1080 x 1920/1920 x 1080/' historia.hpp; echo "motor horizontal em $D"
