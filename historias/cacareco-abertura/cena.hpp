// cena.hpp : cenario, atores, camera e titulo da abertura.
#pragma once
const int NQ = 93, QR = 58;                                                                         // QR: comeca a palavra "rinoceronte"
inline void lugar_P(Mundo& m) { sala(m, true); mesa_(m, 2.5, 1.5); urna(m, {0, 2.5, .80}, .85); }
inline void cena_P(Quadro& Q, int q) {
  static const Ator p("magn", V3(-1.45, .35, 0), {{0, G().E(-.5, .3).D(.62, -.35).r(8)}, {18, G().E(-.72, -.25).D(.45, .25).inc(4)}, {38, G().E(-.55, .2).D(.80, -.45).inc(-4)}, {QR + 6, G().E(-.72, -.7).D(.66, -.7).pula(.2).inc(-10).ramp(4)}, {QR + 13, G().pula(0)}}, {{0, "fala"}, {QR + 5, "uau"}}, 0, NQ, Op().U(.66).sem(3).fala(0, QR + 4).olhar({{0, nullptr}, {QR + 3, V3(.8, 1.0, 1.4)}}));
  static const Ator b("ruiva", V3(2.75, 1.7, 0), {{0, G().E(-.4, .3).D(.4, .3).r(-20)}, {QR + 8, G().E(-.7, -.7).D(.7, -.7).pula(.2).ramp(4)}, {QR + 15, G().pula(0)}}, {{0, "duvida"}, {QR + 6, "uau"}}, 0, NQ, Op().U(.60).sem(6).olhar({{0, V3(-1.3, .3, 1.6)}, {QR + 3, V3(.8, 1.0, 1.4)}}));
  static const Ator c("trab1", V3(-2.7, 1.9, 0), {{0, G().E(-.35, .3).D(.3, .1).r(18)}, {QR + 10, G().E(-.7, -.6).D(.7, -.6)}}, {{0, "confuso"}, {QR + 7, "uau"}}, 0, NQ, Op().U(.60).sem(9).olhar({{0, V3(-1.3, .3, 1.6)}, {QR + 3, V3(.8, 1.0, 1.4)}}));
  // cai do alto: toca no chao no quadro QR + 4
  double t = (QR + 4 - q) / 30., z = q < QR + 4 ? 9.0 * t * t + 3.4 * t : 0;
  static const Rino r0(V3(.38, 1.05, 0), RinoOp().U(.62).pulos({QR + 4 - 11, QR + 19}).olhos({{0, "anel"}, {QR + 18, "feliz"}}).masca({QR + 10}).flores(true));
  if (z < 5) { Rino r = r0; r.P = Caminho(V3(.38, 1.05, z)); if (q < QR + 4) r.o.pulos({}); r.o.chao(0); pinta(Q, q, c, b, r, p); } else pinta(Q, q, c, b, p);
  poeira(Q, q, V3(.38, 1.3, .1), .9, QR + 4, 9, Po().cor({"#B8A890", "#E0D4C0", "#FFF6E4"})); confete(Q, q, QR + 5, V3(.7, .9, 2.4), 50, {3, 2}, 2.2, 4);
  exclama(Q, q, {-1.75, .35, 2.45}, 6, "?", "#FFD23E", 1.2, 48); titulo(Q, q, QR, NQ + 8, "RINOCERONTE?!", V2{540, 420}, 150);
}
inline vector<Clipe> cenas() {
  Tons N{.csombra = "#4E3A6E", .esc = "#7A62A0", .luz = "#FFEBC4", .ar = {"#C8A880", 30, 300, .10}, .florada = .20, .vinheta = .20};
  return {{.nome = "P", .q0 = 0, .q1 = NQ - 1, .cam = {{0, {-2.4, -3.0, 1.3}, {-1.15, .5, 1.25}, 1200}, {46, {-1.5, -2.8, 1.7}, {-.85, .6, 1.25}, 1200}, {QR + 3, {-.3, -4.5, 1.5}, {.12, .9, 1.40}, 1120}, {NQ, {.6, -4.5, 1.9}, {.12, .9, 1.35}, 1120}}, .sol = SOL, .tons = N, .treme = {{QR + 4, .035, 7}}, .fo = {{0, 3.6}, {48, 3.3}, {QR + 3, 5.3}, {NQ, 5.3}}, .mundo = lugar_P, .cena = cena_P}};
}
