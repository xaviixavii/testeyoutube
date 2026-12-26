// personagens.hpp : quem danca e o que faz, uma funcao por cena.
#pragma once
#include "lugares.hpp"
inline const vector<string> POVO{"m_azul", "m_verde", "h_marrom", "m_roxa", "h_verde", "h_azul", "m_rosa", "h_velho", "xale", "h_ocre", "m_creme", "h_cinza"};
/// passos de danca sem parar: um golpe a cada B quadros, cada pessoa com o seu jeito
inline void danca(Gestos& g, double q0, double q1, int sem, double B = 7.5, double forca = 1, double r0 = 0, bool roda = false) {
  Sorte r(uint64_t(sem) * 7 + 3); int est = sem % 4, i = sem % 2; double rr = r0; if (g.empty()) g[q0 - 30] = G().r(r0);
  for (double q = q0; q < q1; q += B, i++) { double s = i % 2 ? 1 : -1, f = forca, a = r.entre(-.08, .08); G k; if (est == 0) k = i % 2 ? G().E(.72, .10, .95 + a).D(.78, .15, -.20 + a) : G().E(.72, .15, -.20 + a).D(.72, .10, .95 + a); else if (est == 1) k = G().E(.80 + a, .05, i % 2 ? .95 : .35).D(.80 - a, .05, i % 2 ? .35 : .95); else if (est == 2) k = i % 2 ? G().E(.90, .1, .15).D(.45, .4, .85) : G().E(.45, .4, .85).D(.90, .1, .15); else k = G().E(.85, .10, i % 2 ? .45 : -.25).D(.85, .10, i % 2 ? -.25 : .45);
    k.inc(s * 11 * f).cab(-s * 13 * f).to(s * 8 * f).ag(.20 * f).ramp(B * .62); if (s > 0) k.pD(.46 * f, -.34 * f).pE(-.12, 0); else k.pE(-.46 * f, -.34 * f).pD(.12, 0); if (roda && i % 6 == 0) { rr += 360; k.r(rr); } g[q] = k; g[q + B * .42] = G().pula(.17 * f).ag(-.06).ramp(B * .4); g[q + B * .80] = G().pula(0).ramp(B * .3); }
}
inline Gestos dancando(double q0, double q1, int sem, double B = 7.5, double f = 1, double r0 = 0, bool roda = false) { Gestos g; danca(g, q0, q1, sem, B, f, r0, roda); return g; }
/// pinta os sapatos de outra cor, por cima dos do motor
inline NaMao calca(const string& cor, double q0 = -1e9) { return [=](Canvas& c, const EmCena& e) { if (e.q < q0) return; for (auto& g : e.d.pernas) { V3 f = g.R.b; double la = ponto(f, e.m.c.R.a); sapato(c, e.L(g.b - V3(0, 0, .07)), (la < 0 ? -1 : 1) * limita(std::fabs(la) * 1.15, .45, 1.), graus(std::asin(limita(-f.z, -1., 1.))), 1.18, cor); } }; }
inline const Cara PAV = Cara("medo").b("grito").pu(.024);
inline Op troffea() { return Op().U(.62).Lp(1.10).sem(2).f(3.2).anda(false).olhar({{-99, nullptr}}); }
inline vector<CaraEm> pavor(int q0, int q1) { vector<CaraEm> c; const Cara L[] = {PAV, "susto", PAV, "medo"}; int i = 0; for (int q = q0; q < q1; q += 38) c.push_back({q, L[i++ % 4]}); return c; }
inline vector<Ator> multidao(const Clipe& C, const vector<V3>& P, double q0, double q1, int sem, double U = .60, double apaga = .12, double perto = 2.6, function<double(V3, int)> chega = nullptr) {
  vector<Ator> A; int i = 0; for (V3 p : P) { i++; if (tapa(C, p, q0, q1, 1.6, perto)) continue; double ini = chega ? chega(p, i) : q0; vector<CaraEm> ca; static const Cara L[] = {"medo", "susto", "cansado", PAV, "confuso", PAV}; for (int k = 0; k < 3; k++) ca.push_back({q0 + k * 40 + (k ? i * 7 % 23 : 0), L[(i + k * 2) % 6]}); double lado = p.x < 0 ? -1 : 1;
    Caminho cam = ini > q0 ? Caminho({{ini - 26, p + V3(lado * 4.6, 1.2, 0)}, {ini, p}}) : Caminho(p); A.emplace_back(POVO[size_t(i * 5 + sem) % POVO.size()], cam, dancando(ini, q1 + 9, i * 3 + sem, 7.5, 1, 14 * std::sin(i * 2.3), i % 5 == 2), ca, q0, q1, Op().U(U).sem(i * 3 + sem).olhar({{q0, nullptr}}).apaga(apaga)); }
  return A;
}
/// lugares espalhados sem ficar em fila
inline vector<V3> espalha(double x0, double x1, double y0, double y1, double dx, double dy, int sem) { Sorte r(uint64_t(sem) + 9); vector<V3> P; int j = 0; for (double y = y0; y <= y1; y += dy, j++) for (double x = x0 + (j % 2) * dx / 2; x <= x1; x += dx) P.push_back({x + r.entre(-.24, .24) * dx, y + r.entre(-.25, .25) * dy, 0}); return P; }
// ------------------------------------------------------------------ A: o gancho
inline void cena_A(Quadro& Q, int q) {
  static const Ator t("trof", [](double x) { return V3(.22 * std::sin(x * .10), .10 * std::sin(x * .07), 0); }, dancando(-8, T_B + 9, 1, 7.5, 1.15), {{-9, PAV}, {24, "susto"}, {46, "medo"}, {PARAR, PAV}}, -9, T_B + 9, troffea());
  static const auto V = [&] { vector<Ator> A; int i = 0; for (V3 p : {V3(-2.5, 3.0, 0), V3(1.75, 3.4, 0), V3(2.7, 3.9, 0), V3(-1.5, 4.6, 0)}) { A.emplace_back(POVO[size_t(i * 3 + 1) % 12], Caminho(p), Gestos{{-9, G().r(p.x < 0 ? 30 : -30)}, {30 + i * 9, G().E(.3, .5, .15).D(.3, .5, .15).inc(i % 2 ? 6 : -6)}}, vector<CaraEm>{{-9, "confuso"}, {30 + i * 9, "susto"}}, -9, T_B + 9, Op().U(.60).sem(i * 5).olhar({{-9, V3(0, 0, 1.5)}}).apaga(.2)); i++; } return A; }();
  pinta(Q, q, V, t); titulo(Q, q, -30, 40, "HISTÓRIA REAL", V2{540, 330}, 140, "#FFFFFF"); titulo(Q, q, PARAR - 20, T_B - 2, "NÃO PARA!", V2{540, 330}, 185, "#FF4A3E");
}
// ------------------------------------------------------------------ B: comer, dormir, pes
inline void pao(Canvas& c, const EmCena& e) { V2 a = e.D; c.save(); c.translate(a.x, a.y - .05); cheio(c, el(0, .04, .30, .07), F("#C8CCD8"), .03); cheio(c, el(-.03, -.06, .20, .11), F(gl({0, -.16}, {0, .05}, {"#F0B860", "#B8703A"})), .03); for (double x : {-.12, -.03, .06}) c.drawLine(x, -.12, x + .04, -.04, S(.02, "#8A4E28")); c.restore(); }
inline void cena_B(Quadro& Q, int q) {
  static const Ator t("trof", V3(0, 0, 0), dancando(T_B - 9, T_C + 9, 0, 7.5, 1.05), {{T_B - 9, "medo"}, {DORMIR - 4, Cara("cansado").b("onda")}, {DORMIR + 20, "medo"}, {SANGUE - 18, PAV}}, T_B - 9, T_C + 9, troffea().frente(calca("#B02838", DORMIR)));
  static const Ator m("h_marido", {{T_B - 9, {1.35, .55, 0}}, {DORMIR - 8, {1.15, .45, 0}}, {DORMIR + 20, {1.65, .9, 0}}}, {{T_B - 9, G().D(.42, .55, .05).E(-.42, .9).r(-35)}, {T_B + 8, G().E(.30, .55, .30).fr(8)}, {DORMIR + 4, G().E(.45, .3, .55).D(.40, .5, -.15).fr(0).cab(8)}}, {{T_B - 9, "triste"}, {T_B + 10, "fala"}, {DORMIR + 4, "medo"}}, T_B - 9, T_C + 9, Op().U(.62).sem(4).frente(pao).olhar({{T_B - 9, V3(0, 0, 1.6)}}));
  pinta(Q, q, t, m);
}
// ------------------------------------------------------------------ C: Estrasburgo, 1518
inline void cena_C(Quadro& Q, int q) {
  static const Ator t("trof", V3(0, 0, 0), dancando(T_C - 9, T_D + 9, 0, 7.5, 1.1), pavor(T_C - 9, T_D + 9), T_C - 9, T_D + 9, troffea()); static const auto V = [&] { vector<Ator> A; int i = 0; for (V3 p : {V3(-2.4, 1.6, 0), V3(2.2, 1.5, 0), V3(-1.4, 2.8, 0), V3(1.3, 3.0, 0), V3(-3.3, .2, 0)}) { A.emplace_back(POVO[size_t(i * 2 + 1) % 12], Caminho(p), Gestos{{T_C - 9, G().r(p.x < 0 ? 60 : -60)}, {T_C + 20 + i * 6, G().D(.55, .5, .2)}}, vector<CaraEm>{{T_C - 9, i % 2 ? "confuso" : "duvida"}}, T_C - 9, T_D + 9, Op().U(.60).sem(i * 5).olhar({{T_C - 9, V3(0, 0, 1.5)}})); i++; } return A; }();
  pinta(Q, q, V, t); titulo(Q, q, ANO, T_D - 2, "1518", V2{540, 380}, 270);
}
// ------------------------------------------------------------------ D: sem musica, sem festa, sem alegria
inline void alaude(Canvas& c, V2 E, V2 D) { V2 u = (E - D) * (1 / (tam(E - D) + 1e-6)); c.save(); c.translate(D.x, D.y); c.rotate(graus(std::atan2(u.y, u.x))); cheio(c, ret(.10, -.045, .98, .045, .02), F("#5A3424"), .03); cheio(c, pol({{.92, -.05}, {1.14, .10}, {1.08, .17}, {.90, .05}}), F("#5A3424"), .03); cheio(c, el(-.12, 0, .36, .27), F(gl({-.4, -.2}, {.2, .2}, {"#F0B060", "#B06A34"})), .034); cheio(c, el(-.02, 0, .085, .085), F("#3A2028"), .02); for (double y : {-.02, .005, .03}) c.drawLine(-.34, y, .95, y * .8, S(.008, "#FFF0D0")); c.restore(); }
inline void cena_D(Quadro& Q, int q) {
  static const Ator t("trof", V3(0, 0, 0), dancando(T_D - 9, T_E + 9, 2, 7.5, .9), {{T_D - 9, "medo"}, {FESTA, "confuso"}, {ROSTO - 6, Cara("susto").b("linha").pu(.018)}}, T_D - 9, T_E + 9, troffea().pisca(false)); static const auto V = [&] { vector<Ator> A; int i = 0; for (V3 p : {V3(-1.35, 1.5, 0), V3(1.40, 1.6, 0), V3(-2.3, 2.4, 0), V3(2.2, 2.6, 0), V3(-.75, 2.9, 0), V3(.8, 3.1, 0)}) { A.emplace_back(POVO[size_t(i * 5 + 2) % 12], Caminho(p), Gestos{{T_D - 9, G().r(p.x < 0 ? 25 : -25)}, {FESTA - 6 + i * 4, G().E(.28, .5, .20).D(.28, .5, .20).inc(i % 2 ? 5 : -5)}, {ROSTO + 4, G().fr(-6)}}, vector<CaraEm>{{T_D - 9, i % 2 ? "duvida" : "confuso"}, {FESTA + i * 3, "medo"}}, T_D - 9, T_E + 9, Op().U(.60).sem(i * 5).olhar({{T_D - 9, V3(0, 0, 1.6)}}).apaga(.15)); i++; } return A; }();
  pinta(Q, q, V, t); auto nao = [&](int a, int b, double x, const function<void(Canvas&)>& ds) { if (q < a || q >= b) return; double k = salta(q - a) * (q > b - 5 ? (b - q) / 5. : 1); Q.pinta([&](Canvas& c) { c.save(); c.translate(x, 400); c.scale(k * 250); ds(c); c.drawPath(el(0, 0, .60, .60), S(.13, TR)); c.drawPath(el(0, 0, .60, .60), S(.09, "#E8322E")); c.drawLine(-.42, -.42, .42, .42, S(.13, TR)); c.drawLine(-.42, -.42, .42, .42, S(.09, "#E8322E")); c.restore(); }); };
  nao(T_D + 4, ROSTO - 6, 330, [](Canvas& c) { cheio(c, el(-.16, .24, .15, .11), F("#FFFFFF"), .03); cheio(c, el(.24, .16, .15, .11), F("#FFFFFF"), .03); c.drawLine(-.03, .22, -.03, -.32, S(.07, "#FFFFFF")); c.drawLine(.37, .14, .37, -.40, S(.07, "#FFFFFF")); c.drawLine(-.05, -.30, .39, -.38, S(.13, "#FFFFFF")); });
  nao(FESTA - 4, ROSTO - 2, 750, [](Canvas& c) { cheio(c, pol({{-.30, .38}, {.16, .20}, {-.12, -.10}}), F("#FFD23E"), .03); static const char* C[] = {"#E8328A", "#3EB86A", "#2E8AE0", "#FFFFFF", "#FF8A3A"}; for (int i = 0; i < 9; i++) { double a = -1.45 + i * .22, r = .28 + .10 * (i % 3); cheio(c, el(.04 + r * std::cos(a), .0 + r * std::sin(a), .045, .045), F(C[i % 5]), .014); } });
}
// ------------------------------------------------------------------ E: trinta
inline double conta(double q, double a, double b, double x0, double x1) { return x0 + (x1 - x0) * bez(limita((q - a) / (b - a), 0., 1.), {.3, 0, .5, 1}); }
inline void cena_E(Quadro& Q, int q) {
  static const Ator t("trof", V3(0, -.3, 0), dancando(T_E - 9, T_F + 9, 0, 7.5, 1.1), pavor(T_E - 9, T_F + 9), T_E - 9, T_F + 9, troffea()); static const auto M = multidao(*Q.P, espalha(-4.6, 4.6, 1.0, 8.6, 1.55, 1.45, 3), T_E - 9, T_F + 9, 4, .60, .08, 2.4, [](V3 p, int i) { return T_E + 2 + p.y * 4.5 + i * 11 % 17; });
  pinta(Q, q, M, t); titulo(Q, q, T_E + 4, T_F - 1, fmt("%d", int(conta(q, T_E + 6, TRINTA + 4, 1, 34))), V2{540, 340}, 260, q > TRINTA + 4 ? "#FFD23E" : "#FFFFFF");
}
// ------------------------------------------------------------------ F: quatrocentas
inline void cena_F(Quadro& Q, int q) {
  static const auto M = multidao(*Q.P, espalha(-7.6, 7.6, -4.4, 18, 1.28, 1.25, 8), T_F - 9, T_G + 9, 2, .60, .06, 2.2); static const Ator t("trof", V3(0, -5.3, 0), dancando(T_F - 9, T_G + 9, 0, 7.5, 1.1), pavor(T_F - 9, T_G + 9), T_F - 9, T_G + 9, troffea());
  pinta(Q, q, M, t); titulo(Q, q, T_F + 2, T_G - 1, fmt("%d", int(conta(q, T_F + 3, QUATRO + 10, 34, 400))), V2{540, 340}, 290, q > QUATRO + 10 ? "#FF4A3E" : "#FFFFFF");
}
// ------------------------------------------------------------------ G: cai, levanta e volta
inline void cena_G(Quadro& Q, int q) {
  static const Ator h = [] { Gestos g = dancando(T_G - 9, DESMAIA - 1, 0, 7.5, 1); g[DESMAIA] = G().E(.75, .2, -.3).D(.75, .2, -.3).ag(1).inc(70).cab(30).fr(30).pula(0).pE(-.30, 0).pD(.34, 0).ramp(7); g[DESMAIA + 9] = G().E(.70, .4, -.85).D(.55, .5, -.95).inc(98).cab(24).fr(40).ramp(5); g[LEVANTA] = G().inc(-10).cab(-10).ag(.45).fr(16).E(.4, .3, -.5).D(.8, .1, .5).ramp(7); danca(g, VOLTA - 6, T_H + 9, 0, 7.5, 1.2); return Ator("h_verde", V3(-.12, 0, 0), g, {{T_G - 9, "cansado"}, {DESMAIA, Cara("susto").o("xis").b("onda")}, {LEVANTA, "susto"}, {VOLTA - 4, PAV}}, T_G - 9, T_H + 9, Op().U(.64).sem(3).pisca(false)); }();
  static const auto M = multidao(*Q.P, espalha(-3.9, 3.9, 1.7, 8.5, 1.35, 1.5, 6), T_G - 9, T_H + 9, 7, .60, .14, 2.4);
  pinta(Q, q, M, h); if (q >= DESMAIA + 8 && q < LEVANTA + 6) { V2 k = Q.proj(q, V3(.55, 0, 1.15)).p; for (int i = 0; i < 4; i++) { double a = q * .22 + i * PI / 2; Q.estrela(k.x + 150 * std::cos(a), k.y + 38 * std::sin(a), 62, "#FFD23E", .9, q * 6); } } poeira(Q, q, V3(.4, 0, .05), .9, DESMAIA + 6, 8, Po().cor({"#8A7AB0", "#B8A8D0", "#E0D4F0"})); titulo(Q, q, VOLTA - 2, T_H - 1, "DE NOVO!", V2{540, 330}, 190, "#FF4A3E");
}
// ------------------------------------------------------------------ H e I: os medicos
inline void cena_H(Quadro& Q, int q) {
  static const Ator a("medico1", V3(-.72, .85, 0), {{T_H - 9, G().E(-.34, .5, -.2).D(.34, .55, -.05)}, {T_H + 16, G().D(.55, .5, .28).inc(4)}, {QUENTE - 22, G().D(.62, .6, .02).inc(-4).cab(6)}, {QUENTE - 2, G().E(-.60, .2, .62).D(.60, .5, .10).inc(3).fr(6)}, {T_I + 14, G().E(.40, .5, -.2).D(.52, .5, .75).cab(-6)}, {MAIS - 4, G().E(.80, .1, .85).D(.80, .1, .85).pula(.10).ramp(4)}, {MAIS + 5, G().pula(0).ag(.1).inc(8)}, {MAIS + 13, G().ag(0).inc(-8)}}, {{T_H - 9, "foco"}, {T_H + 14, "ordem"}, {QUENTE + 14, "orgulho"}, {T_I + 8, "esperto"}, {T_I + 26, "fala"}, {MAIS - 6, "uau"}}, T_H - 9, T_J + 9, Op().U(.62).sem(3).fala(T_H, T_J).olhar({{T_H - 9, nullptr}}));
  static const Ator b("medico2", V3(.78, .95, 0), {{T_H - 9, G().E(.36, .45, -.25).D(.36, .5, .25).cab(5)}, {QUENTE - 6, G().E(.45, .5, .1).inc(6).cab(-6)}, {T_I + 20, G().D(.30, .5, .55).inc(-4)}, {MAIS, G().E(.62, .3, .60).D(.62, .3, .60).inc(-9)}}, {{T_H - 9, "duvida"}, {QUENTE, "susto"}, {T_I + 6, "duvida"}, {MAIS + 3, "susto"}}, T_H - 9, T_J + 9, Op().U(.62).sem(6).olhar({{T_H - 9, nullptr}, {T_I, V3(-.6, .8, 1.7)}}));
  pinta(Q, q, a, b);
}
inline void cena_H1(Quadro& Q, int q) { cena_H(Q, q); titulo(Q, q, QUENTE - 4, T_I - 2, "SANGUE QUENTE", V2{540, 330}, 165, "#FF4A3E"); }
inline void cena_I(Quadro& Q, int q) { cena_H(Q, q); titulo(Q, q, MAIS - 6, T_J - 1, "DANÇAR MAIS!", V2{540, 330}, 170); }
// ------------------------------------------------------------------ J e K: a banda
inline NaMao toca_alaude() { return [](Canvas& c, const EmCena& e) { alaude(c, e.E, e.D + V2{.10, .02}); }; }
inline void tambor(Canvas& c, const EmCena& e) { c.save(); c.translate(0, 1.10); cheio(c, ret(-.36, -.10, .36, .34, .05), F(gl({-.36, 0}, {.36, 0}, {"#F05A50", "#B8303A", "#7A1824"})), .034); for (double x : {-.24, -.08, .08, .24}) c.drawLine(x, -.06, x + .08, .32, S(.018, "#FFE0A0")); cheio(c, el(0, -.10, .37, .10), F("#FFF4DC"), .034); c.restore(); for (V2 h : {e.E, e.D}) { V2 p{h.x * .35, 1.00}; double L = tam(p - h); V2 d = (p - h) * (min(L, .52) / max(L, 1e-3)); c.drawLine(h.x, h.y, h.x + d.x, h.y + d.y, S(.055)); c.drawLine(h.x, h.y, h.x + d.x, h.y + d.y, S(.03, "#E8B870")); cheio(c, el(h.x + d.x, h.y + d.y, .05, .05), F("#FFFFFF"), .02); } }
inline void flauta(Canvas& c, const EmCena& e) { V2 a{.04, .24}, b = (e.E + e.D) * .5, d = b - a; double L = max(tam(d), .1); V2 f = a + d * (.80 / L); c.drawLine(a.x, a.y, f.x, f.y, S(.12)); c.drawLine(a.x, a.y, f.x, f.y, S(.075, "#D89A4A")); for (double t : {.35, .5, .65, .8}) { V2 p = a + (f - a) * t; c.drawPath(el(p.x, p.y, .018, .018), F("#4A2A20")); } }
inline vector<Ator> banda(int q0, int q1) { vector<Ator> A; double z = .80; { Gestos g; int i = 0; for (double q = q0; q < q1; q += 7.5, i++) g[q] = (i % 2 ? G().E(.34, .55, .10).D(.34, .55, -.42) : G().E(.34, .55, -.42).D(.34, .55, .10)).cab(i % 2 ? 7 : -7).inc(i % 2 ? 3 : -3).ramp(4); A.emplace_back("musico1", Caminho(V3(0, 3.0, z)), g, vector<CaraEm>{{q0, "feliz"}, {q0 + 40, "uau"}, {q0 + 75, "feliz"}}, q0, q1, Op().U(.62).sem(1).frente(tambor).chao(z)); } { Gestos g; int i = 0; for (double q = q0; q < q1; q += 7.5, i++) g[q] = G().E(.62, .45, .20).D(.10, .48, i % 2 ? -.38 : -.55).cab(i % 2 ? -8 : 8).ag(i % 2 ? .12 : 0).ramp(4); A.emplace_back("musico2", Caminho(V3(-1.55, 2.8, z)), g, vector<CaraEm>{{q0, "sorri"}, {q0 + 50, "feliz"}}, q0, q1, Op().U(.62).sem(2).frente(toca_alaude()).chao(z)); } { Gestos g; int i = 0; for (double q = q0; q < q1; q += 7.5, i++) g[q] = G().E(.16, .55, .02).D(.16, .60, -.12).inc(i % 2 ? 6 : -6).cab(i % 2 ? 6 : -6).ramp(4); A.emplace_back("musico3", Caminho(V3(1.55, 2.8, z)), g, vector<CaraEm>{{q0, Cara("foco").b("bico")}}, q0, q1, Op().U(.62).sem(3).frente(flauta).chao(z)); } return A; }
inline void cena_J(Quadro& Q, int q) {
  static const auto B = banda(T_J - 9, T_K + 9); static const auto M = multidao(*Q.P, {{-1.9, .8, 0}, {1.95, .7, 0}, {-2.9, .1, 0}, {3.0, .2, 0}, {-1.0, 1.05, 0}, {1.0, 1.0, 0}, {-3.6, 1.2, 0}, {3.7, 1.3, 0}, {-2.2, -.9, 0}, {2.3, -.9, 0}}, T_J - 9, T_K + 9, 5, .60, .05, 1.5);
  pinta(Q, q, B, M); titulo(Q, q, BANDA - 6, T_K - 1, "UMA BANDA?!", V2{540, 330}, 175);
}
/// K: quem so olhava tambem comeca
inline void cena_K(Quadro& Q, int q) {
  static const auto B = banda(T_K - 9, T_L + 9); static const auto V = [] { vector<Ator> A; int i = 0; struct X { const char* n; V3 p; int ini; }; for (X x : vector<X>{{"h_ocre", {-.50, -1.35, 0}, PUXOU - 14}, {"m_azul", {.62, -1.25, 0}, PUXOU - 2}, {"h_velho", {-1.45, -.55, 0}, PUXOU + 6}, {"m_verde", {1.55, -.45, 0}, PUXOU + 10}, {"h_azul", {.05, -.25, 0}, PUXOU + 4}, {"m_roxa", {-.9, .6, 0}, T_K - 9}, {"h_cinza", {1.0, .7, 0}, T_K - 9}, {"m_rosa", {2.4, .6, 0}, T_K - 9}, {"m_creme", {-2.4, .7, 0}, T_K - 9}}) { Gestos g; g[T_K - 40] = G(); if (x.ini > T_K) { for (int k = 0; k < 4; k++) g[x.ini - 24 + k * 6] = (k % 2 ? G().pD(.17, 0) : G().pD(.30, -.16)).ramp(3); g[x.ini - 12].E(.45, .3, .30).D(.45, .3, .30); } danca(g, x.ini, T_L + 9, i * 3 + 1, 7.5, 1.1); vector<CaraEm> c; if (x.ini > T_K) c = {{T_K - 9, i % 2 ? "feliz" : "sorri"}, {x.ini - 20, Cara("susto").g(0, .9)}, {x.ini + 4, PAV}, {x.ini + 26, "medo"}}; else c = {{T_K - 9, "medo"}}; A.emplace_back(x.n, Caminho(x.p), g, c, T_K - 9, T_L + 9, Op().U(.61).sem(i * 4 + 1)); i++; } return A; }();
  pinta(Q, q, B, V); for (int i = 0; i < 3; i++) exclama(Q, q, V[size_t(i)].onde(q) + V3(0, 0, 2.15), (i == 0 ? PUXOU - 14 : i == 1 ? PUXOU - 2 : PUXOU + 6) - 18, "!", "#E8322E", .9, 22);
}
// ------------------------------------------------------------------ L: sapatos vazios
inline void cena_L(Quadro& Q, int q) {
  static const auto M = multidao(*Q.P, {{-2.6, 4.6, 0}, {2.4, 5.0, 0}, {-3.4, 6.4, 0}, {3.3, 6.8, 0}, {-1.9, 7.6, 0}, {1.7, 7.9, 0}}, T_L - 9, T_M + 9, 3, .60, .85, 2.0); pinta(Q, q, M); titulo(Q, q, QUINZE - 2, T_M - 1, "15 POR DIA?", V2{540, 330}, 185, "#FF4A3E");
}
// ------------------------------------------------------------------ M: a carroca
inline void cena_M(Quadro& Q, int q) {
  static const auto D = [] { vector<Ator> A; int i = 0; for (V3 p : {V3(-1.05, .30, .93), V3(-.35, -.25, .93), V3(.40, .32, .93), V3(1.05, -.20, .93)}) { static const char* N[] = {"h_azul", "trof", "m_verde", "h_velho"}; A.emplace_back(N[i], Caminho(p), dancando(T_M - 9, T_N + 9, i * 3 + (i == 1 ? 0 : 1), 7.5, .95), pavor(T_M - 9 - i * 9, T_N + 9), T_M - 9, T_N + 9, Op().U(.58).sem(i * 5 + 2).base([](double x) { return anda_carro(x); }).sombra(.2).chao(.93)); i++; } return A; }();
  static const auto P = [] { vector<Ator> A; int i = 0; for (double y : {-.75, .80}) { A.emplace_back(i ? "h_cinza" : "h_marrom", [=](double x) { V3 a = anda_carro(x); return V3(a.x + 3.15 + .25 * i, y, 0); }, Gestos{{T_M - 9, G().E(.30, -.10, -.75).D(.30, -.10, -.75).fr(16)}, {T_M + 40 + i * 12, G().cab(-9)}}, vector<CaraEm>{{T_M - 9, "cansado"}, {T_M + 44 + i * 10, "medo"}}, T_M - 9, T_N + 9, Op().U(.62).sem(i * 7 + 1)); i++; } return A; }();
  Fila a, b; pinta(Q, q, D, P);
}
// ------------------------------------------------------------------ N: os sapatos vermelhos
inline void cena_N(Quadro& Q, int q) {
  static const Ator t = [] { Gestos g = dancando(T_N - 9, PARARAM - 34, 0, 7.5, .95); danca(g, PARARAM - 34, PARARAM - 14, 0, 10, .5); g[PARARAM - 12] = G().E(-.40, .95).D(.40, .95).inc(5).cab(8).to(0).ag(.08).pula(0).pE(-.16, 0).pD(.16, 0).ramp(10); g[PARARAM + 4] = G().inc(0).cab(0).ag(0).ramp(10); return Ator("trof", {{T_N - 9, {-.55, .35, 0}}, {VERMELHOS, {-.15, .1, 0}}}, g, {{T_N - 9, "medo"}, {VERMELHOS + 6, Cara("susto").g(0, .9)}, {PARARAM - 14, "cansado"}, {PARARAM + 4, "calmo"}}, T_N - 9, T_O + 9, troffea().anda(false).frente(calca("#E8202E", VERMELHOS + 16))); }();
  pinta(Q, q, t); if (q >= VERMELHOS + 14 && q < VERMELHOS + 30) { for (int s : {-1, 1}) { V2 k = Q.proj(q, V3(-.15 + s * .16, 0, .1)).p; Q.estrela(k.x, k.y, 150 * (1 - (q - VERMELHOS - 14) / 16.), "#FFE8C0", 1, q * 5); } } titulo(Q, q, PARARAM - 4, T_O - 2, "PAROU.", V2{540, 330}, 190, "#FFFFFF");
}
// ------------------------------------------------------------------ O: ninguem sabe
inline void cena_O(Quadro& Q, int q) { titulo(Q, q, T_O + 10, T_P - 2, "POR QUÊ?", V2{540, 340}, 210); }
// ------------------------------------------------------------------ P: o seu pe
inline void cena_P(Quadro& Q, int q) {
  static const Ator p = [] { Gestos g; g[T_P - 40] = G().E(-.40, .95).D(.40, .95); for (int k = 0; k < 40; k++) { int a = PE - 6 + k * 5; if (a > NQ - 20) break; g[a] = (k % 2 ? G().pD(.17, 0) : G().pD(.30, -.20)).ramp(3); } g[PE + 8].E(.50, .3, .35).D(.50, .3, .35).inc(-4); danca(g, NQ - 20, NQ + 9, 1, 7.5, 1.1); return Ator("pal", V3(0, 0, 0), g, {{T_P - 9, "fala"}, {PE - 2, Cara("confuso").g(.1, .95)}, {PE + 16, Cara("susto").g(.1, .9)}, {NQ - 18, PAV}}, T_P - 9, NQ + 9, Op().U(.62).sem(4).fala(T_P, PE - 2).pisca(false)); }();
  pinta(Q, q, p); exclama(Q, q, V3(.45, 0, 2.2), PE + 14, "!", "#E8322E", 1.1, 30);
}
