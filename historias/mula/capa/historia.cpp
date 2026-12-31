// capa.jpg do short: um quadro so, na vertical. Render: motor_vertical.sh DEST; DEST/historia.sh final historias/mula/capa --limpo; o quadro fica em _obra/final/00
#include "historia.hpp"
#define historia historia_filme
#include "../historia.cpp"
#undef historia
Historia historia() {
  Historia h = historia_filme(); Clipe c = h.clipes[0]; c.nome = "00"; c.q0 = 0; c.q1 = 1; c.treme = {}; c.entra = {}; c.sai = {};
  c.cam = {{0, {.30, -1.55, 1.10}, {.12, .8, 2.42}, 1330}, {1, {.30, -1.55, 1.10}, {.12, .8, 2.42}, 1330}}; c.fo = {{0, 2.5}, {1, 2.5}};
  c.mundo = [](Mundo& m) { trilha(m, 8); m.luz({-1.1, -.9, 2.0}, 30, "#D0DCFF", .4); m.luz({1.2, 1.4, 3.0}, 90, "#FF9A50", .3); m.luz({-1.4, 3.5, 2.6}, 60, "#FF8A40", .3); };
  c.cena = [](Quadro& Q, int q) {
    static const Mula mu(V3(.80, 3.3, 0), MulaOp().frente(true).galope(fixo(1)).ritmo(15).U(.80));
    static const Ator v("voce", V3(-.20, .8, 0), {{-9, G().E(-.50, -.12).D(.50, -.12)}}, {{-9, Cara("medo").b("dentes").pu(.030)}}, -9, 60, gente(3).U(.80).pisca(false).pes("fixo").frente([](Canvas& c, const EmCena& e) { for (int k = 0; k < 2; k++) dedos(const_cast<Quadro&>(e.Q), c, k ? e.D : e.E, rumo2(V2{k ? .35 : -.35, -1}), 1.15, e.q); }));
    aura(Q, q, {.80, 3.4, 2.7}, 760, "#FF7A20", "", .6); pinta(Q, q, mu, v);
    Visto b = Q.proj(q, {-.20, .74, 1.62 * .80 / .66}); double D = b.f / b.z * .80; Q.estrela(b.p.x + .17 * D, b.p.y + .30 * D, .95 * D, "#FFFFFF", 1, 12);
    titulo(Q, q, -30, 90, "ELA TE", V2{540, 285}, 215, "#FFFFFF"); titulo(Q, q, -30, 90, "VIU!", V2{540, 505}, 300, "#FFD23E"); };
  h.clipes = {c}; h.emendas = {}; h.nq = 2; h.som = nullptr; return h; }
