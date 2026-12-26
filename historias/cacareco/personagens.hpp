// personagens.hpp : quem aparece e o que faz, uma funcao por cena.
#pragma once
#include "rino.hpp"
#include "lugares.hpp"
inline const vector<string> POVO{"verm", "pal", "ruiva", "riso3", "roxa", "trab1", "velho2", "riso1", "moderna", "trab2", "op", "velho1"};
/// cedula de papel com o nome dela
inline void cedula(Canvas& c, double k = 1) { c.save(); c.scale(k); cheio(c, ret(-.36, -.24, .36, .24, .02), F("#FFFDF2"), .03); letra(c, "CACARECO", 0, .02, .13, "#2E6A3A", .62, .0, "#FFFDF2"); c.drawPath(cur({{-.10, .13}, {-.03, .19}, {.11, .07}}), S(.034, "#E8322E")); c.restore(); }
inline void papel(Quadro& Q, double q, V3 P, double U, double ang, double vira = 1) { Mat m(Q, q, P, U); if (m.ok) sprite(Q, m, [&](Canvas& c) { c.rotate(ang); c.scale(1, vira); cedula(c); }, {-.55, .55, -.55, .55}, Sp().sombra(0)); }
/// placa na mao direita
inline NaMao placa(const string& t, const string& cor) { return [=](Canvas& c, const EmCena& e) { c.save(); c.translate(e.D.x, e.D.y); c.rotate(5 * std::sin(e.q * .25 + e.D.x * 5)); c.drawLine(0, .15, 0, -.75, S(.11)); c.drawLine(0, .15, 0, -.75, S(.065, "#D89048")); cheio(c, ret(-.62, -1.25, .62, -.62, .04), F(cor), .045); letra(c, t, 0, -.86, .24, "#FFFFFF", 1.08, .10); cheio(c, el(0, 0, .078, .078), F("#FFFFFF"), .026); c.restore(); }; }
// ------------------------------------------------------------------ A: a candidata
inline void cena_A(Quadro& Q, int q) {
  static const Rino r(V3(.25, .6, PALCO), RinoOp().U(.80).pulos({55, 76}).olhos({{0, "anel"}, {56, "feliz"}, {80, "anel"}}).masca({64}));
  static const auto T = turma(*Q.P, POVO, {{-2.5, -2.1, 0}, {2.35, -2.0, 0}, {3.1, -.9, 0}, {-3.2, -.9, 0}, {-3.3, .5, 0}, {3.3, .5, 0}, {-3.1, 3.0, 0}, {-1.9, 3.5, 0}, {-.7, 3.2, 0}, {.7, 3.6, 0}, {1.9, 3.1, 0}, {3.1, 3.4, 0}, {-4.2, 1.8, 0}, {4.3, 2.0, 0}}, 0, 92, {{0, {"uau", "feliz", "sorri"}}, {58, {"feliz", "grita"}}}, Tu().sem(4).U(.56).centro(Par(0, .6)).alvo(V3(.4, .6, 1.7)).apaga(.15).perto(1.7).festa(50, 90));
  pinta(Q, q, T, r); confete(Q, q, 56, V3(.2, .3, 2.6), 60, {3, 2}, 2.2, 3); titulo(Q, q, 8, 50, "100 MIL!", V2{540, 290}, 190);
}
// ------------------------------------------------------------------ B: 1959, a promessa que cansa
inline void cena_B(Quadro& Q, int q) {
  static const Ator p("magn", V3(0, .9, .5), {{74, G().E(-.6, .2).D(.62, -.5)}, {120, G().E(-.72, -.45).D(.5, .3).inc(-4)}, {150, G().E(-.45, .4).D(.78, -.55).inc(4)}, {182, G().E(-.75, -.5).D(.75, -.5).cab(-5)}, {210, G().E(-.35, .2).D(.66, -.7).cab(5)}, {236, G().E(-.7, -.3).D(.7, -.3)}}, {{74, "grita"}, {150, "esperto"}, {178, "grita"}, {226, "orgulho"}}, 74, 260, Op().U(.62).sem(2).chao(.5));
  static const Ator a("trab1", V3(-1.25, -.2, 0), {{74, G().r(18)}, {182, G().E(-.3, .5).D(.2, -.12).cab(12).r(10)}, {206, G().inc(6).ag(.18)}, {236, G().cab(-4).ag(.1)}}, {{74, "neutro"}, {182, "cansado"}, {228, "bravo"}}, 74, 260, Op().U(.60).sem(5).olhar({{74, V3(0, .9, 2.2)}, {196, nullptr}}));
  static const Ator b("ruiva", V3(1.35, .0, 0), {{74, G().r(-16)}, {190, G().E(-.42, .3).D(.42, .3).cab(-10)}, {212, G().inc(-5).ag(.15)}, {240, G().cab(6)}}, {{74, "calmo"}, {186, "duvida"}, {206, "cansado"}, {232, "triste"}}, 74, 260, Op().U(.60).sem(7).olhar({{74, V3(0, .9, 2.2)}, {204, nullptr}}));
  static const auto T = turma(*Q.P, POVO, {{-2.5, .8, 0}, {2.7, 1.0, 0}, {-3.5, 1.6, 0}, {3.7, 1.9, 0}, {-2.6, 3.2, 0}, {2.7, 3.4, 0}, {-4.6, 3.6, 0}, {4.6, 4.2, 0}}, 74, 260, {{74, {"neutro", "calmo"}}, {190, {"cansado", "duvida", "bravo"}}}, Tu().sem(8).centro(Par(0, .9)).alvo(V3(0, .9, 2)).apaga(.3));
  pinta(Q, q, T, p, a, b); titulo(Q, q, 106, 172, "1959", V2{540, 420}, 240); if (q >= 178) titulo(Q, q, 182, 226, "BLÁ BLÁ", V3(.55, .8, 3.95), 120, "#FFFFFF"); titulo(Q, q, 226, 250, "BLÁ!", V3(-.3, .8, 3.95), 135, "#FFFFFF");
}
// ------------------------------------------------------------------ C: o jornalista e a estrela do zoologico
inline void bloco(Canvas& c, const EmCena& e) { V2 a = e.E; cheio(c, ret(a.x - .20, a.y - .28, a.x + .18, a.y + .18, .02), F("#FFFDF2"), .034); for (int i = 0; i < 4; i++) c.drawLine(a.x - .13, a.y - .18 + i * .08, a.x + .11, a.y - .18 + i * .08, S(.016, "#5A6A9A")); cheio(c, el(a.x, a.y + .10, .078, .078), F("#FFFFFF"), .026); }
inline void cena_C(Quadro& Q, int q) {
  static const Ator j("jorn", V3(-1.25, .35, 0), {{242, G().E(-.24, .22).D(.12, .20).r(8)}, {262, G().D(.16, .08)}, {270, G().D(.10, .22)}, {284, G().D(.42, -.95).cab(-5).pula(.12).ramp(4)}, {290, G().pula(0).ag(.1)}, {304, G().D(.90, -.12).r(34).ag(0)}, {405, G().D(.42, .9).r(4).cab(5)}, {424, G().E(-.42, .7).ag(.08)}}, {{242, "foco"}, {282, "uau"}, {298, "esperto"}, {333, "orgulho"}, {408, "neutro"}, {426, "confuso"}}, 242, 443, Op().U(.62).sem(3).frente(bloco).olhar({{242, nullptr}, {300, V3(1.5, 2.8, 1.4)}, {406, nullptr}}));
  static const Rino r({{242, {4.6, 3.1, 0}}, {292, {4.6, 3.1, 0}}, {336, {1.1, 2.9, 0}}, {443, {1.1, 2.9, 0}}}, RinoOp().U(.74).dir(-1).pulos({338, 384}).olhos({{242, "anel"}, {338, "feliz"}, {362, "anel"}, {412, "meio"}}).masca({350, 368}).flores(true));
  auto rir = [](int q0, int s) { Gestos g; g[242] = G().r(s * 24); for (int i = 0; i < 6; i++) g[q0 + i * 7] = G().E(-.40, .15).D(.40, .15).ag(i % 2 ? .16 : .02).inc(i % 2 ? 5 : -5).ramp(4); return g; };
  if (q >= 392) { static const Ator x("riso2", {{388, {-4.4, -.3, 0}}, {410, {.05, -.05, 0}}}, rir(408, 1), {{388, "feliz"}}, 388, 443, Op().U(.60).sem(6)), y("riso3", {{388, {5.4, -.1, 0}}, {412, {1.55, .15, 0}}}, rir(410, -1), {{388, "feliz"}}, 388, 443, Op().U(.60).sem(9)); pinta(Q, q, j, r, x, y); }
  else pinta(Q, q, j, r);
  if (q >= 284 && q < 306) { V2 p = Q.proj(q, {-1.7, .35, 2.5}).p; Q.brilho(p.x, p.y, 120, "#FFE27A"); } exclama(Q, q, {-1.7, .35, 2.35}, 284, "!", "#FFD23E", 1.2, 24); titulo(Q, q, 336, 384, "CACARECO", V2{540, 410}, 165); titulo(Q, q, 414, 442, "HA HA HA!", V2{540, 420}, 150, "#FFFFFF");
}
// ------------------------------------------------------------------ D: a urna enche
inline void cena_D(Quadro& Q, int q) {
  auto eleitor = [](const char* n, double lado, double y, int q0, int sem) { return Ator(n, V3(lado, y, 0), {{425, G().r(-lado * 26).D(.42, .8).E(-.42, .8)}, {q0, G().D(.55, -.45).E(-.5, .3).ramp(5)}, {q0 + 12, G().D(.52, .05)}, {q0 + 26, G().D(.62, -.6).E(-.62, -.6)}, {535, G().E(-.74, -.62).D(.74, -.62).pula(.12)}, {541, G().pula(0)}, {579, G().pula(.2).ramp(4)}, {586, G().pula(0)}}, {{425, "foco"}, {q0, "esperto"}, {q0 + 20, "feliz"}, {545, "uau"}, {579, "grita"}}, 425, 605, Op().U(.60).sem(sem).olhar({{425, V3(0, .75, 1.6)}, {548, V3(0, .8, 3.2)}})); };
  static const Ator a = eleitor("trab1", -1.45, .75, 452, 2), b = eleitor("ruiva", 1.45, .80, 460, 4), d = eleitor("riso3", -2.35, 1.6, 468, 6), e = eleitor("moderna", 2.35, 1.7, 474, 8), f = eleitor("verm", -.65, 2.1, 480, 10), g = eleitor("trab2", .70, 2.15, 486, 12);
  // monte que cresce em volta da urna
  pinta(Q, q, d, e, f, g, a, b); Dado r(21);
  for (int i = 0; i < 70; i++) { double q0 = 494 + i * 1.15 + r.entre(-2, 2), x = r.entre(-.62, .62), y = r.entre(.15, .60), an = r.entre(-40, 40), z = r.entre(.0, .70) * (1 - std::fabs(x) * .7), t = q - q0; if (t < 0) continue; double h = max(0., 2.6 - .5 * .024 * t * t * 1.0 - .03 * t); V3 P(x + .12 * std::sin(t * .3 + i) * min(1., h), y, .86 + z + h); if (h <= 0) P.z = .86 + z; papel(Q, q, P, .52, an + h * 60, h > 0 ? .55 + .45 * std::cos(t * .5 + i) : .8); }
  for (int i = 0; i < 6; i++) { double t = q - (452 + i * 8); if (t < 0 || t > 14) continue; double u = t / 14, s = i % 2 ? 1 : -1; papel(Q, q, V3(s * 1.05 * (1 - u), .62, 1.55 + .55 * 4 * u * (1 - u) + .06 * (1 - u)), .50, s * 40 * (1 - u)); }
  if (q >= 493 && q < 605) { int n = int(100000 * limita((q - 493) / 82., 0., 1.)); n = n / 100 * 100; string s = n >= 1000 ? fmt("%d.%03d", n / 1000, n % 1000) : fmt("%d", n); if (q < 577) titulo(Q, q, 480, 583, s, V2{540, 400}, 190, "#FFFFFF"); else titulo(Q, q, 577, 604, "100 MIL!", V2{540, 400}, 215); }
  confete(Q, q, 579, V3(0, .6, 2.4), 60, {3, 2}, 2.0, 5);
}
// ------------------------------------------------------------------ E: anulou tudo
inline void carimbo(Canvas& c, const EmCena& e) { V2 a = (e.D); cheio(c, ret(a.x - .22, a.y + .14, a.x + .22, a.y + .30, .03), F("#B0302E"), .036); cheio(c, ret(a.x - .07, a.y - .10, a.x + .07, a.y + .16, .03), F("#D89048"), .034); cheio(c, el(a.x, a.y, .085, .085), F("#FFFFFF"), .026); }
inline void cena_E(Quadro& Q, int q) {
  static const Ator j("juiz", V3(0, 1.15, 0), {{587, G().E(-.5, .35).D(.45, .3)}, {604, G().D(.36, -.95).inc(-5).ramp(7)}, {618, G().D(.30, .52).inc(4).ag(.16).ramp(3)}, {632, G().D(.44, .25).inc(0).ag(.02)}, {640, G().E(-.55, .2).cab(-5)}}, {{587, "bravo"}, {606, "furia"}, {618, "grita"}, {634, "orgulho"}}, 587, 656, Op().U(.64).sem(3).frente(carimbo));
  pinta(Q, q, j); for (int i = 0; i < 5; i++) papel(Q, q, V3(.0 + i * .13 - .1, .30, .90 + i * .035), .50, -14 + i * 9, .75); poeira(Q, q, V3(.25, .1, .95), .7, 621, 7, Po().cor({"#B8A890", "#E0D4C0", "#FFF6E4"}));
  if (q >= 620) { double k = salta(q - 620, .8, .35, .6); Q.pinta([&](Canvas& c) { c.translate(540, 520); c.rotate(-12); c.scale(k); cheio(c, ret(-400, -130, 400, 110, 24), F("#FFF4E4", .94), 26, "#D0282C"); letra(c, "ANULADO", 0, -10, 175, "#D0282C", 720, .03, "#FFF4E4"); }); }
}
// ------------------------------------------------------------------ F: o recado ficou
inline void cena_F(Quadro& Q, int q) {
  static const Rino r(V3(.25, .6, PALCO), RinoOp().U(.84).pulos({676, 716, 782, 806}).olhos({{638, "anel"}, {676, "feliz"}, {702, "anel"}, {780, "feliz"}}).masca({690, 790}).flores(true));
  auto fa = [](const char* n, V3 p, int s, const char* t, const char* cor) { return Ator(n, p, {{638, G().D(.60, -.55).r(p.x > 0 ? -20 : 20)}, {690 + s * 2, G().D(.62, -.75).pula(.10)}, {697 + s * 2, G().pula(0)}, {778 + s, G().E(-.7, -.6).pula(.18).ramp(4)}, {786 + s, G().pula(0)}}, {{638, "sorri"}, {700, "orgulho"}, {776, "feliz"}}, 638, 832, Op().U(.58).sem(s).frente(placa(t, cor))); };
  static const Ator a = fa("trab1", {-1.6, -1.95, 0}, 3, "PROTESTO", "#E8322E"), b = fa("ruiva", {3.05, -.2, 0}, 6, "BASTA!", "#2E5AA6"), j = fa("jorn", {-3.05, -.9, 0}, 9, "1959", "#2E8A4E");
  static const auto T = turma(*Q.P, POVO, {{-3.4, .6, 0}, {3.4, .7, 0}, {-3.0, -2.6, 0}, {-3.1, 3.0, 0}, {-1.9, 3.5, 0}, {-.7, 3.2, 0}, {.7, 3.6, 0}, {1.9, 3.1, 0}, {3.1, 3.4, 0}, {-4.2, 1.8, 0}, {4.3, 2.0, 0}}, 638, 832, {{638, {"sorri", "feliz"}}, {776, {"feliz", "grita"}}}, Tu().sem(11).U(.56).centro(Par(0, .6)).alvo(V3(.4, .6, 1.7)).apaga(.15).perto(1.9).festa(772, 832));
  pinta(Q, q, T, r, j, a, b); confete(Q, q, 781, V3(.2, .3, 2.8), 90, {4, 2}, 2.6, 8); titulo(Q, q, 771, 833, "VOTO", V2{540, 330}, 150, "#FFFFFF"); titulo(Q, q, 780, 833, "CACARECO", V2{540, 500}, 180);
}
