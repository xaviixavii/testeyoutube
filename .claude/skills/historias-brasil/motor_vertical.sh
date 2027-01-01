#!/bin/sh
# motor_vertical.sh DESTINO : copia o motor rickclips-style-cpp (que fica intacto), em 1080 x 1920, com o cenario leve.
# Depois: CENARIO=.667 SALTA=1 DESTINO/historia.sh final PASTA, ou MOTOR=DESTINO PASTA/anel.sh final (cerca de 6 vezes mais rapido que o original; ver motor_rapido.py).
set -e
mkdir -p "${1:?diga a pasta de destino}"; D=$(cd "$1" && pwd); A=$(cd "$(dirname "$0")" && pwd); O=$(cd "$(dirname "$0")/../rickclips-style-cpp" && pwd); rm -rf "$D/cpp"; mkdir -p "$D"; cp -r "$O/cpp" "$O/fontes" "$O/tex" "$O/passa" "$O/historia.sh" "$D/"; cp "$O/../historias-brasil/biblioteca/leve.hpp" "$D/cpp/"; cd "$D/cpp"
python3 - <<'P'
def t(f, *pares):
    s = open(f, encoding="utf-8").read()
    for a, b in pares:
        assert s.count(a) == 1, (f, a, s.count(a)); s = s.replace(a, b)
    open(f, "w", encoding="utf-8").write(s)
t("leve.hpp", ("lround(1920 * e)), H = int(std::lround(1080 * e))", "lround(1080 * e)), H = int(std::lround(1920 * e))"), ("/ e - 960) / c.f, v = ((y + .5) / e - 540) / c.f", "/ e - 540) / c.f, v = ((y + .5) / e - 960) / c.f"))
t("compoe.hpp", ("#include \"foto.hpp\"", "#include \"foto.hpp\"\n#include \"leve.hpp\""), ("Placa L = fotografa(w, P, q, e, g)", "Placa L = leve::placa(w, P, q, e, g)"))
P
python3 "$A/motor_rapido.py" "$D"
echo "motor vertical em $D"
