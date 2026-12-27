// personagens.hpp : os dois tecnicos, as mascaras e quem viu alguma coisa, uma funcao por cena.
#pragma once
#include "lugares.hpp"
/// terno por baixo da capa de chuva aberta
inline Roupa capa(Tecido cor = {"#F2E2AC", "#D8C07C", "#B89C5C", "#7C6636"}, Tecido dentro = {"#7A86A8", "#56628A", "#424C70", "#2A3250"}) {
  Roupa t0 = terno(dentro); return [=](Canvas& c, double a, double b, double h, double t, bool costas) { if (costas) { tecido(c, b, h, cor); c.drawLine(-t * .5, .35 * h, -t * .5, h * 1.1, S(.016, cor[3])); return; } t0(c, a, b, h, t, false); double x = t * .6; for (double s : {-1., 1.}) { Path p = pol({{x + s * .10, -.10}, {x + s * .155, .10 * h}, {x + s * .115, .62 * h}, {x + s * .14, 1.2 * h}, {s * b * 1.3, 1.2 * h}, {s * b * 1.3, -.10}}); cheio(c, p, F(gl({-b, 0}, {b, 0}, em_cores(cor), {0, .25, .62, 1})), .020); cheio(c, pol({{x + s * .07, -.06}, {x + s * .20, -.02}, {x + s * .185, .20 * h}, {x + s * .125, .13 * h}}), F(cor[0]), .018); for (double y : {.40, .58}) botao(c, x + s * .165, y * h, .014, "#7C6636"); } }; }
struct DaCabeca { double ang = 0, vira = 0, sobe = 0; bool costas = false; };
inline DaCabeca& CAB() { static thread_local DaCabeca d; return d; }
inline Path molde2(double k = 1) { vector<V2> P = molde(1); Linha L; for (auto& p : P) L.push_back({p.x * k, -p.y * k}); return pol(L); }
/// a mascara de chumbo em 2D, centrada em (0, 0), largura .88 da cabeca
inline void mascara2(Canvas& c, double k = 1) {
  c.save(); c.scale(k); cheio(c, molde2(), F(gl({-.3, -.18}, {.3, .20}, {"#C4CCDA", "#8E98AC", "#5E677E"}, {0, .5, 1})), .030); for (double s : {-1., 1.}) { c.drawPath(el(s * .235, 0, .145, .108), S(.016, "#4C5468")); c.drawPath(el(s * .235, 0, .132, .096), F(gl({-.2, -.1}, {.2, .12}, {"#7C869C", "#A2ACBE"}))); c.drawLine(s * .235 - .085, -.045, s * .235 - .020, -.070, S(.022, "#E8EEF8", .85)); } Sorte r(5); for (int i = 0; i < 12; i++) { double s = i % 2 ? 1 : -1; c.drawPath(el(s * .235 + r.entre(-.09, .09), r.entre(-.05, .07), .012, .010), F("#5A6478", .75)); } c.restore(); }
/// no rosto; antes de "poe" fica na mao direita e sobe com ela
inline NaMao mascarado(double poe = -1e9) { return [=](Canvas& c, const EmCena& e) {
  double k = suav((e.q - poe) / 9.); const DaCabeca& d = CAB(); if (d.costas) { if (k >= 1) { c.save(); c.rotate(d.ang); c.drawPath(cur({{-.49, .0}, {0, .06}, {.49, .0}}), S(.030, "#2A2228")); c.restore(); } return; } V2 a = e.D + V2{.02, .02}, b{d.vira * 1.05, .030 + d.sobe}; double r = d.ang * k + (1 - k) * 14; c.save(); if (k >= 1) { c.save(); c.rotate(d.ang); for (double s : {-1., 1.}) c.drawLine(b.x + s * .40, b.y, s * .495, b.y - .02, S(.030, "#2A2228")); c.restore(); }
  double ca = std::cos(rad(d.ang)), sa = std::sin(rad(d.ang)); V2 br{b.x * ca - b.y * sa, b.x * sa + b.y * ca}; V2 p = a * (1 - k) + br * k; c.translate(p.x, p.y); c.rotate(r); c.scale(1 - .35 * std::fabs(d.vira) * k, 1); mascara2(c, .78 + .22 * k); c.restore(); }; }
inline Op homem(int sem, double poe = -1e9) { return Op().U(.62).sem(sem).pisca(false).frente(mascarado(poe)).extra([](Pose& p, double) { CAB() = {p.ang, p.vira, p.sobe, p.costas != 0}; }); }
inline Op civil(int sem) { return Op().U(.62).sem(sem); }
// ------------------------------------------------------------------ A: o gancho (de LO a -1 e o fim do filme: chegam de cara limpa e poem as mascaras)
inline void cena_A(Quadro& Q, int q) {
  auto faz = [](const char* n, double s, double y, int d) { double x = s * .43; return Ator(n, Caminho{{LO, {x * 1.4, 2.3 + y, 0}}, {POE - 14, {x, y, 0}}, {DESCE - 8, {x, y, 0}}, {T_B + 20, {x * 1.15, 4.6 + y, 0}}},
      {{LO, G().E(-.40, .95).D(.42, .90).r(0)}, {POE - 12, G().D(.40, .62)}, {POE, G().D(.12, -.02).E(-.40, .92).ramp(8)}, {POE + 13, G().D(.40, .95).ramp(8)}, {6 + d, G().cab(s * 13).ramp(6)}, {CHUMBO - 6 + d, G().cab(-s * 9).ramp(6)}, {DESCE - 14 + d, G().cab(0).r(180).ramp(9)}},
      {{LO, "calmo"}, {POE - 14, "foco"}, {POE + 8, Cara("neutro").b("linha")}, {CHUMBO, Cara("neutro").b("reta")}}, LO, T_B + 9, homem(int(3 + s), POE).f(3.0).olhar({{LO, nullptr}})); };
  static const Ator a = faz("manoel", -1, .05, 0), b = faz("miguel", 1, .15, 1); pinta(Q, q, a, b);
  titulo(Q, q, -12, CHUMBO - 6, "HISTÓRIA REAL", V2{540, 330}, 140, "#FFFFFF"); titulo(Q, q, CHUMBO - 4, T_B - 6, "MÁSCARAS", V2{540, 290}, 175); titulo(Q, q, CHUMBO + 5, T_B - 6, "DE CHUMBO", V2{540, 450}, 165);
}
// ------------------------------------------------------------------ B: o garoto da pipa
inline void cena_B(Quadro& Q, int q) {
  static const Ator g("guri", [](double x) { return onde_guri(x); }, {{T_B - 9, G().D(.50, -.30).E(-.45, .4).r(-35)}, {PIPA, G().D(.55, -.45).r(-25)}, {ACHOU - 6, G().r(0).D(.45, .3).fr(10)}, {ACHOU + 6, G().E(-.60, -.30).D(.60, -.30).fr(-8).inc(-4).ag(.15).ramp(3)}, {MORTOS, G().E(-.20, .02).D(.20, .02).fr(-3).ag(.1)}}, {{T_B - 9, "feliz"}, {PIPA + 12, "uau"}, {ACHOU - 8, Cara("confuso").g(0, .9)}, {ACHOU + 4, Cara("susto").g(0, .9)}, {MORTOS, Cara("medo").b("grito").g(0, .8).pu(.022)}}, T_B - 9, T_C + 9, Op().U(.52).sem(4).treme(.0).olhar({{T_B - 9, V3(-1, 6, 6)}, {ACHOU - 10, V3(0, -.9, .2)}}));
  pinta(Q, q, g); titulo(Q, q, T_B - 2, ACHOU - 10, "3 DIAS DEPOIS", V2{540, 330}, 150, "#FFFFFF"); exclama(Q, q, {0, .5, 1.75}, ACHOU + 4, "!", "#E8322E", 1.2, 28);
}
inline void cena_C(Quadro& Q, int q) { titulo(Q, q, T_C, T_D - 3, "NITERÓI", V2{540, 300}, 170, "#FFFFFF"); titulo(Q, q, ANO, T_D - 3, "1966", V2{540, 490}, 270); }
// ------------------------------------------------------------------ D: a policia
inline void cena_D(Quadro& Q, int q) {
  static const Ator a("pm1", V3(-1.25, 2.9, 0), {{T_D - 9, G().E(-.42, .9).D(.42, .9).r(18)}, {T_D + 16, G().D(.18, -.45).ramp(7)}, {T_D + 28, G().D(.16, .45).fr(12)}}, {{T_D - 9, "triste"}}, T_D - 9, T_E + 9, civil(3).olhar({{T_D - 9, V3(0, .6, .2)}}).semchapeu([](double x) { return x > T_D + 24; }));
  static const Ator b("det", Caminho{{T_D - 9, {1.9, 3.0, 0}}, {T_D + 26, {.55, 2.65, 0}}}, {{T_D - 9, G().E(-.36, .55).D(.36, .55)}, {T_D + 30, G().fr(10).cab(6)}, {SINAIS, G().E(-.68, .10).D(.68, .10).fr(0).inc(3)}, {SINAIS + 30, G().D(.10, .05).E(-.36, .6)}}, {{T_D - 9, "foco"}, {T_D + 26, "duvida"}, {SINAIS, "confuso"}, {SINAIS + 30, "duvida"}}, T_D - 9, T_E + 9, civil(6).olhar({{T_D - 9, V3(0, .6, .2)}, {SINAIS + 28, nullptr}}));
  pinta(Q, q, a, b); titulo(Q, q, SINAIS - 2, T_E - 3, "NENHUM SINAL", V2{540, 290}, 140, "#FFFFFF"); titulo(Q, q, SINAIS + 14, T_E - 3, "DE VIOLÊNCIA", V2{540, 430}, 145);
}
inline void cena_E(Quadro&, int) {}
// ------------------------------------------------------------------ F: sinal de quem?
inline void cena_F(Quadro& Q, int q) {
  auto faz = [](const char* n, double s, double y) { return Ator(n, V3(s * .44, y, 0), {{T_F - 9, G().E(-.40, .95).D(.40, .95)}, {T_F + 4, G().s(-.05).cab(s * 4).fr(-7).ramp(9)}, {T_F + 20, G().E(-.62, .20).D(.62, .20).ramp(12)}}, {{T_F - 9, Cara("neutro").b("linha")}, {T_F + 12, Cara("uau").b("o")}}, T_F - 9, T_G + 9, homem(int(3 + s)).olhar({{T_F - 9, nullptr}, {T_F + 2, V3(0, -2.4, 6)}})); };
  static const Ator a = faz("manoel", -1, .05), b = faz("miguel", 1, .15); { double k = suav((q - T_F - 4) / 10.) * (.85 + .15 * std::sin(q * .7)); Q.brilho(540 + 60 * std::sin(q * .09), 90, 900 * k, "#FF8A30"); Q.brilho(540 + 60 * std::sin(q * .09), 40, 420 * k, "#FFE8A0"); } pinta(Q, q, a, b); titulo(Q, q, T_F + 2, T_G - 2, "SINAL", V2{540, 280}, 190, "#FFFFFF"); titulo(Q, q, T_F + 10, T_G - 2, "DE QUEM?", V2{540, 450}, 190, "#FF8A3E");
}
// ------------------------------------------------------------------ G: a oficina
inline void chave_f(Canvas& c, const EmCena& e) { V2 a = e.D; c.save(); c.translate(a.x, a.y); c.rotate(-150); cheio(c, ret(-.05, -.16, .05, .04, .02), F("#E8322E"), .028); c.drawLine(0, .04, 0, .26, S(.050)); c.drawLine(0, .04, 0, .25, S(.022, "#D8E0EC")); c.restore(); }
inline void cena_G(Quadro& Q, int q) {
  static const Ator a("manoel0", V3(-.74, .80, 0), {{T_G - 9, G().D(.42, .40).E(-.10, .42).fr(8)}, {T_G + 12, G().D(.36, .30)}, {T_G + 20, G().D(.44, .42)}, {T_G + 28, G().D(.36, .30)}, {T_G + 38, G().D(.50, .25).fr(-3)}}, {{T_G - 9, "foco"}, {T_G + 40, "orgulho"}}, T_G - 9, T_H + 9, civil(3).frente(chave_f).olhar({{T_G - 9, V3(0, 0, 1.3)}, {T_G + 38, V3(.7, .8, 1.6)}}));
  static const Ator b("miguel0", V3(.76, .80, 0), {{T_G - 9, G().E(-.40, .30).D(.30, .50)}, {T_G + 18, G().E(-.46, .10)}, {T_G + 40, G().E(-.5, -.1).D(.45, .4).inc(-3)}}, {{T_G - 9, "foco"}, {T_G + 24, "uau"}, {T_G + 40, "feliz"}}, T_G - 9, T_H + 9, civil(5).olhar({{T_G - 9, V3(0, 0, 1.5)}, {T_G + 40, V3(-.6, .8, 1.6)}}));
  pinta(Q, q, a, b); titulo(Q, q, T_G + 8, T_H - 3, "TÉCNICOS EM", V2{540, 280}, 130, "#FFFFFF"); titulo(Q, q, T_G + 16, T_H - 3, "ELETRÔNICA", V2{540, 420}, 155);
}
// ------------------------------------------------------------------ H: Sao Paulo ou Niteroi?
inline void cena_H(Quadro& Q, int q) {
  static const Ator e("esposa", V3(-.72, .55, 0), {{T_H - 9, G().E(-.42, .8).D(.55, -.50).r(25)}, {T_H + 12, G().D(.70, -.42)}, {T_H + 20, G().D(.50, -.55)}, {T_H + 28, G().D(.70, -.42)}, {T_H + 36, G().D(.50, -.55)}, {DESCEM, G().D(.30, .40).cab(8)}, {DESCEM + 14, G().D(.16, .06).E(-.30, .4)}}, {{T_H - 9, "feliz"}, {DESCEM - 2, "confuso"}, {DESCEM + 14, "susto"}}, T_H - 9, T_I + 9, civil(7).olhar({{T_H - 9, V3(1, 2.4, 2.4)}, {DESCEM + 16, V3(.9, .3, 1.5)}}));
  static const Ator a("manoel0", Caminho{{DESCEM - 6, {-2.6, 1.35, 0}}, {T_I + 4, {.15, .55, 0}}}, {{DESCEM - 9, G().E(-.4, .9).D(.4, .9)}}, {{DESCEM - 9, "neutro"}}, DESCEM - 6, T_I + 9, civil(3).olhar({{DESCEM - 9, V3(6, -4, 1.5)}}));
  static const Ator b("miguel0", Caminho{{DESCEM - 6, {-3.4, 1.5, 0}}, {T_I + 4, {-.75, .95, 0}}}, {{DESCEM - 9, G().E(-.4, .9).D(.4, .9)}}, {{DESCEM - 9, "duvida"}}, DESCEM - 6, T_I + 9, civil(5).olhar({{DESCEM - 9, V3(6, -4, 1.5)}}));
  if (q < DESCEM - 6) pinta(Q, q, e); else pinta(Q, q, a, b);
}
// ------------------------------------------------------------------ I: capas iguais
inline NaMao garrafa2(double q0) { return [=](Canvas& c, const EmCena& e) { if (e.q < q0) return; V2 a = e.D; double k = suav((e.q - q0) / 6.); c.save(); c.translate(a.x, a.y); c.scale(k); cheio(c, pol({{-.045, -.44}, {.045, -.44}, {.05, -.32}, {.11, -.22}, {.11, .10}, {-.11, .10}, {-.11, -.22}, {-.05, -.32}}), F(gl({-.1, 0}, {.1, 0}, {"#F0FCFF", "#A8DCF4", "#6AB0D8"})), .030); cheio(c, ret(-.11, -.16, .11, .02, .01), F("#FFFFFF"), .018); c.drawLine(-.06, -.07, .06, -.07, S(.03, "#2E7AC0")); cheio(c, ret(-.05, -.50, .05, -.43, .01), F("#2E72B8"), .022); c.restore(); }; }
inline void cena_I(Quadro& Q, int q) {
  auto faz = [](const char* n, double s) { return Ator(n, V3(s * .46, .35, 0), {{T_I - 9, G().E(-.55, .10).D(.55, .10).inc(s * 4)}, {T_I + 8, G().E(-.16, .30).D(.16, .30).inc(0).ramp(6)}, {T_I + 24, G().E(-.40, .9).D(.40, .9).r(0)}, {IGUAL, G().cab(s * 10).ramp(5)}, {AGUA - 10, G().cab(0)}, {AGUA - 4, s < 0 ? G().D(.52, .0).ramp(6) : G().r(-30).E(-.35, .5)}}, {{T_I - 9, "foco"}, {T_I + 24, "neutro"}, {AGUA - 4, s < 0 ? "esperto" : "duvida"}}, T_I - 9, T_J + 9, (s < 0 ? civil(3).frente(garrafa2(AGUA - 6)) : civil(5)).olhar({{T_I - 9, nullptr}, {AGUA - 2, s < 0 ? Alvo(nullptr) : Alvo(V3(-.1, .1, 1.3))}})); };
  static const Ator a = faz("manoel", -1), b = faz("miguel", 1); pinta(Q, q, a, b); titulo(Q, q, IGUAL, AGUA + 8, "IGUAIS", V2{540, 330}, 200);
}
// ------------------------------------------------------------------ J: o bar
inline void relogio2(Canvas& c, const EmCena& e) { V2 a = e.E; V2 u = e.cE - e.E; double t = tam(u); if (t > 1e-3) u = u * (1 / t); V2 p = a + u * .13; c.save(); c.translate(p.x, p.y); cheio(c, el(0, 0, .085, .085), F("#FFD23E"), .026); c.drawPath(el(0, 0, .055, .055), F("#FFFFFF")); c.drawLine(0, 0, 0, -.045, S(.016)); c.drawLine(0, 0, .035, .01, S(.016)); c.restore(); }
inline void cena_J(Quadro& Q, int q) {
  static const Ator g("garcom", V3(-.72, 1.35, 0), {{T_J - 9, G().E(-.30, .45).D(.30, .45)}, {T_J + 16, G().D(.42, .10)}, {T_J + 34, G().D(.16, .12).cab(-6).fr(6)}, {RELOGIO + 16, G().D(.30, .45).cab(5)}}, {{T_J - 9, "calmo"}, {T_J + 10, "fala"}, {T_J + 34, Cara("duvida").g(.8, 0)}}, T_J - 9, T_K + 9, civil(8).fala(T_J + 6, T_J + 32).olhar({{T_J - 9, nullptr}, {T_J + 30, V3(.62, -.1, 1.6)}}));
  static const Ator b = [] { Gestos k{{T_J - 9, G().E(-.42, .85).D(.38, .7).r(-8)}}; vector<CaraEm> c{{T_J - 9, "medo"}}; for (int x = T_J + 16; x < T_K - 6; x += 26) { k[x] = G().E(-.16, .10).fr(8).cab(6).ramp(4); c.push_back({x, Cara("foco").g(-.7, .8)}); k[x + 14] = G().E(-.40, .75).fr(-2).cab(-5).ramp(4); c.push_back({x + 14, Cara("medo").g(x % 4 ? .9 : -.9, 0)}); } return Ator("miguel", V3(.55, -.12, 0), k, c, T_J - 9, T_K + 9, civil(5).treme(.006).frente([](Canvas& q_, const EmCena& e) { relogio2(q_, e); suor(q_, e.q, T_J, T_K + 9, 1); }).olhar({{T_J - 9, nullptr}})); }();
  pinta(Q, q, g, b);
}
// ------------------------------------------------------------------ S: 18:30, no alto do morro
inline void cena_S(Quadro& Q, int q) {
  static const Ator a("manoel", V3(-.44, .1, 0), {{T_S - 9, G().E(-.40, .95).D(.34, .10)}, {T_S + 30, G().D(.46, -.10).cab(-5)}, {T_S + 54, G().D(.30, .15).cab(0).vira(-.06)}}, {{T_S - 9, "foco"}, {T_S + 30, "medo"}, {T_S + 56, "foco"}}, T_S - 9, T_U + 9, civil(3).frente(garrafa2(-1e6)).olhar({{T_S - 9, V3(.5, 0, 1.3)}, {T_S + 50, V3(0, -1, 7)}}));
  static const Ator b("miguel", V3(.46, .2, 0), {{T_S - 9, G().E(-.16, .10).fr(8).D(.40, .9)}, {T_S + 24, G().E(-.40, .8).fr(0)}, {T_S + 48, G().fr(-6)}}, {{T_S - 9, Cara("foco").g(-.7, .8)}, {T_S + 24, "medo"}, {T_S + 50, "susto"}}, T_S - 9, T_U + 9, civil(5).treme(.005).frente(relogio2).olhar({{T_S - 9, nullptr}, {T_S + 24, V3(-.4, 0, 1.4)}, {T_S + 48, V3(0, -1, 7)}}));
  pinta(Q, q, a, b); titulo(Q, q, T_S + 4, T_U - 2, "18:30", V2{540, 350}, 250);
}
// ------------------------------------------------------------------ K: a luz
inline void cena_K(Quadro& Q, int q) {
  static const Ator g("vizinha", Caminho{{T_K - 9, {-1.35, .10, 0}}, {LUZ_Q - 14, {-.42, .30, 0}}, {LUZ_Q + 14, {-.42, .30, 0}}, {LUZ_Q + 30, {-.48, -.10, 0}}}, {{T_K - 9, G().r(160).E(-.42, .8).D(.42, .8)}, {LUZ_Q - 10, G().D(.30, .30).r(175)}, {LUZ_Q + 6, G().fr(-6).E(-.50, .1).ramp(3)}, {LUZ_Q + 26, G().r(20).E(-.60, -.2).D(.24, .02).ramp(7)}}, {{T_K - 9, "calmo"}, {LUZ_Q + 4, "susto"}, {LUZ_Q + 30, Cara("medo").b("grito").pu(.022)}}, T_K - 9, T_L + 9, civil(9).olhar({{T_K - 9, V3(1, 40, 12)}, {LUZ_Q + 28, nullptr}}));
  pinta(Q, q, g); if (q >= LUZ_Q - 4) { Visto w = Q.proj(q, onde_luz(q)); V2 p = w.p; double k = suav((q - LUZ_Q + 4) / 10.); Q.brilho(p.x, p.y, 330 * k, "#FF8A30"); Q.brilho(p.x, p.y, 130 * k, "#FFE8A0"); }
  titulo(Q, q, LUZ_Q + 24, T_L - 2, "LUZ LARANJA", V2{540, 330}, 160, "#FF9A3E");
}
// ------------------------------------------------------------------ L: sem causa
inline void cena_L(Quadro& Q, int q) {
  static const Ator d("det0", V3(0, .80, 0), {{T_L - 9, G().E(-.34, .42).D(.34, .42).fr(10)}, {T_L + 14, G().D(.50, .30).cab(6)}, {T_L + 26, G().D(.20, .42).cab(-5)}, {CAUSA - 4, G().E(-.34, -.30).D(.34, -.30).fr(-4).cab(0).ramp(5)}, {CAUSA + 20, G().cab(8)}}, {{T_L - 9, Cara("foco").g(0, .9)}, {T_L + 24, Cara("duvida").g(0, .8)}, {CAUSA - 4, "confuso"}, {CAUSA + 18, "cansado"}}, T_L - 9, T_M + 9, civil(6).U(.70).olhar({{T_L - 9, V3(.1, -.3, 1)}, {CAUSA - 6, nullptr}}));
  pinta(Q, q, d); titulo(Q, q, T_L + 6, T_M - 2, "CAUSA DA MORTE:", V2{540, 280}, 120, "#FFFFFF"); titulo(Q, q, CAUSA - 6, T_M - 2, "???", V2{540, 450}, 260, "#FF4A3E");
}
inline void cena_M(Quadro& Q, int q) { titulo(Q, q, T_M, T_P - 3, "60 ANOS DEPOIS", V2{540, 330}, 140, "#FFFFFF"); }
