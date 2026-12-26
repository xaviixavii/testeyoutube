// lugares.hpp : a praca de Sao Paulo (A, B e F), o zoologico (C) e a sala de votacao (D e E). Metros; chao em z = 0.
#pragma once
#include "historia.hpp"
inline const V3 SOL{-.62, .50, -.62}, SOL_POR{.30, .80, -.40};
constexpr double PALCO = .45;
inline void cidade(Mundo& m, int seed, bool tarde = false) {
  m.ceu(tarde ? "ceu4_por" : "ceu4_dia", {.amb = tarde ? "#8A6AD0" : "#8CA4F0", .forca = tarde ? .85 : .72, .rot = tarde ? 0. : 40. + seed * 50, .chao = "#B0A0A8"}); m.sol(tarde ? SOL_POR : SOL, tarde ? 3.6 : 4.4, tarde ? "#FFC08A" : "#FFE6C0");
  m.chapa(-120, -60, 120, 160, 0, mtex("paver", {.45, .45}, {.alt = "paver", .fb = .4, .rug = .9, .tinta = tarde ? "#E8C4B8" : "#D4D4DC", .mul = 1.35}));
  Sorte r(uint64_t(seed) + 40); static const char* C[] = {"#F0D8B0", "#E8B898", "#C8DCE4", "#F4E8D0", "#D8C0A8", "#E4CC90"}; int i = 0;
  for (double y : {17., 30., 46.}) { for (double x = -44; x < 45; x += 8.2) { double h = r.entre(9, 17) + (y - 17) * .55; if (y < 20 && std::fabs(x) < 5) { i++; continue; } predio(m, {x + r.entre(-.8, .8), y, 0}, r.entre(6, 7.6), 7, h, i % 2 ? "arranha" : "arranha2", C[i % 6], i % 5 == 0 ? 2 : i % 7 == 0 ? 1 : 0); i++; } }
  for (double x : {-7.6, 7.6}) for (double y : {3., 10.}) arv(m, {x + r.entre(-.4, .4), y, 0}, r.entre(.95, 1.15), i++); for (double x : {-5.2, 5.2}) poste(m, {x, 6.2, 0}, 4.2);
}
inline void palanque(Mundo& m) {   // palco de madeira com o nome da candidata
  palco3(m, 5.2, 3.0, PALCO); auto md = MC(); for (int s : {-1, 1}) m.caixa({.14, .14, 3.6}, {s * 2.35, 1.9, 1.8}, md, {.eixo = 2}); m.contorna(m.caixa({5.1, .08, .95}, {0, 1.85, 3.45}, sombria(LONA("#2E8A4E", .9, 1.6), .4), {.bis = .01}), 3.4); m.letreiro("CACARECO", {0, 1.78, 3.45}, 4.2, "#FFE27A", {}, .60);
}
inline void lugar_A(Mundo& m) { cidade(m, 1); palanque(m); canteiro(m, {-3.5, 1.6, 0}, 1.2, 2); canteiro(m, {3.6, 1.7, 0}, 1.2, 5); }
inline void lugar_B(Mundo& m) {
  cidade(m, 2); caixote(m, {0, .9, 0}, {1.2, .8, .5}, .05); caixote(m, {1.05, 1.2, 0}, {.6, .5, .4}, .3); auto md = MC(); for (int s : {-1, 1}) m.caixa({.12, .12, 3.3}, {s * 1.9, 2.3, 1.65}, md, {.eixo = 2}); m.contorna(m.caixa({4.1, .07, .8}, {0, 2.25, 3.0}, sombria(LONA("#B03A34", .9, 1.6), .4), {.bis = .01}), 3.2); m.letreiro("PROMESSAS", {0, 2.18, 3.0}, 3.4, "#FFF0D0", {}, .52);
  canteiro(m, {-2.9, -1.9, 0}, 1.2, 3); caixote(m, {2.9, -1.2, 0}, {.6, .46, .4}, .2); chapeu(m, {2.9, -1.2, .40}, {0, 0, .3}, 1.15);
}
inline void lugar_C(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8CA4F0", .forca = .70, .rot = 170, .chao = "#7A9A5A"}); m.sol(SOL, 4.5, "#FFE6C0"); m.chapa(-200, -100, 200, 300, 0, chao4({"#5E8A3C", "#6E9A44", "#84AE52", "#A2C46C"}, {.nevoa = {"#C8DCE8", 50, 500, .7}})); serra(m, "#7E9CC0", 420, 34, 0, 360, 4); serra(m, "#6A9A8A", 260, 16, 0, 360, 5);
  Sorte r(9); vector<V3> P; vector<double> h; for (int i = 0; i < 7000; i++) { double x = r.entre(-13, 13), y = r.entre(-4.5, 24); P.push_back({x, y, 0}); h.push_back(r.entre(.05, .13) * (y > 2 ? 1.9 : 1)); } capim(m, P, h, 4, {"#4E8E3E", "#76AE4C", "#3E7434", "#A2C862"}, {7, 12});
  cerca(m, {-13, 1.35, 0}, {-.6, 1.35, 0}, 2.2, .95, 1); cerca(m, {3.4, 1.35, 0}, {13, 1.35, 0}, 2.2, .95, 6); int i = 0; for (V3 k : {V3(-6, 10, 0), V3(5.4, 11, 0), V3(-10, 17, 0), V3(10.5, 16, 0), V3(1, 22, 0), V3(-3.4, 25, 0), V3(16, 26, 0), V3(-17, 27, 0)}) arv(m, k, r.entre(1.1, 1.5), i++);
  auto md = MC(); for (int s : {-1, 1}) m.caixa({.20, .20, 3.7}, {.9 + s * 2.35, 5.4, 1.85}, md, {.eixo = 2}); m.contorna(m.caixa({5.4, .12, .95}, {.9, 5.3, 3.35}, TB("#C88A54", 1.5), {.bis = .02, .eixo = 0}), 3.4); m.letreiro("ZOOLÓGICO", {.9, 5.2, 3.35}, 4.5, "#FFF0C0", {}, .58);
  canteiro(m, {-3.4, -1.5, 0}, 1.1, 7); barril(m, {3.4, -.7, 0}); frente(m, "verde", {{2.7, -1.6, .42}, {3.0, -1.3, .55}, {-3.0, -2.3, .40}});
}
inline void sala(Mundo& m, bool tudo) {
  m.ceu("ceu4_dia", {.amb = "#A6B4F0", .forca = .55, .chao = "#B09A90"}); galeria(m, 14, 4, 5.6, false, "damasco_cl"); m.luz({-2.6, -2.2, 4.2}, 120, "#FFE0A8", .35, true); m.luz({3.0, -3, 3.2}, 90, "#FFE8C8", .4); m.luz({0, 2.6, 4.6}, 60, "#FFD8A0", .4);
  if (tudo) for (int s : {-1, 1}) { m.caixa({.9, .06, 1.3}, {s * 3.6, 3.86, 2.6}, mat("#F6EEDC", {.rug = .8}), {.bis = .01}); m.letreiro("VOTE", {s * 3.6, 3.80, 2.9}, .7, "#B03A34", {}, .22); m.letreiro("1959", {s * 3.6, 3.80, 2.45}, .7, "#2E5AA6", {}, .22); }
}
/// urna de madeira com fenda, em cima da mesa
inline void urna(Mundo& m, V3 p, double s = 1) { auto t = TB("#D89A5A", 1.5), e = mat("#3A2420", {.rug = .9}), l = LATAO(); m.contorna(m.caixa({.95 * s, .62 * s, .72 * s}, {p.x, p.y, p.z + .36 * s}, t, {.bis = .02, .eixo = 0}), 3.6); m.contorna(m.caixa({1.03 * s, .70 * s, .09 * s}, {p.x, p.y, p.z + .75 * s}, MC(), {.bis = .015, .eixo = 0}), 3.2); m.caixa({.46 * s, .07 * s, .012}, {p.x, p.y, p.z + .798 * s}, e); m.caixa({.16 * s, .03, .18 * s}, {p.x, p.y - .32 * s, p.z + .60 * s}, l, {.bis = .01}); m.letreiro("VOTOS", {p.x, p.y - .33 * s, p.z + .28 * s}, .72 * s, "#FFF0C0", {}, .24 * s); }
inline void mesa_(Mundo& m, double y, double w) { auto t = LAMBRI(); m.contorna(m.caixa({w, .95, .09}, {0, y, .76}, t, {.bis = .02, .eixo = 0}), 3.4); for (int a : {-1, 1}) for (int b : {-1, 1}) m.caixa({.11, .11, .72}, {a * (w / 2 - .14), y + b * .36, .36}, LAMBRI2(), {.bis = .01, .eixo = 2}); }
inline void lugar_D(Mundo& m) { sala(m, true); mesa_(m, .75, 1.7); urna(m, {0, .75, .80}); banco(m, {-4.4, 2.9, 0}); caixote(m, {2.6, -1.4, 0}, {.6, .46, .4}, .2); }
inline void lugar_E(Mundo& m) { sala(m, false); mesa_(m, .45, 2.6); urna(m, {-.92, .55, .80}, .62); lampiao(m, {1.05, .30, .80}, {}, 1.0, 12); }
inline void lugar_F(Mundo& m) { cidade(m, 1, true); palanque(m); canteiro(m, {-3.6, 1.7, 0}, 1.2, 2); canteiro(m, {3.6, 1.7, 0}, 1.2, 5); }
