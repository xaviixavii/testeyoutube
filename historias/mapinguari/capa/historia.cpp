// capa.jpg do short: um quadro so, na vertical. Render: motor_vertical.sh DEST; DEST/historia.sh final historias/mapinguari/capa --limpo; o quadro fica em _obra/final/00
#include "historia.hpp"
#define historia historia_filme
#include "../historia.cpp"
#undef historia
Historia historia() {
  Historia h = historia_filme(); Clipe c = h.clipes[0]; c.nome = "00"; c.q0 = 0; c.q1 = 1; c.treme = {}; c.entra = {}; c.sai = {};
  c.cam = {{0, {.10, -2.0, 1.75}, {.05, 1.6, 2.25}, 1180}, {1, {.10, -2.0, 1.75}, {.05, 1.6, 2.25}, 1180}}; c.fo = {{0, 2.65}, {1, 2.65}};
  c.mundo = [](Mundo& m) { selva(m, NOITE, 14); m.luz({-1.6, -1.2, 2.6}, 52, "#D0DCFF", .4, true); m.luz({1.6, -.6, 1.4}, 30, "#FFC890", .4); m.luz({1.5, 3.2, 4.4}, 90, "#58E0B0", .5); m.luz({-1.8, 3.4, 4.0}, 80, "#70C8F0", .4); };
  c.cena = [](Quadro& Q, int q) {
    static const Mapi mu(V3(.10, 1.9, 0), BichoOp().boca(fixo(1.1)).sobe(fixo(.12)).abre(fixo(.0)).mx(fixo(-.5)).my(fixo(1))); static const Ator v("voce", V3(-.02, .35, 0), {{-9, G().E(-.68, -.42).D(.68, -.42)}}, {{-9, Cara("susto").g(0, 0)}}, -9, 60, gente(3).U(.56).pisca(false).pes("fixo"));
    aura(Q, q, {.10, 2.2, 2.6}, 820, "#48E0A8", "", .5); pinta(Q, q, mu, v);
    titulo(Q, q, -30, 90, "ELE TE", V2{540, 175}, 165, "#FFFFFF"); titulo(Q, q, -30, 90, "OUVIU!", V2{540, 375}, 235, "#FFD23E"); };
  h.clipes = {c}; h.emendas = {}; h.nq = 2; h.som = nullptr; return h; }
