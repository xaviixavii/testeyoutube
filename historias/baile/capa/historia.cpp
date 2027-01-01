// capa.jpg do short: um quadro so, na vertical. Render: motor_vertical.sh DEST; DEST/historia.sh final historias/baile/capa --limpo; o quadro fica em _obra/final/00
#include "historia.hpp"
#define historia historia_filme
#include "../historia.cpp"
#undef historia
Historia historia() {
  Historia h = historia_filme(); Clipe c = h.clipes[0]; c.nome = "00"; c.q0 = 0; c.q1 = 1; c.treme = {}; c.entra = {}; c.sai = {};
  c.cam = {{0, {.05, -.62, 1.40}, {.04, 1.6, 1.42}, 1400}, {1, {.05, -.62, 1.40}, {.04, 1.6, 1.42}, 1400}}; c.fo = {{0, 2.25}, {1, 2.25}};
  c.mundo = [](Mundo& m) { salao(m, false, fixo(60)); m.luz({-1.3, -.6, 2.4}, 34, "#FFE8D8", .4, true); m.luz({1.6, 2.6, 2.4}, 50, "#6AB8FF", .4); m.luz({-1.6, 3.0, 2.2}, 40, "#C070FF", .4); };
  c.cena = [](Quadro& Q, int q) {
    static const Roda r{.P = {{-1.05, 3.1, 0}, {1.10, 3.2, 0}, {-.1, 4.8, 0}, {-2.2, 5.0, 0}, {2.2, 5.1, 0}}, .boca = fixo(.9), .encara = fixo(1), .somb = fixo(.12), .sem = 3, .anda = 0}; valsa(Q, q, r);
    static const Dama d(V3(.0, 1.6, 0), DamaOp().est(fixo(1)).mao({.40, -1.02}).esc(2.3).morto(fixo(.95)).olho(fixo(1)).boca(fixo(.75)).incl(fixo(-7))); d.desenha(Q, q);
    titulo(Q, q, -30, 90, "SÓ FALTA", V2{540, 175}, 150, "#FFFFFF"); titulo(Q, q, -30, 90, "VOCÊ!", V2{540, 375}, 255, "#FFD23E"); };
  h.clipes = {c}; h.emendas = {}; h.nq = 2; h.som = nullptr; return h; }
