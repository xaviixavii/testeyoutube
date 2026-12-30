// capa.png do video longo: um quadro so. Render: motor_horizontal.sh DEST; DEST/historia.sh final historias/corposeco-longo/capa --limpo
#include "historia.hpp"
#define historia historia_filme
#include "../historia.cpp"
#undef historia
Historia historia() {
  Historia h = historia_filme(); Clipe c = h.clipes[2]; c.nome = "00"; c.q0 = 0; c.q1 = 1; c.treme = {}; c.cam = {{0, {.35, -2.5, .85}, {.02, .55, 1.72}, 1180}, {1, {.30, -2.5, .85}, {.02, .55, 1.72}, 1180}}; c.fo = {{0, 3.0}, {1, 3.0}};
  c.mundo = [](Mundo& m) { cemiterio(m, NOITE, 30, .22, false); luzes_cem(m, NOITE); m.luz({.75, .3, .35}, 60, "#FF9A30", .2); m.luz({1.6, -1.8, 1.8}, 40, "#FFC890", .3); }; c.tons = tons(NOITE);
  c.cena = [](Quadro& Q, int q) {
    static const Ator s("seco", V3(.86, .62, .02), {{0, G().E(-.80, -.45).D(.80, -.55).fr(4)}}, {{0, "neutro"}}, 0, 60, seco(3, fixo(1), fixo(1), {-.5, 0}).U(.86).anda(false).pes("fixo")); static const Ator k("coveiro1", V3(-.95, .75, 0), {{0, G().E(-.72, -.45).D(.72, -.45).fr(-10).r(15)}}, {{0, "susto"}}, 0, 60, gente(5).U(.60).pisca(false));
    aura(Q, q, {.86, .85, 2.1}, 640, "#FF7A20", "", .55); pinta(Q, q, k, s); solo(Q, q, -6, 1.0, .8);
    titulo(Q, q, -30, 90, "ELE", V2{400, 150}, 190, "#FFFFFF"); titulo(Q, q, -30, 90, "VOLTOU!", V2{520, 335}, 205, "#FF4A3E"); };
  h.clipes = {c}; h.emendas = {}; h.nq = 2; h.som = nullptr; return h; }
