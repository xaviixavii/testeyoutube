// personagens.hpp : quem aparece e o que faz, uma funcao por cena.
#pragma once
#include "lugares.hpp"
inline const vector<string> GENTE{"p_trab1", "p_ruiva", "p_velho1", "moderna", "p_verm", "roxa", "p_trab2", "p_riso3", "xale", "p_op", "p_marrom2"};
constexpr double RODA = 1e6;                       // tombo: o boneco gira junto com a camera
inline void cena_A(Quadro& Q, int q) { titulo(Q, q, -30, CABECA - 6, "HISTÓRIA REAL", V2{540, 330}, 140, "#FFFFFF"); titulo(Q, q, CABECA - 2, T_B - 2, "DE CABEÇA", V2{540, 290}, 175); titulo(Q, q, CABECA + 6, T_B - 2, "PRA BAIXO!", V2{540, 450}, 165); }
/// B: todos pendurados pelo cinto, bracos e cabelo para o teto
inline void cena_B(Quadro& Q, int q) {
  static const auto T = [] { vector<Ator> A; int i = 0; for (double y : {4.95, 3.8, 2.65, 1.5, .35}) for (double x : {-1.12, -.52, .52, 1.12}) { Gestos g; for (int k = 0; k < 8; k++) g[T_B - 9 + k * 7 + i % 5] = G().E(.45 + .12 * ((i + k) % 2), .25, .95 + .2 * (k % 2)).D(.45 + .12 * ((i + k) % 2), .25, 1.15 - .2 * (k % 2)).inc(k % 2 ? 5 : -5).cab(k % 2 ? 7 : -7).s(-.05); static const char* C[] = {"grita", "susto", "medo", "uau", "grita"}; A.emplace_back(GENTE[size_t(i) % GENTE.size()], V3(x, y + .02, -.02), g, vector<CaraEm>{{T_B - 9, C[i % 5]}, {CEM + 12 + i % 9, C[(i + 2) % 5]}}, T_B - 9, T_C + 9, Op().U(.50).Lp(1.16).sem(i * 3 + 1).pes("sentado").sombra(0).tombo(RODA).box({-5, 5, -5, 5}).treme(.5)); i++; } return A; }();
  pinta(Q, q, T); titulo(Q, q, CEM, T_C - 1, "+100 PESSOAS", V2{540, 330}, 150);
}
inline Op pil() { return Op().U(.62).Lp(1.02).pes("sentado").sombra(.0).tombo(RODA).box({-5, 5, -5, 5}); }
inline const V3 P_PIL{-.42, .62, 0};
/// C: "foi de proposito"
inline void cena_C(Quadro& Q, int q) {
  static const Ator p("murilo", P_PIL, {{T_C - 9, G().E(.34, .62, -.62).D(.34, .62, -.62)}, {T_C + 20, G().inc(-4).cab(5)}, {T_C + 26, G().D(.52, .3, .12).inc(3)}}, {{T_C - 9, "foco"}, {T_C + 18, "esperto"}}, T_C - 9, T_D + 9, pil().sem(3).olhar({{T_C - 9, nullptr}}));
  pinta(Q, q, p); titulo(Q, q, T_C + 16, T_D - 7, "DE PROPÓSITO!", V2{540, 330}, 150);
}
inline void cena_D(Quadro& Q, int q) { titulo(Q, q, ANO, T_E - 4, "1988", V2{540, 380}, 260); }
/// arma de desenho, na mao direita
inline void arma(Canvas& c, const EmCena& e) { V2 a = e.D; double s = a.x > e.cD.x ? 1 : -1; c.save(); c.translate(a.x, a.y); c.scale(s, 1); cheio(c, pol({{-.05, -.04}, {.07, -.04}, {.05, .17}, {-.08, .17}}), F("#7A4A30"), .03); cheio(c, ret(-.09, -.16, .40, -.02, .03), F("#4A5068"), .032); c.drawLine(-.04, -.115, .34, -.115, S(.02, "#9AA4C0")); cheio(c, el(-.01, .03, .085, .08), F("#FFFFFF"), .026); c.restore(); }
inline void cena_E(Quadro& Q, int q) {
  static const Ator p("murilo", P_PIL, {{T_E - 9, G().E(.34, .62, -.62).D(.34, .62, -.62)}, {INVADE + 2, G().inc(-7).s(.07).ramp(3)}, {INVADE + 14, G().E(.55, .3, .55).D(.50, .3, .50).inc(-3)}, {JOGA, G().inc(-9).cab(-6)}}, {{T_E - 9, "calmo"}, {INVADE + 1, "susto"}, {ORDEM, "medo"}, {JOGA, "susto"}}, T_E - 9, T_F + 9, pil().sem(3).olhar({{T_E - 9, nullptr}, {JOGA + 4, nullptr}}));
  static const Ator s("seq", {{T_E - 9, {.62, 4.2, 0}}, {INVADE - 6, {.62, 3.2, 0}}, {INVADE + 5, {.58, 1.42, 0}}, {T_F + 9, {.52, 1.36, 0}}}, {{T_E - 9, G().D(.35, .5, -.1).r(-12)}, {INVADE, G().D(-.10, .60, .08).E(-.60, .35)}, {ORDEM, G().E(-.62, -.35).cab(4)}, {JOGA, G().E(.78, .3, .75).fr(10).ramp(3)}, {JOGA + 10, G().E(.62, .5, .2).fr(5)}}, {{T_E - 9, "bravo"}, {INVADE + 2, "furia"}, {ORDEM, "ordem"}, {JOGA, "grita"}}, T_E - 9, T_F + 9, Op().U(.62).sem(5).frente(arma).fala(ORDEM, T_F + 9).olhar({{T_E - 9, nullptr}, {ORDEM - 4, V3(-.42, .6, 1.6)}, {JOGA, nullptr}}));
  pinta(Q, q, s, p); exclama(Q, q, {-.42, .6, 2.2}, INVADE + 3, "!", "#E8322E", 1.0, 26);
}
inline void cena_F(Quadro& Q, int q) {
  static const Ator p("pres", V3(-.35, .15, 0), {{T_F - 9, G().E(-.42, .85).D(.60, -.45)}, {PRESID - 10, G().D(.66, -.62)}, {PRESID, G().D(.42, .5).cab(-6)}, {PRESID + 10, G().E(-.72, -.55).D(.72, -.55).inc(-7).ag(.12).ramp(3)}}, {{T_F - 9, "orgulho"}, {PRESID, Cara("confuso").g(.6, -.9)}, {PRESID + 9, Cara("susto").g(.4, -.6)}}, T_F - 9, T_G + 9, Op().U(.64).sem(3).olhar({{T_F - 9, nullptr}, {PRESID + 11, nullptr}}));
  pinta(Q, q, p); exclama(Q, q, {-.35, .15, 2.2}, PRESID + 8, "!", "#E8322E", 1.2, 30);
}
inline void suor_p(Canvas& c, const EmCena& e) { suor(c, e.q, T_G, T_H + 9, 1); suor(c, e.q + 11, T_G, T_H + 20, -1); }
inline void cena_G(Quadro& Q, int q) {
  static const Ator p("murilo", P_PIL, {{T_G - 9, G().E(.34, .62, -.62).D(.34, .62, -.62)}, {TEMPO - 6, G().D(.62, .4, .10).inc(3).vira(.08)}, {TEMPO + 16, G().D(.40, .5, -.2)}, {SOQUE, G().D(.34, .62, -.62).inc(-3).vira(-.10).s(.07)}, {ACABANDO + 8, G().inc(0).cab(0).vira(0).s(.05)}}, {{T_G - 9, "medo"}, {TEMPO - 6, "fala"}, {SOQUE - 4, Cara("duvida").g(-.9, -.5)}, {SOQUE + 10, Cara("susto").g(-.8, -.5)}, {ACABANDO + 8, Cara("bravo").b("linha")}}, T_G - 9, T_H + 9, pil().sem(3).fala(1, 0).frente(suor_p).olhar({{T_G - 9, nullptr}}));
  static const Ator s("seq", V3(.55, 1.38, 0), {{T_G - 9, G().D(-.10, .60, .08).E(-.60, .35)}, {TEMPO, G().E(-.42, .8).cab(8)}, {SOQUE - 8, G().cab(-4).D(-.05, .62, .15)}}, {{T_G - 9, "furia"}, {TEMPO + 4, "duvida"}, {SOQUE, "bravo"}}, T_G - 9, T_H + 9, Op().U(.62).sem(5).frente(arma).olhar({{T_G - 9, V3(-.42, .6, 1.6)}}));
  pinta(Q, q, s, p); exclama(Q, q, {-1.02, 1.8, 2.62}, SOQUE + 12, "!", "#E8322E", .8, 30);
}
inline void cena_H(Quadro& Q, int q) { titulo(Q, q, GIRA, T_I - 2, "GIRA!", V2{540, 330}, 250); }
/// I: a cabine da a volta e o sequestrador voa
inline V3 voa(double q) { double t = q - (T_I - 2), k = limita(t / 34., 0., 1.); V3 a(.55, 1.38, 0); if (t < 0) return a; return {a.x + .42 * std::sin(k * 2 * PI) , a.y - .15 * k, .62 * std::sin(k * PI) * (k < 1 ? 1 : 0)}; }
inline void cena_I(Quadro& Q, int q) {
  static const Ator p("murilo", P_PIL, {{T_I - 9, G().E(.34, .62, -.55).D(.34, .62, -.70).inc(-6)}, {CAI_, G().E(.34, .62, -.70).D(.34, .62, -.55).inc(6)}, {T_J - 10, G().inc(0)}}, {{T_I - 9, Cara("bravo").b("grade")}, {T_J - 12, "esperto"}}, T_I - 9, T_J + 9, pil().sem(3).olhar({{T_I - 9, nullptr}}));
  static const Ator s("seq", [](double x) { return voa(x); }, {{T_I - 9, G().D(.10, .60, .08).E(-.60, .35)}, {T_I, G().E(.85, .2, .5).D(.85, .2, .5).inc(-28).ramp(4)}, {CAI_ - 4, G().E(.7, .2, .9).D(.8, .2, .2).inc(45).cab(12)}, {CAI_ + 8, G().E(.9, .1, .3).D(.7, .2, .9).inc(-40)}, {CAI_ + 18, G().E(-.55, .35).D(.55, .35).inc(18).ag(.55)}}, {{T_I - 9, "bravo"}, {T_I, "susto"}, {CAI_, "grita"}, {CAI_ + 18, Cara("susto").o("xis").b("onda")}}, T_I - 9, T_J + 9, Op().U(.62).sem(5).sombra(0).pes("livre").tombo(RODA).box({-5, 5, -5, 5}));
  // a arma escapa e roda sozinha
  pinta(Q, q, s, p); if (q >= T_I + 4 && q < T_J + 9) { double t = q - T_I - 4; V3 P(.2 + .5 * std::cos(t * .14), 1.0, 2.0 + .35 * std::sin(t * .17)); sprite(Q, q, P, .62, [&](Canvas& c) { c.rotate(t * 17); cheio(c, pol({{-.05, -.04}, {.07, -.04}, {.05, .17}, {-.08, .17}}), F("#7A4A30"), .03); cheio(c, ret(-.09, -.16, .40, -.02, .03), F("#4A5068"), .032); }, {-.6, .6, -.6, .6}, Sp().sombra(0)); }
  if (q >= CAI_ + 16) { V2 k = Q.proj(q, s.onde(q) + V3(0, 0, 1.75)).p; for (int i = 0; i < 4; i++) { double a = q * .22 + i * PI / 2; Q.estrela(k.x + 130 * std::cos(a), k.y + 34 * std::sin(a), 60, "#FFD23E", .9, q * 6); } }
}
inline void cena_J(Quadro& Q, int q) {
  static const auto T = [&] { vector<Ator> A; int i = 0; for (double x : {-.9, .6, 2.7, 4.0}) { Gestos g; for (int k = 0; k < 6; k++) { g[VIVOS - 14 + k * 10 + i * 2] = G().E(-.7, -.6).D(.7, -.6).pula(.25).ramp(4); g[VIVOS - 9 + k * 10 + i * 2] = G().pula(0).ag(.12); } A.emplace_back(GENTE[size_t(i)], V3(x, -2.9 + .25 * (i % 2), 0), g, vector<CaraEm>{{T_J - 9, i % 2 ? "feliz" : "grita"}}, T_J - 9, T_K + 9, Op().U(.62).sem(i * 3)); i++; } return A; }();
  if (q > POUSA + 16) pinta(Q, q, T); for (double dx : {-.6, 3.0}) poeira(Q, q, V3(x_pouso(POUSA) + dx, .8, .2), 1.3, POUSA, 9, Po().cor({"#A8A4B0", "#D8D4DC", "#FFFFFF"})); titulo(Q, q, VIVOS - 6, T_K - 1, "98 SALVOS!", V2{540, 330}, 185); confete(Q, q, VIVOS - 4, V3(1.6, -2.5, 2.8), 80, {4, 2}, 2.6, 4);
}
inline void cena_K(Quadro& Q, int q) {
  static const Ator p("presv", V3(.65, 1.72, .12), {{T_K - 9, G().E(.36, .35, -.45).D(.36, .35, -.45)}, {T_K + 12, G().inc(5).cab(8)}, {AGRADECE, G().D(.20, .45, -.25).inc(0).cab(-4)}, {ANOS + 6, G().E(.72, .4, .0).cab(-6)}}, {{T_K - 9, "orgulho"}, {T_K + 12, "duvida"}, {AGRADECE, "fala"}, {ANOS + 14, "triste"}}, T_K - 9, T_L + 9, Op().U(.64).sem(3).sombra(.2).olhar({{T_K - 9, nullptr}, {ANOS, V3(-1.35, .2, .9)}}));
  pinta(Q, q, p); if (q >= AGRADECE - 6 && q < T_L - 3) { int a = 1988 + int(35 * suav((q - AGRADECE + 2) / double(ANOS + 4 - AGRADECE))); titulo(Q, q, AGRADECE - 6, T_L - 3, fmt("%d", a), V2{540, 340}, 230, a >= 2023 ? "#FFD23E" : "#FFFFFF"); }
}
inline void cena_L(Quadro& Q, int q) {
  static const Ator p("pal", V3(-.72, .15, 0), {{T_L - 9, G().D(.12, .30, -.25).r(24).cab(8)}, {CONTA - 6, G().r(0).cab(0)}, {CONTA + 2, G().D(.66, .2).E(-.60, .2).inc(-3)}}, {{T_L - 9, "triste"}, {CONTA - 4, "sorri"}, {CONTA + 6, "fala"}}, T_L - 9, NQ + 9, Op().U(.60).sem(4).pisca(false).fala(CONTA, NQ).olhar({{T_L - 9, V3(.35, 0, 1.2)}, {CONTA - 8, nullptr}}));
  pinta(Q, q, p);
}
