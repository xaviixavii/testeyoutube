// lugares.hpp : ceu aberto (A, D e H), cabine dos passageiros (B), cabine do piloto (C, E, G e I), Palacio do Planalto (F), pista (J), gabinete (K) e fim de tarde (L).
#pragma once
#include "aviao.hpp"
#include "../../.claude/skills/historias-brasil/biblioteca/bandeira.hpp"
inline const V3 SOL{-.50, .55, -.66}, SOL_POR{.35, -.45, -.42};
inline double giro_H(double q) { double t = (q - (GIRA - 10)) / (NOAR + 8. - (GIRA - 10)); return 2 * PI * bez(limita(t, 0., 1.), {.45, 0, .3, 1}) - .34 * suav((q - T_H - 14) / 22.) * (1 - suav((q - GIRA + 10) / 10.)); }      // volta inteira
inline double giro_A(double q) { return PI * (.05 + .95 * bez(limita((q - 5) / (CABECA + 1.), 0., 1.), {.35, .05, .3, 1})) + .05 * std::sin(q * .16) * suav((q - CABECA) / 8.); }
/// ceu com nuvens que passam: o aviao fica, o mundo corre
inline void ceu_aberto(Mundo& m, int sem, double vel, double rot = 60) {
  m.ceu("ceu4_dia", {.amb = "#8CB0FF", .forca = .80, .rot = rot, .chao = "#DCE8FF"}); m.sol(SOL, 4.6, "#FFF0D0"); Sorte r(uint64_t(sem) + 7);
  for (int i = 0; i < 26; i++) { double y = i < 20 ? r.entre(9, 34) : r.entre(-2.5, -1.5), larg = i < 20 ? r.entre(9, 20) : r.entre(1.5, 2.6), z = i < 20 ? r.entre(-15, 13) : (i % 2 ? r.entre(-4.6, -3.4) : r.entre(3.2, 4.4)), faixa_ = i < 20 ? 50 : 26, x0 = r.entre(0, faixa_); size_t n0 = m.nos.size(); paris::nuvens(m, {{0, 0, 0, larg, i % 3}}); double v = vel; for (size_t k = n0; k < m.nos.size(); k++) m.nos[k]->move = [=](double q) { return lugar({faixa_ / 2 - resto(x0 + q * v, faixa_), y, z}); }; }
}
inline void lugar_A(Mundo& m) { ceu_aberto(m, 1, .55); aviao(m, {.move = [](double q) { return lugar({.10 * std::sin(q * .11), 0, .12 * std::sin(q * .15)}, {giro_A(q), 0, 0}); }, .jeito = [](double) { return 1; }}); }
inline void lugar_D(Mundo& m) { ceu_aberto(m, 5, .30, 150); aviao(m, {.move = [](double q) { return lugar({0, 0, .10 * std::sin(q * .10)}, {.05 * std::sin(q * .07), -.03, 0}); }}); }
inline void lugar_H(Mundo& m) { ceu_aberto(m, 9, .60, 250); aviao(m, {.move = [](double q) { double g = giro_H(q); return lugar({0, 0, .5 * std::sin(g * .5)}, {g, -.10 * std::sin(g * .5), 0}); }, .jeito = [](double q) { return q > GIRA - 8 ? 1 : 0; }}); }
// ------------------------------------------------------------------ cabine dos passageiros
inline void lugar_B(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#A8BCF4", .forca = .60, .chao = "#C8B8B0"}); auto pa = tinta3("#EFE6D6", .6), pl = tinta3("#D8CCB8", .6), cr = mat("#B8543C", {.rug = .95}), az = LONA("#2E62C0", 3, 1.6), azc = LONA("#5A8AE0", 3, 1.6), jn = mat("#A8DCFF", {.emi = 1.1}), lz = mat("#FFF2CC", {.emi = 1.2});
  m.chapa(-1.9, -4, 1.9, 9, 0, cr); m.caixa({3.9, 13, .10}, {0, 2.5, 2.50}, pa); m.caixa({3.9, .1, 2.6}, {0, 8.2, 1.3}, tinta3("#7A94C8", .6)); m.contorna(m.caixa({.8, .12, 1.95}, {0, 8.1, .98}, tinta3("#C8D4EC", .5)), 3); m.letreiro("SAÍDA", {0, 7.95, 2.2}, .7, "#E8322E", {}, .18);
  for (int s : {-1, 1}) { m.caixa({.10, 13, 2.6}, {s * 1.92, 2.5, 1.3}, pa); m.contorna(m.caixa({.62, 13, .42}, {s * 1.58, 2.5, 2.22}, pl, {.bis = .08}), 3); m.caixa({.05, 13, .06}, {s * .62, 2.5, 2.44}, lz); for (double y = -1.6; y < 8; y += 1.0) { m.contorna(m.caixa({.06, .46, .60}, {s * 1.85, y, 1.45}, tinta3("#FFFFFF", .4), {.bis = .1}), 2.6); m.caixa({.08, .34, .48}, {s * 1.84, y, 1.45}, jn, {.bis = .08}); } }
  for (double y : {.35, 1.5, 2.65, 3.8, 4.95, 6.1}) for (double x : {-1.12, -.52, .52, 1.12}) { m.contorna(m.caixa({.54, .16, .82}, {x, y + .34, .98}, az, {.r = {-.10, 0, 0}, .bis = .06}), 3); m.caixa({.34, .06, .22}, {x, y + .22, 1.36}, azc, {.bis = .03}); m.caixa({.54, .52, .16}, {x, y + .05, .55}, az, {.bis = .05}); m.caixa({.44, .40, .46}, {x, y + .05, .24}, tinta3("#5A6484", .5)); }
  for (double y : {-.6, 1.6, 4.}) m.luz({0, y, 1.9}, 13, "#FFEFD0", .3, y < 0);
  // bagagem solta: cai para o teto, porque o mundo virou
  Sorte r(4); static const char* C[] = {"#E8A03A", "#3E9E6A", "#C83E4A", "#7A4AB0"}; for (int i = 0; i < 8; i++) { double x = r.entre(-.45, .45), y = r.entre(.2, 4.5), q0 = T_B + 2 + i * 5; auto v = m.vazio(); double gx = r.entre(-.2, .2), gy = r.entre(-.15, .15); v->move = [=](double q) { double t = max(0., (q - q0) / 30.), z = min(2.33, .35 + 4.6 * t * t); return lugar({x, y, z}, {gx * q * (z < 2.33 ? 1 : 0), gy * q * (z < 2.33 ? 1 : 0), i * 1.}); }; m.contorna(m.caixa({.42, .16, .30}, {}, tinta3(C[i % 4], .5), {.bis = .03, .pai = v}), 3.4); m.caixa({.16, .05, .07}, {0, 0, .18}, PRETO(), {.pai = v}); }
}
// ------------------------------------------------------------------ cabine do piloto
inline double combustivel(double q) { return q < T_G ? .62 : max(.05, .42 - .37 * suav((q - T_G - 6) / double(ACABANDO - T_G - 6))); }
inline double giro_dentro(double q) { return q < T_D ? 180 * (1 - bez(limita((q - (T_C + 4)) / 20., 0., 1.), {.4, 0, .2, 1})) : q > T_H ? 360 * bez(limita((q - (T_I - 6)) / 36., 0., 1.), {.35, 0, .3, 1}) : 0; }   // graus
inline Tinta janela_ceu(int s) { return mdesenho(200, 260, [s](Canvas& c, int q) { c.drawRect(0, 0, 200, 260, F(gl({0, 0}, {0, 260}, {"#4E9CF0", "#BFE4FF"}))); c.save(); c.translate(100, 130); c.rotate(s * giro_dentro(q)); c.drawRect(-400, 60, 400, 500, F("#F4F8FF")); for (int i = 0; i < 7; i++) { double x = resto(i * 90 + s * q * 3., 640) - 320; c.drawPath(el(x, 58, 60, 26 + i * 5 % 20), F("#FFFFFF")); } c.restore(); }, .3); }
inline void lugar_C(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#9CB0F0", .forca = .62, .chao = "#A8A8B8"}); auto pa = tinta3("#A9C4B0", .55), pe = tinta3("#5E7468", .5), es = tinta3("#2E343E", .5, .1), cr = tinta3("#C9D4C4", .5), am = tinta3("#FFC22E", .4), vm = tinta3("#E8402E", .4), br = tinta3("#F4F4EC", .4);
  m.caixa({4, 7, .1}, {0, 1.5, -.05}, mat("#5A5048", {.rug = .9}));
  // parede do fundo com a porta aberta para o corredor
  m.contorna(m.caixa({2.0, .12, 2.7}, {-.90, 2.0, 1.35}, pa), 3); m.contorna(m.caixa({.65, .12, 2.7}, {1.45, 2.0, 1.35}, pa), 3); m.caixa({1.0, .12, .55}, {.62, 2.0, 2.45}, pa); for (int s : {-1, 1}) m.contorna(m.caixa({.09, .2, 2.2}, {.62 + s * .52, 1.96, 1.1}, cr), 3); m.contorna(m.caixa({1.13, .2, .09}, {.62, 1.96, 2.2}, cr), 3);
  auto pt = m.vazio(); pt->move = [](double q) { double k = q < T_D ? 0 : q < INVADE - 8 ? 0 : 1; if (q > T_D && q < T_F) k = bez(limita((q - (INVADE - 8)) / 7., 0., 1.), {.2, .5, .3, 1}); return lugar({.12, 2.08, 0}, {0, 0, 1.9 * k}); }; m.contorna(m.caixa({.98, .06, 2.14}, {.49, 0, 1.08}, tinta3("#C8B48A", .5), {.pai = pt}), 3); m.cil(.04, .10, {.86, -.06, 1.05}, am, {.r = {PI / 2, 0, 0}, .pai = pt});
  m.caixa({2.6, .1, 2.8}, {.62, 5.6, 1.4}, tinta3("#E8C890", .6)); for (int s : {-1, 1}) { m.caixa({.1, 3.6, 2.8}, {.62 + s * 1.2, 3.9, 1.4}, tinta3("#EFE6D6", .6)); for (double y : {2.8, 3.8, 4.8}) m.caixa({.5, .2, 1.2}, {.62 + s * .85, y, .6}, LONA("#2E62C0", 3, 1.6), {.bis = .05}); } m.luz({.62, 3.6, 2.4}, 45, "#FFE2A8", .3);
  // paredes, teto e janelas dos lados
  for (int s : {-1, 1}) { m.contorna(m.caixa({.12, 3.4, 1.05}, {s * 1.68, .3, .52}, pa), 3); m.contorna(m.caixa({.12, 3.4, .5}, {s * 1.68, .3, 2.45}, pa), 3); for (double y : {-1.35, .55, 1.95}) m.contorna(m.caixa({.16, .14, 1.4}, {s * 1.66, y, 1.6}, pe), 3); m.tela({s * 1.76, .3, 1.62}, 3.4, 1.3, janela_ceu(s), {.r = {0, 0, -s * PI / 2}}); }
  m.caixa({3.5, 3.4, .12}, {0, .3, 2.72}, pa); m.contorna(m.caixa({1.9, 1.5, .16}, {-.1, .9, 2.60}, es, {.r = {.16, 0, 0}, .bis = .04}), 3); vector<pair<V3, V3>> bt, bt2; Sorte r(3); for (int i = 0; i < 9; i++) for (int j = 0; j < 4; j++) (r.um() < .3 ? bt2 : bt).push_back({{.07, .07, .08}, {-.9 + i * .2, .35 + j * .3, 2.47 + j * .048}}); m.juntas(bt, br); m.juntas(bt2, vm);
  // mostrador de combustivel, grande, no fundo
  m.contorna(m.cil(.44, .12, {-1.02, 1.90, 2.02}, es, {.r = {PI / 2, 0, 0}, .n = 48}), 4); m.tela({-1.02, 1.82, 2.02}, .80, .80, mdesenho(320, 320, [](Canvas& c, int q) { double k = combustivel(q); c.drawRect(0, 0, 320, 320, F("#2E343E")); c.drawPath(el(160, 160, 152, 152), F("#FFF8E4")); for (int i = 0; i <= 10; i++) { double a = rad(-210 + 24 * i); c.drawLine(160 + 122 * std::cos(a), 160 + 122 * std::sin(a), 160 + 146 * std::cos(a), 160 + 146 * std::sin(a), S(i % 5 ? 6 : 12, i < 3 ? "#E8322E" : "#2E2028")); } letra(c, "COMBUSTÍVEL", 160, 226, 34, "#2E2028", 210, 0); letra(c, "0", 74, 196, 40, "#E8322E", 0, 0); double a = rad(-210 + 240 * k + 1.5 * std::sin(q * 1.3)); c.drawLine(160, 160, 160 + 118 * std::cos(a), 160 + 118 * std::sin(a), S(14, "#E8322E")); c.drawPath(el(160, 160, 18, 18), F("#2E2028")); }, .4));
  auto al = m.caixa({.22, .10, .12}, {-.34, 1.92, 2.36}, mat("#FF3A2A", {.emi = 2.4}), {.bis = .03}); al->vis = [](double q) { return q > SOQUE && q < T_H && int(q / 6) % 2 == 0; };
  // painel, manche e cadeiras
  m.contorna(m.caixa({3.3, .7, .22}, {0, -.62, .66}, es, {.r = {.12, 0, 0}, .bis = .09}), 4); m.caixa({3.3, .5, .62}, {0, -.55, .28}, pe); for (int i = 0; i < 9; i++) m.caixa({.10, .06, .07}, {-1.4 + i * .35, -.97, .64}, i % 3 ? am : vm, {.bis = .02});
  for (double x : {-.42}) { m.contorna(m.caixa({.82, .18, 1.05}, {x, 1.02, 1.05}, LONA("#8A4A34", 3, 1.6), {.bis = .08}), 3.4); m.caixa({.78, .6, .16}, {x, .72, .56}, LONA("#8A4A34", 3, 1.6), {.bis = .06}); m.caixa({.4, .4, .5}, {x, .72, .25}, es); }
  auto mc = m.vazio({-.42, .02, .92}); m.cil(.035, .5, {0, .05, -.22}, es, {.pai = mc}); m.contorna(m.tubo({{-.30, 0, .20}, {-.28, 0, .02}, {-.10, 0, -.02}, {.10, 0, -.02}, {.28, 0, .02}, {.30, 0, .20}}, .045, PRETO(), {.pai = mc}), 3); mc->move = [](double q) { return lugar({-.42, .02, .92}, {0, rad(q < T_D || q > T_H ? 45. : 5 * std::sin(q * .2)) * (q < T_D || q > T_H ? (q < T_D ? 1 - suav((q - T_C - 6) / 16.) : suav((q - T_I + 8) / 8.) * (1 - suav((q - T_J + 22) / 10.))) : 1), 0}); };
  m.luz({-.6, -1.7, 2.2}, 105, "#FFF0D8", .35, true); m.luz({1.2, -.6, 2.0}, 50, "#CFE6FF", .3);
}
// ------------------------------------------------------------------ Palacio do Planalto
inline void lugar_F(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8CA8F4", .forca = .75, .rot = 210, .chao = "#8AB070"}); m.sol({-.55, .45, -.70}, 4.6, "#FFEFD0"); m.chapa(-200, -60, 200, 300, 0, chao4({"#5E9A3C", "#6EAA44", "#84BE52", "#A2D06C"}, {.nevoa = {"#C8DCE8", 60, 400, .7}})); m.chapa(-5, -60, 5, 14, .012, mtex("paver", {.45, .45}, {.alt = "paver", .fb = .3, .rug = .9, .tinta = "#D8CDBE", .mul = 1.0}));
  auto br = tinta3("#FBFAF6", .45), vi = mat("#3E6E9E", {.rug = .12, .emi = .12, .esp = 1}), ci = tinta3("#D4D0CC", .7); double Y = 15;
  m.contorna(m.caixa({30, 13, .45}, {0, Y + 6, 1.5}, br), 4); m.contorna(m.caixa({32, 15, .55}, {0, Y + 6, 7.0}, br), 4); m.caixa({24, 9, 5.2}, {0, Y + 7, 4.2}, vi); for (int i = 0; i < 17; i++) m.caixa({.10, .1, 5.2}, {-12 + i * 1.5, Y + 2.45, 4.2}, br); m.caixa({24, .1, .12}, {0, Y + 2.44, 4.3}, br); m.caixa({28, 11, 1.3}, {0, Y + 6.4, .65}, ci);
  // colunas finas em curva, de perfil para a rua
  vector<V2> P; for (int i = 0; i <= 14; i++) { double t = i / 14.; P.push_back({-.12 - 1.9 * std::pow(std::fabs(t - .28) / .72, 1.6) * (t > .28 ? .55 : .5), 7.0 * t}); } P.push_back({.9, 7.0}); for (int i = 14; i >= 0; i--) { double t = i / 14.; P.push_back({.10 + .8 * std::pow(std::fabs(t - .28) / .72, 1.6), 7.0 * t}); } for (int i = 0; i < 9; i++) m.contorna(m.prisma(P, .26, {-13.2 + i * 3.3, Y - .3, 0}, br, {.r = {0, 0, PI / 2}}), 3.4);
  auto rp = laje(m, nullptr, {V3(-2.2, 4.5, .05), V3(2.2, 4.5, .05), V3(2.2, Y, 1.7), V3(-2.2, Y, 1.7)}, {0, 0, .24}, br); (void)rp;
  for (int s : {-1, 1}) { m.contorna(m.cil(.06, 6.4, {s * 4.1, 6.5, 3.2}, ACO()), 2.6); } bandeira(m, {-4.1 + 1.35, 6.45, 5.3}, 2.4); int i = 0; for (V3 k : {V3(-8, 9, 0), V3(8.5, 8, 0), V3(-13, 12, 0), V3(14, 13, 0)}) arv(m, k, 1.2, i++); canteiro(m, {-2.4, .8, 0}, 1.3, 2, {"#FFC62E", "#FFFFFF", "#2E8A4E"}); canteiro(m, {2.5, .9, 0}, 1.3, 5, {"#FFC62E", "#FFFFFF", "#2E8A4E"});
  aviao(m, {.move = [](double q) { double t = limita((q - T_F + 9) / double(T_G - T_F + 18), 0., 1.); V3 a(4.5, 40, 25), b(1.1, 8, 7.2); V3 p = a + (b - a) * bez(t, {.2, .35, .8, .85}); return lugar(p, V3(0, 0, -PI / 2)) * lugar({}, {.10 * std::sin(q * .2), .16, 0}); }, .jeito = [](double) { return 1; }});
}
// ------------------------------------------------------------------ pista de Goiania
inline double x_pouso(double q) { return -15 + 15.5 * (1 - std::pow(1 - limita((q - T_J + 9) / double(VIVOS - T_J + 9), 0., 1.), 2.2)); }
inline double z_pouso(double q) { return 1.97 + max(0., (POUSA - q) * .10); }
inline void pista(Mundo& m, bool tarde) {
  m.ceu(tarde ? "ceu4_por" : "ceu4_dia", {.amb = tarde ? "#8A6AD0" : "#8CA8F4", .forca = tarde ? .85 : .75, .rot = tarde ? 0. : 20., .chao = "#B0A0A8"}); m.sol(tarde ? SOL_POR : SOL, tarde ? 3.4 : 4.5, tarde ? "#FFB878" : "#FFEBC8"); m.chapa(-200, -100, 200, 300, 0, chao4({"#8A7A3C", "#9A8A44", "#84A052", "#B8B06C"}, {.nevoa = {tarde ? "#FFB890" : "#C8DCE8", 50, 420, .7}})); m.chapa(-200, -6.5, 200, 5.5, .012, mat(tarde ? "#6A5A6E" : "#5E626E", {.rug = .95}));
  auto br = mat("#F4F2EA", {.rug = .8}), am = mat("#FFC62E", {.rug = .8}); for (int i = -14; i < 15; i++) m.caixa({2.4, .28, .02}, {i * 5., -1.6, .02}, br); for (double y : {-6.0, 5.0}) m.caixa({300, .16, .02}, {0, y, .02}, am); for (int i = -12; i < 13; i++) for (double y : {-6.7, 5.7}) m.cil(.09, .22, {i * 3., y, .11}, mat("#BFE8FF", {.emi = 1.2}));
  serra(m, tarde ? "#9A6A9A" : "#7E9CC0", 300, 18, 0, 360, 4);
}
inline void lugar_J(Mundo& m) {
  pista(m, false); auto pa = tinta3("#F0E0C0", .6), vi = mat("#4E86B8", {.rug = .12, .emi = .15, .esp = 1}), az = tinta3("#2E62C0", .5); m.contorna(m.caixa({26, 6, 4.4}, {1, 17, 2.2}, pa), 4); m.contorna(m.caixa({28, 7.4, .5}, {1, 16.6, 4.6}, az), 4); for (int i = 0; i < 12; i++) m.caixa({1.6, .1, 2.0}, {-10.6 + i * 2.1, 13.96, 1.9}, vi); m.letreiro("GOIÂNIA", {1, 12.8, 6.1}, 11, "#FFC62E", {}, 2.0, .16); m.contorna(m.cil(.9, 9, {-15, 19, 4.5}, pa, {.r2 = .7}), 4); m.contorna(m.cil(1.3, 1.7, {-15, 19, 9.6}, vi, {.r2 = 1.8}), 4); m.contorna(m.cil(1.9, .3, {-15, 19, 10.6}, az), 4);
  aviao(m, {.move = [](double q) { return lugar({x_pouso(q), 1.2, z_pouso(q)}, {0, -.09 * limita((POUSA + 8 - q) / 14., 0., 1.), 0}); }, .jeito = [](double q) { return q < POUSA + 6 ? 1 : 2; }, .rodas = true});
}
// ------------------------------------------------------------------ gabinete e homenagem
/// quepe de comandante em 3D
inline No* quepe3(Mundo& m, V3 p, double s = 1, V3 r = {}) { No* v = no_joia(m, p, r, s); auto az = tinta3("#24407E", .6), pr = PRETO(), ou = LATAO(); m.torno({{.001, .0}, {.24, 0}, {.245, .10}, {.33, .20}, {.325, .235}, {.18, .262}, {.001, .268}}, {}, az, {.pai = v, .contorno = 4}); m.torno({{.246, .015}, {.254, .02}, {.256, .085}, {.248, .09}}, {}, ou, {.pai = v}); m.contorna(m.cil(.20, .025, {0, -.17, .012}, pr, {.r = {.28, 0, 0}, .pai = v}), 3); m.contorna(m.cil(.055, .03, {0, -.275, .145}, ou, {.r = {PI / 2 - .3, 0, 0}, .pai = v}), 2.6); return v; }
inline void lugar_K(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#A6B4F0", .forca = .55, .chao = "#B09A90"}); galeria(m, 14, 4, 5.6, false, "damasco_cl"); m.luz({-2.6, -2.2, 4.2}, 120, "#FFE0A8", .35, true); m.luz({3.0, -3, 3.2}, 80, "#FFE8C8", .4); bandeira(m, {.55, 3.88, 3.55}, 2.5);
  auto t = LAMBRI(); m.contorna(m.caixa({2.5, .95, .10}, {.6, 1.0, .86}, t, {.bis = .02, .eixo = 0}), 3.4); m.contorna(m.caixa({2.3, .75, .80}, {.6, 1.05, .41}, LAMBRI2(), {.bis = .01, .eixo = 0}), 3); lampiao(m, {1.55, .95, .91}, {}, .8, 10);
  // a cadeira vazia, com o quepe
  auto vd = mat("#B03040", {.rug = .8}); m.contorna(m.caixa({.72, .12, .95}, {-1.35, .62, 1.0}, vd, {.bis = .05}), 3.4); m.contorna(m.caixa({.72, .66, .14}, {-1.35, .25, .55}, vd, {.bis = .05}), 3.4); for (int a : {-1, 1}) for (int b : {-1, 1}) m.caixa({.07, .07, .5}, {-1.35 + a * .29, .25 + b * .26, .25}, OURO()); quepe3(m, {-1.35, .22, .63}, 1.1, {0, 0, .15});
}
inline double q_voo(double q) { return (q - T_L + 9) / double(NQ - T_L + 9); }
inline void lugar_L(Mundo& m) {
  pista(m, true); auto pd = mtex("marmore", {.6, .6}, {.rug = .4, .esp = .4, .tinta = "#F4E4D8", .mul = 1.1}); m.contorna(m.caixa({1.15, .85, .16}, {.35, 0, .08}, pd, {.bis = .02}), 3.4); m.contorna(m.caixa({.85, .62, .82}, {.35, 0, .55}, pd, {.bis = .02}), 3.4); m.contorna(m.caixa({1.0, .75, .10}, {.35, 0, 1.0}, pd, {.bis = .02}), 3.4); m.letreiro("CMTE. MURILO", {.35, -.33, .74}, .74, "#6A3418", {}, .12, .012); quepe3(m, {.35, 0, 1.05}, 1.35, {0, 0, .1}); flor(m, {.0, -.40, .16}, 1.3, "#FFC62E", 2); flor(m, {.72, -.42, .16}, 1.2, "#FFFFFF", 5);
  aviao(m, {.move = [](double q) { double t = q_voo(q); return lugar({-20 + 27 * t, 17 - 4 * t, 6.2 + 3.5 * t}, {.25 + PI * .42 * suav((t - .62) / .38), -.16, 0}); }, .jeito = [](double) { return 2; }});
}
