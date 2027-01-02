// capa.png do video longo: um quadro so. Render: motor_horizontal.sh DEST; DEST/historia.sh final historias/mula-longo/capa --limpo; depois apagar capa/capa.mp4
#include "historia.hpp"
#define historia historia_filme
#include "../historia.cpp"
#undef historia
Historia historia() {
  Historia h = historia_filme(); Clipe c = h.clipes[2]; c.nome = "00"; c.q0 = 0; c.q1 = 1; c.treme = {}; c.entra = {}; c.sai = {}; c.cam = {{0, {.55, -2.15, 1.55}, {.72, 1.1, 2.14}, 1030}, {1, {.55, -2.15, 1.55}, {.72, 1.1, 2.14}, 1030}}; c.fo = {{0, 3.3}, {1, 3.3}}; c.tons = tons(NOITE);
  c.mundo = [](Mundo& m) { encruzilhada(m, NOITE, 6); m.luz({.2, .3, 3.0}, 110, "#FF9A50", .3); m.luz({2.4, -1.2, 2.4}, 50, "#FFC890", .3); m.luz({-1.6, -1.4, 2.0}, 24, "#C8D4FF", .4); };
  c.cena = [](Quadro& Q, int q) {
    static const Mula mu(V3(-.98, 1.35, 0), MulaOp().raspa(fixo(.5)).fogo(fixo(1.3)).U(.76)); static auto co = [](double, int k) { return V3(1.32 + .22 * k, .95, 1.50 - .10 * k); };
    static const Ator v("voce", V3(1.86, 1.05, 0), {{-9, G().E(-.60, -.10).D(-.30, .02).wE(1).wD(1).inc(14)}}, {{-9, "grita"}}, -9, 60, gente(3).U(.78).pisca(false).liE([](double x) { return co(x, 0); }).liD([](double x) { return co(x, 1); }));
    aura(Q, q, {.2, 1.3, 2.7}, 620, "#FF7A20", "", .55); mu.desenha(Q, q); redea(Q, Q.proj(q, mu.boca(q) + V3(.25, 0, .25)).p, Q.proj(q, co(q, 0)).p, Q.proj(q, co(q, 1)).p); v.desenha(Q, q); V2 p = Q.proj(q, co(q, 0)).p; Q.brilho(p.x, p.y, 240, "#FF7A2A", .8); brasas(Q, q + 40, 26, 9);
    titulo(Q, q, -30, 90, "NÃO", V2{1500, 145}, 180, "#FFFFFF"); titulo(Q, q, -30, 90, "SOLTA!", V2{1500, 320}, 188, "#FF4A3E"); };
  h.clipes = {c}; h.emendas = {}; h.nq = 2; h.som = nullptr; return h; }
