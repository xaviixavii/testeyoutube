// personagens.hpp : Maria Gabriela, a familia, os catadores, o fisico e a tua mao, uma funcao por cena.
#pragma once
#include "lugares.hpp"
inline Op gente(int sem) { return Op().U(.62).sem(sem); }
/// luz azul do po por cima do quadro, no ponto P do mundo
inline void aura(Quadro& Q, double q, V3 P, double r, double k = 1) { V2 p = Q.proj(q, P).p; k *= .90 + .10 * std::sin(q * .23); Q.brilho(p.x, p.y, r * k, "#1E7CFF"); Q.brilho(p.x, p.y, r * .38 * k, "#9ADCFF"); }
/// punhado de po que brilha, na mao
inline void punhado(Canvas& c, V2 a, double k = 1, int sem = 1) { c.drawPath(el(a.x, a.y - .03, .20 * k, .17 * k), F("#3AA8FF", .38)); Sorte r(sem); cheio(c, el(a.x, a.y - .02, .085 * k, .055 * k), F("#7ACCFF"), .012, "#1E5AB8"); for (int i = 0; i < 9; i++) c.drawPath(el(a.x + r.entre(-.08, .08) * k, a.y - .03 + r.entre(-.06, .03) * k, .014 * k, .014 * k), F("#E8FAFF")); }
/// pintas de po na pele: rosto e bracos. k = 0..1
inline void pintas(Canvas& c, const EmCena& e, double k, int sem) { if (k <= 0) return; Sorte r(sem); for (int i = 0; i < 15; i++) { double s = i % 2 ? 1 : -1, x = s * r.entre(.18, .36), y = r.entre(.02, .26), g = r.entre(.014, .030); if (i >= 15 * k) break; c.drawPath(el(x, y, g * 2.2, g * 2.2), F("#4AB4FF", .35)); c.drawPath(el(x, y, g, g), F("#6ACBFF")); } for (V2 a : {e.E, e.D}) for (int i = 0; i < int(6 * k); i++) c.drawPath(el(a.x + r.entre(-.09, .09), a.y + r.entre(-.09, .09), .022, .022), F("#5AC0FF")); }
// ------------------------------------------------------------------ A: "nao encosta!" (de LO a -1 e o fim do filme: "guarda essa regra")
/// a tua mao, que entra por baixo. t = 0 fora do quadro, 1 quase a tocar
inline double avanca(double q) { double a = suav((q - (LO + 24)) / 46.) * .70 + limita((q + 8) / double(PARA + 8), 0., 1.) * .30; return a * (1 - suav((q - PARA) / 6.)); }
inline void tua_mao(Quadro& Q, double q) {
  double t = avanca(q); if (t <= .01) return; double tr = 5 * std::sin(q * .9) * suav((q - 10) / 40.); V2 P{590 + 260 * (1 - t) + tr, 1330 + 725 * (1 - t) + 9 * std::sin(q * .21)};
  Q.pinta([&](Canvas& c) { c.save(); c.translate(P.x, P.y); c.rotate(-16 + 12 * (1 - t)); double W = 13;
    cheio(c, cur({{-86, 150}, {-104, 330}, {-128, 900}, {150, 900}, {118, 330}, {92, 150}}, true), F(gl({-120, 0}, {130, 0}, {"#FFFFFF", "#EEF0FA", "#B4B8D8"}, {0, .5, 1})), W);
    cheio(c, pol({{-150, 520}, {150, 500}, {190, 1100}, {-190, 1100}}), F(gl({-150, 0}, {160, 0}, {"#F2A24A", "#E0762E", "#A84A1C"})), W);
    auto dedo = [&](double x, double y, double L, double w, double r) { c.save(); c.translate(x, y); c.rotate(r); cheio(c, ret(-w, -L, w, 40, w), F(gl({-w, 0}, {w, 0}, {"#FFFFFF", "#F2F4FC", "#C4C8E4"})), W); c.drawPath(el(0, -L + w * .9, w * .72, w * .8), F("#8AD0FF", .30 + .35 * t)); c.restore(); };
    dedo(84, 96, 128, 27, 24); dedo(46, 60, 166, 28, 10); dedo(2, 50, 196, 29, 0); dedo(-44, 62, 246, 30, -7); cheio(c, cur({{-84, 70}, {-60, 30}, {0, 16}, {66, 30}, {104, 84}, {100, 170}, {60, 220}, {-50, 224}, {-96, 160}}, true), F(gl({-90, 40}, {90, 200}, {"#FFFFFF", "#EEF0FA", "#C0C4E0"})), W); dedo(-92, 140, 112, 28, -44); cheio(c, el(6, 130, 78, 66), F("#F6F8FE"), 0); c.restore(); });
}
inline void cena_A(Quadro& Q, int q) {
  static const Ator m("maria", V3(-.10, .74, 0), {{LO, G().E(-.34, .40).D(.34, .40).fr(4)}, {LO + 26, G().D(.44, -.02).E(-.40, .62).cab(4).ramp(7)}, {LO + 44, G().D(.16, .22).E(-.16, .22).cab(-3).ramp(7)}, {-14, G().E(-.42, .34).D(.42, .34).fr(9).cab(0).ramp(9)}, {BRILHA - 6, G().E(-.52, .14).D(.52, .14).cab(5)}, {PARA - 7, G().E(-.62, -.12).D(.62, -.12).fr(8).cab(0).ramp(4)}, {PARA + 6, G().E(-.56, -.02).D(.56, -.02).fr(3)}},
      {{LO, "fala"}, {-14, Cara("medo").g(.3, .8)}, {BRILHA - 6, Cara("susto").g(.3, .8)}, {PARA - 7, Cara("grita")}}, LO, T_B + 9, gente(7).pisca(false).fala(LO + 8, PARA + 34).mE([](double q) { return q > PARA - 8 ? 1. : .4; }).mD([](double q) { return q > PARA - 8 ? 1. : .4; }));
  pinta(Q, q, m); aura(Q, q, {0, -.18, 1.0}, 520 + 80 * std::sin(q * .11)); tua_mao(Q, q);
  titulo(Q, q, -14, BRILHA - 2, "BRILHA", V2{540, 280}, 210, "#6AD0FF"); titulo(Q, q, PARA - 5, T_B - 2, "NÃO ENCOSTA!", V2{540, 300}, 165, "#FF4A3E");
}
// ------------------------------------------------------------------ B: passaram no corpo
inline void cena_B(Quadro& Q, int q) {
  auto faz = [](const char* n, V3 p, int d, int sem, const char* c0) { Gestos k{{T_B - 9, G().E(-.30, .45).D(.30, .45).fr(8)}}; for (int x = T_B + 14 + d, i = 0; x < T_C; x += 13, i++) k[x] = i % 2 ? G().E(-.24, .62, .02).D(.44, .30).cab(-7).ramp(6) : G().D(.20, .60, .12).E(-.46, .20).cab(7).ramp(6); return Ator(n, p, k, {{T_B - 9, "uau"}, {T_B + 22 + d, c0}, {CORPO + d, "feliz"}}, T_B - 9, T_C + 9, gente(sem).frente([d, sem](Canvas& c, const EmCena& e) { pintas(c, e, limita((e.q - T_B - 14 - d) / 46., 0., 1.), sem); }).olhar({{T_B - 9, V3(0, -.6, .8)}, {T_B + 34 + d, nullptr}})); };
  static const Ator a = faz("dono", {-.80, .42, 0}, 0, 3, "sorri"), b = faz("prima", {.80, .46, 0}, 7, 8, "feliz"), c = faz("irmao", {.0, .95, 0}, 13, 5, "uau"); pinta(Q, q, c, a, b); aura(Q, q, {0, -.62, .95}, 430); titulo(Q, q, T_B + 2, CORPO - 6, "HISTÓRIA REAL", V2{540, 300}, 140, "#FFFFFF"); titulo(Q, q, CORPO, T_C - 3, "NO CORPO", V2{540, 300}, 190, "#6AD0FF");
}
// ------------------------------------------------------------------ C: quatro velas
inline void cena_C(Quadro& Q, int q) {
  for (int i = 0; i < 4; i++) { double q1 = apaga_vela(i), h = .34 + .05 * ((i * 3) % 4); V3 p(XV[i], 0, .97 + h + .09); if (q < q1) aura(Q, q, p, 0); double t = q - q1; if (t >= 0 && t < 40) { V2 o = Q.proj(q, p).p; Q.pinta([&](Canvas& c) { for (int k = 0; k < 7; k++) { double u = t - k * 2.2; if (u < 0) continue; c.drawPath(el(o.x + 16 * std::sin(u * .22 + k), o.y - u * 7, 9 + u * .7, 9 + u * .7), F("#C8C4E0", max(0., .26 - u * .008))); } }); } }
  titulo(Q, q, T_C + 2, T_D - 2, "4 MORTES", V2{540, 330}, 210, "#FFFFFF");
}
// ------------------------------------------------------------------ D: a clinica
inline void cena_D(Quadro& Q, int q) {
  static const Ator a("catador1", Caminho{{T_D - 9, {-1.9, -.4, 0}}, {T_D + 34, {-.95, .70, 0}}}, {{T_D - 9, G().E(-.42, .85).D(.42, .85)}, {T_D + 36, G().D(.62, -.35).ramp(6)}, {T_D + 62, G().E(-.55, .10).D(.55, .05).cab(6)}}, {{T_D - 9, "duvida"}, {T_D + 34, "uau"}, {T_D + 62, "feliz"}}, T_D - 9, T_E + 9, gente(2).olhar({{T_D - 9, V3(.4, 1.6, 1.8)}, {T_D + 60, nullptr}}));
  static const Ator b("catador2", Caminho{{T_D - 9, {2.6, -.2, 0}}, {T_D + 46, {1.55, .55, 0}}}, {{T_D - 9, G().E(-.42, .85).D(.42, .85)}, {T_D + 48, G().E(-.20, .02).D(.42, .7).cab(-6)}, {T_D + 74, G().E(-.5, .2).D(.5, .2).cab(4)}}, {{T_D - 9, "neutro"}, {T_D + 46, "duvida"}, {T_D + 74, "esperto"}}, T_D - 9, T_E + 9, gente(6).olhar({{T_D - 9, V3(.4, 1.6, 1.8)}, {T_D + 74, nullptr}}));
  pinta(Q, q, a, b); titulo(Q, q, T_D + 62, T_E - 3, "ABANDONADO", V2{540, 290}, 170);
}
// ------------------------------------------------------------------ E: vendem ao ferro-velho
inline void cena_E(Quadro& Q, int q) {
  static const Ator a("catador1", [](double x) { return V3(x_carro(x) - 1.32, .25, 0); }, {{T_E - 9, G().E(-.34, .42).D(.34, .42).r(90).fr(8)}}, {{T_E - 9, "foco"}, {T_E + 40, "feliz"}}, T_E - 9, T_F + 9, gente(2));
  static const Ator b("catador2", [](double x) { return V3(x_carro(x) - .55, 1.25, 0); }, {{T_E - 9, G().E(-.42, .8).D(.42, .8)}, {T_E + 44, G().r(20).D(.52, .05).E(-.4, .7)}, {T_E + 60, G().D(.60, -.45)}}, {{T_E - 9, "calmo"}, {T_E + 44, "feliz"}}, T_E - 9, T_F + 9, gente(6));
  static const Ator d("dono", V3(1.45, .75, 0), {{T_E - 9, G().E(-.40, .7).D(.40, .7).r(-20)}, {T_E + 26, G().E(-.50, .1).D(.50, .1).fr(6)}, {T_E + 48, G().E(-.62, .05).D(.30, .4).fr(0)}}, {{T_E - 9, "neutro"}, {T_E + 26, "uau"}, {T_E + 48, "sorri"}}, T_E - 9, T_F + 9, gente(3).olhar({{T_E - 9, V3(-.4, .2, .8)}, {T_E + 60, nullptr}}));
  pinta(Q, q, d, b, a); if (q > T_E + 48) moedas(Q, q, T_E + 50, V3(1.0, .55, 1.15), V3(.1, 1.0, 1.15), 7, 2, 16);
}
// ------------------------------------------------------------------ F: a luz azul, de noite
inline void capsula2(Canvas& c, const EmCena& e) { if (e.q < LEVA) return; V2 a = (e.E + e.D) * .5 + V2{0, -.02}; c.drawPath(el(a.x, a.y - .18, .46, .34), F("#2E9CFF", .28)); cheio(c, ret(a.x - .21, a.y - .10, a.x + .21, a.y + .16, .04), F(gl({a.x - .2, 0}, {a.x + .2, 0}, {"#C4CCDA", "#8E98AC", "#5E677E"})), .026); cheio(c, ret(a.x - .24, a.y - .16, a.x + .24, a.y - .06, .03), F(gl({a.x - .2, 0}, {a.x + .2, 0}, {"#D4DCE8", "#A2ACBE", "#6E788E"})), .024); cheio(c, el(a.x, a.y - .16, .16, .055), F("#7ACCFF"), .014, "#1E5AB8"); c.drawPath(el(a.x, a.y - .17, .09, .028), F("#F0FCFF")); }
inline void cena_F(Quadro& Q, int q) {
  static const Ator d("dono", Caminho{{T_F - 9, {-1.9, 1.0, 0}}, {AZUL - 6, {-.42, .72, 0}}, {LEVA - 8, {-.10, .66, 0}}, {LEVA + 6, {-.10, .66, 0}}, {T_G + 14, {-1.0, 3.6, 0}}}, {{T_F - 9, G().E(-.42, .85).D(.42, .85)}, {AZUL - 8, G().E(-.60, -.05).D(.60, -.05).fr(-6).r(30).ramp(4)}, {LEVA - 14, G().E(-.24, .30).D(.24, .30).fr(14).r(35)}, {LEVA + 2, G().E(-.20, .16).D(.20, .16).fr(0).r(10)}}, {{T_F - 9, "cansado"}, {AZUL - 8, "uau"}, {LEVA, "feliz"}}, T_F - 9, T_G + 9, gente(3).frente([](Canvas& c, const EmCena& e) { if (e.q < LEVA + 9) capsula2(c, e); }).tras([](Canvas& c, const EmCena& e) { if (e.q >= LEVA + 9) capsula2(c, e); }).olhar({{T_F - 9, nullptr}, {AZUL - 14, V3(.6, .6, .8)}, {LEVA, nullptr}}));
  if (q < LEVA) aura(Q, q, {.62, .55, 1.0}, 520 * suav((q - T_F + 10) / 30.)); else if (q >= LEVA + 9) { double u = limita((q - LEVA - 6) / double(T_G + 8 - LEVA), 0., 1.); aura(Q, q, {-.10 - .9 * u, .4 + 2.9 * u, 1.05}, 330); } pinta(Q, q, d); titulo(Q, q, AZUL - 4, LEVA + 14, "LUZ AZUL", V2{540, 290}, 200, "#6AD0FF"); exclama(Q, q, {-.42, .7, 2.05}, AZUL - 8, "!", "#FFD23E", 1.1, 26);
}
// ------------------------------------------------------------------ G: deu de presente
inline void cena_G(Quadro& Q, int q) {
  static const Ator d("dono", V3(.0, .48, 0), {{T_G - 9, G().E(-.20, .30).D(.20, .30).fr(6)}, {T_G + 8, G().D(.76, .16).E(-.22, .35).cab(5).ramp(6)}, {T_G + 30, G().E(-.76, .16).D(.26, .35).cab(-5).ramp(6)}, {T_G + 50, G().E(-.5, -.15).D(.5, -.15).cab(0)}}, {{T_G - 9, "sorri"}, {T_G + 8, "feliz"}}, T_G - 9, T_H + 9, gente(3).frente([](Canvas& c, const EmCena& e) { if (e.q < T_G + 18) punhado(c, e.D, 1, 2); if (e.q < T_G + 40) punhado(c, e.E, 1, 4); }));
  static const Ator a("amigo", V3(1.12, .62, 0), {{T_G - 9, G().E(-.34, .5).D(.34, .5).r(-20)}, {T_G + 6, G().E(-.44, .18).ramp(6)}, {T_G + 24, G().E(-.18, .06).D(.18, .10).fr(6)}, {T_G + 48, G().E(-.40, -.10)}}, {{T_G - 9, "duvida"}, {T_G + 18, "uau"}, {T_G + 44, "feliz"}}, T_G - 9, T_H + 9, gente(5).frente([](Canvas& c, const EmCena& e) { if (e.q >= T_G + 18) punhado(c, e.E, 1.1, 2); }));
  static const Ator b("prima", V3(-1.12, .62, 0), {{T_G - 9, G().E(-.34, .5).D(.34, .5).r(20)}, {T_G + 28, G().D(.44, .18).ramp(6)}, {T_G + 46, G().D(.40, -.12).E(-.40, .1)}}, {{T_G - 9, "sorri"}, {T_G + 38, "uau"}}, T_G - 9, T_H + 9, gente(8).frente([](Canvas& c, const EmCena& e) { if (e.q >= T_G + 40) punhado(c, e.D, 1.1, 4); }));
  pinta(Q, q, a, b, d); aura(Q, q, {0, -.35, 1.0}, 300); titulo(Q, q, T_G + 22, T_H - 3, "DE PRESENTE!", V2{540, 290}, 170);
}
// ------------------------------------------------------------------ H: todos doentes
inline void enjoo(Canvas& c, double q, double f) { for (double s : {-1., 1.}) c.drawPath(el(s * .27, .17, .10, .065), F("#8AC85A", .55)); for (int i = 0; i < 3; i++) { double t = std::fmod(q * .035 + f + i / 3., 1.); c.drawPath(cur({{.10 + .16 * i, -.58 - t * .30}, {.16 + .16 * i, -.66 - t * .30}, {.10 + .16 * i, -.74 - t * .30}, {.16 + .16 * i, -.82 - t * .30}}), S(.030, "#7AC04A", .85 * std::sin(PI * t))); } }
inline void cena_H(Quadro& Q, int q) {
  auto faz = [](const char* n, double x, double y, int sem, double f) { Gestos k{{T_H - 9, G().E(-.12, .52).D(.12, .52).fr(14).cab(sem % 2 ? 9 : -9)}}; for (int a = T_H + 10 + int(f * 20), i = 0; a < T_I; a += 24, i++) k[a] = i % 2 ? G().fr(13).cab(sem % 2 ? 10 : -10) : G().fr(20).cab(sem % 2 ? -6 : 6); return Ator(n, V3(x, y, 0), k, {{T_H - 9, "cansado"}, {T_H + 24 + int(f * 30), "triste"}, {T_H + 60 + int(f * 10), "cansado"}}, T_H - 9, T_I + 9, gente(sem).treme(.004).frente([f](Canvas& c, const EmCena& e) { enjoo(c, e.q, f); })); };
  static const Ator a = faz("amigo", -1.15, .30, 5, .1), b = faz("prima", -.36, .52, 8, .5), c = faz("dono", .42, .30, 3, .3), d = faz("irmao", 1.20, .52, 6, .8); pinta(Q, q, b, d, a, c); titulo(Q, q, T_H + 30, T_I - 3, "TODO MUNDO MAL", V2{540, 290}, 135, "#A8E06A");
}
// ------------------------------------------------------------------ I: so ela desconfiou
inline void cena_I(Quadro& Q, int q) {
  static const Ator m("maria", V3(-.12, .52, 0), {{T_I - 9, G().E(-.34, .6).D(.34, .6).r(-10)}, {T_I + 22, G().D(.12, .06).E(-.20, .45).r(35).ramp(8)}, {PO_Q - 6, G().D(.66, .10).cab(4).r(25).ramp(5)}}, {{T_I - 9, "triste"}, {T_I + 20, Cara("duvida").g(.8, .1)}, {PO_Q - 6, Cara("foco").g(.8, .1)}}, T_I - 9, T_J + 9, gente(7));
  static const Ator d("dono", V3(-1.35, 1.0, 0), {{T_I - 9, G().E(-.12, .52).D(.12, .52).fr(16).cab(9)}, {T_I + 40, G().cab(-6)}}, {{T_I - 9, "cansado"}}, T_I - 9, T_J + 9, gente(3).frente([](Canvas& c, const EmCena& e) { enjoo(c, e.q, .2); }));
  pinta(Q, q, d); aura(Q, q, {.95, 1.15, 1.5}, 380); pinta(Q, q, m); titulo(Q, q, T_I + 14, T_J - 3, "MARIA", V2{540, 270}, 185, "#FFFFFF"); titulo(Q, q, T_I + 20, T_J - 3, "GABRIELA", V2{540, 430}, 185, "#FFD23E"); exclama(Q, q, {.42, .5, 2.02}, PO_Q - 4, "?", "#6AD0FF", 1.5, 34);
}
// ------------------------------------------------------------------ J: o onibus
inline void saco2(Canvas& c, const EmCena& e) { V2 a = (e.E + e.D) * .5 + V2{0, .20}; double p = .75 + .25 * std::sin(e.q * .25); c.drawPath(el(a.x, a.y, .50, .44), F("#2E9CFF", .22 * p)); cheio(c, cur({{a.x - .10, a.y - .24}, {a.x - .24, a.y - .08}, {a.x - .29, a.y + .16}, {a.x - .20, a.y + .29}, {a.x + .20, a.y + .29}, {a.x + .29, a.y + .16}, {a.x + .24, a.y - .08}, {a.x + .10, a.y - .24}}, true), F(gl({a.x - .28, 0}, {a.x + .28, 0}, {"#FFFFFF", "#E8ECF4", "#AEB6CC"})), .026); c.drawPath(el(a.x, a.y + .08, .17, .15), F("#4AB0FF", .55 * p)); c.drawPath(el(a.x, a.y + .09, .09, .08), F("#D0F2FF", .8 * p)); cheio(c, cur({{a.x - .10, a.y - .24}, {a.x - .16, a.y - .36}, {a.x, a.y - .31}, {a.x + .16, a.y - .36}, {a.x + .10, a.y - .24}}, true), F("#F2F4FA"), .022); }
inline void cena_J(Quadro& Q, int q) {
  auto fig = [](const char* n, V3 p, int sem, const char* c, double r) { return Ator(n, p, {{T_J - 9, G().E(-.30, .55).D(.30, .55).r(r).cab(sem % 2 ? 4 : -4)}, {T_J + 50 + sem * 3, G().cab(sem % 2 ? -4 : 5)}}, {{T_J - 9, c}}, T_J - 9, T_K + 9, gente(sem).U(.60).apaga(.18)); };
  static const Ator f1 = fig("velho", {-1.02, 1.45, 0}, 4, "calmo", 10), f2 = fig("amigo", {1.02, 1.50, 0}, 5, "cansado", -10), f3 = fig("prima", {-.98, 2.75, 0}, 8, "sorri", 0), f4 = fig("catador2", {1.0, 2.75, 0}, 6, "neutro", 0), f5 = fig("moca", {.02, 3.4, 0}, 9, "neutro", 0);
  static const Ator m("maria", V3(.0, .10, 0), {{T_J - 9, G().E(-.17, .30).D(.17, .30).fr(3)}, {T_J + 26, G().cab(-5)}, {T_J + 44, G().cab(5)}, {VIG - 10, G().cab(0).fr(6).E(-.19, .24).D(.19, .24)}}, {{T_J - 9, "foco"}, {T_J + 24, Cara("medo").g(-.9, 0)}, {T_J + 44, Cara("medo").g(.9, 0)}, {VIG - 10, "foco"}}, T_J - 9, T_K + 9, gente(7).treme(.004).frente(saco2));
  pinta(Q, q, f5, f3, f4, f1, f2, m); aura(Q, q, {0, -.15, 1.0}, 210); titulo(Q, q, T_J + 46, VIG + 22, "DE ÔNIBUS!", V2{540, 290}, 190);
}
// ------------------------------------------------------------------ K: o fisico
inline void detector(Canvas& c, const EmCena& e) { V2 a = e.E, b = e.D; double k = suav((e.q - DISPARA) / 5.), tr = k * .012 * std::sin(e.q * 2.9); V2 p = a + V2{-.02 + tr, .06}; c.drawPath(cur({p + V2{.18, .02}, (p + b) * .5 + V2{0, .26}, b}), S(.034, "#2A2630")); cheio(c, ret(p.x - .25, p.y - .20, p.x + .25, p.y + .18, .05), F(gl({p.x - .2, 0}, {p.x + .2, 0}, {"#FFD86A", "#F2B83A", "#B87A1E"})), .028); cheio(c, ret(p.x - .19, p.y - .15, p.x + .19, p.y + .06, .03), F("#FFF8E4"), .018); double g = rad(agulha(e.q)); c.drawPath(cur({{p.x + .06, p.y - .10}, {p.x + .12, p.y - .07}, {p.x + .16, p.y - .01}}), S(.034, "#E8322E")); c.drawLine(p.x, p.y + .05, p.x + .17 * std::sin(g), p.y + .05 - .17 * std::cos(g), S(.022, "#2A2028")); if (k > .5) cheio(c, el(p.x + .16, p.y + .12, .036, .036), F(int(e.q / 3) % 2 ? "#FF3A2A" : "#7A1E1E"), .014); cheio(c, ret(b.x - .06, b.y - .20, b.x + .06, b.y + .12, .05), F(gl({b.x - .06, 0}, {b.x + .06, 0}, {"#E8EEF6", "#A8B2C4", "#6E788E"})), .024); }
inline void cena_K(Quadro& Q, int q) {
  static const Ator f("fisico", Caminho{{T_K - 9, {-1.7, .30, 0}}, {DISPARA - 8, {-.38, .28, 0}}, {DISPARA, {-.38, .28, 0}}, {DISPARA + 9, {-.52, .24, 0}}}, {{T_K - 9, G().E(-.26, .28).D(.40, .30)}, {DISPARA - 10, G().D(.62, .22).r(12).fr(5)}, {DISPARA + 2, G().fr(-7).D(.42, .20).ramp(3)}, {DEFEITO - 14, G().E(-.10, .04).D(.30, .30).fr(5).cab(-6).r(0)}, {DEFEITO, G().E(-.12, .10).cab(6).ramp(3)}, {DEFEITO + 8, G().E(-.10, .02).cab(-6).ramp(3)}, {DEFEITO + 16, G().E(-.12, .10).cab(6).ramp(3)}}, {{T_K - 9, "calmo"}, {DISPARA, "susto"}, {DISPARA + 22, Cara("confuso").g(-.2, .8)}, {DEFEITO, Cara("duvida").g(-.2, .8)}}, T_K - 9, T_L + 9, gente(4).frente(detector));
  static const Ator m("maria", V3(1.45, 1.35, 0), {{T_K - 9, G().E(-.16, .30).D(.16, .30).r(-15)}, {DISPARA + 4, G().E(-.20, -.02).D(.20, .02).fr(-3)}}, {{T_K - 9, "triste"}, {DISPARA + 2, "medo"}}, T_K - 9, T_L + 9, gente(7));
  pinta(Q, q, m, f); exclama(Q, q, {-.45, .25, 2.05}, DISPARA, "!", "#E8322E", 1.2, 28); titulo(Q, q, DEFEITO - 4, T_L - 2, "DEFEITO?", V2{540, 290}, 200);
}
inline void cena_L(Quadro& Q, int q) { titulo(Q, q, RAD - 21, T_M - 2, "CÉSIO-137", V2{540, 300}, 205, "#6AD0FF"); titulo(Q, q, RAD - 2, T_M - 2, "RADIOATIVO", V2{540, 480}, 170, "#FF4A3E"); if (q >= RAD - 2) Q.estrela(540, 1560, 0, "#FFD23E"); }
// ------------------------------------------------------------------ M: o estadio
inline void branco2(Canvas& c, const EmCena& e) { V2 b = e.D; cheio(c, ret(b.x - .05, b.y - .24, b.x + .05, b.y + .10, .05), F("#F2B83A"), .024); }
inline void cena_M(Quadro& Q, int q) {
  static const auto T = [&] { vector<V3> P; for (int f = 0; f < 6; f++) for (int i = 0; i < 26; i++) { double x = -8.0 + f * 3.2, y = 4.5 + i * 1.05; if (std::fabs(x) < 1.0 && y < 7) continue; P.push_back({x + .25 * std::sin(i * 1.9 + f), y, 0}); } return turma(*Q.P, {"amigo", "prima", "catador1", "moca", "velho", "irmao", "catador2"}, P, T_M - 9, T_N + 9, {{T_M - 9, {"medo", "triste", "neutro", "duvida"}}}, Tu().sem(4).U(.60).centro(Par(0, -3)).alvo(V3(0, -2, 1.6)).apaga(.15).perto(3.0)); }();
  static const Ator a("tecnico", V3(-.62, .55, 0), {{T_M - 9, G().E(-.34, .6).D(.55, .30).r(20)}, {T_M + 24, G().D(.60, -.05)}, {T_M + 42, G().D(.52, .45)}, {T_M + 62, G().D(.60, .05)}, {T_M + 84, G().D(.52, .45)}}, {{T_M - 9, "foco"}}, T_M - 9, T_N + 9, gente(4).frente(branco2));
  static const Ator b("moca", V3(.56, .60, 0), {{T_M - 9, G().E(-.72, .22).D(.72, .22).r(-10)}, {T_M + 46, G().cab(6)}}, {{T_M - 9, "medo"}, {T_M + 50, "triste"}}, T_M - 9, T_N + 9, gente(9)); pinta(Q, q, T, b, a); titulo(Q, q, CEM, T_N - 3, "+100 MIL", V2{540, 280}, 230); titulo(Q, q, CEM + 9, T_N - 3, "PESSOAS", V2{540, 450}, 150, "#FFFFFF");
}
// ------------------------------------------------------------------ N: a demolicao
inline void cena_N(Quadro& Q, int q) { for (int i = 0; i < 7; i++) poeira(Q, q, V3(-2.2 + i * .75, 2.5 + .3 * (i % 2), .15), 1.5, CAI + 12 + i * 2, i + 3, Po().cor({"#B08A6A", "#D8B890", "#F4E4CC"})); titulo(Q, q, CAI, T_O - 3, "DEMOLIDAS", V2{540, 290}, 185); }
// ------------------------------------------------------------------ O: a cidade que ela salvou
inline void cena_O(Quadro& Q, int q) {
  static const Ator m("maria", V3(-.10, .55, 0), {{T_O - 9, G().E(-.40, .85).D(.40, .85).r(180)}, {AVISO - 10, G().r(12).ramp(16)}, {AVISO + 14, G().D(.14, .20).cab(4).ramp(9)}}, {{T_O - 9, "neutro"}, {AVISO + 10, Cara("neutro").b("sorriso")}}, T_O - 9, T_P + 9, gente(7));
  pinta(Q, q, m); titulo(Q, q, T_O + 4, AVISO - 2, "MARIA GABRIELA", V2{540, 290}, 135, "#FFFFFF"); titulo(Q, q, T_O + 10, AVISO - 2, "37 ANOS", V2{540, 430}, 120, "#FFD23E"); titulo(Q, q, AVISO + 6, T_P - 3, "ELA AVISOU", V2{540, 310}, 180);
}
