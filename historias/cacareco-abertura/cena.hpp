// cena.hpp : cenario, atores, camera e titulo da abertura.
#pragma once
const int NQ = 93, QR = 58;                                                                         // QR: comeca a palavra "rinoceronte"
/// bandeira do Brasil na parede, proporcoes oficiais (20 x 14 modulos). c = centro, w = largura em metros
inline void bandeira(Mundo& m, V3 c, double w) {
  const double u = w / 20, e = .012; auto cor = [](const char* k) { return mat(k, {.rug = .92, .esp = .08}); }; auto y = [&](int k) { return V3(c.x, c.y - k * e, c.z); };
  m.contorna(m.prisma({{-10 * u, -7 * u}, {10 * u, -7 * u}, {10 * u, 7 * u}, {-10 * u, 7 * u}}, e, y(0), cor("#009C3B")), 3.2);
  m.prisma({{-8.3 * u, 0}, {0, -5.3 * u}, {8.3 * u, 0}, {0, 5.3 * u}}, e, y(1), cor("#FFDF00"));
  vector<V2> C, F; for (int i = 0; i < 64; i++) C.push_back({3.5 * u * std::cos(i * PI / 32), 3.5 * u * std::sin(i * PI / 32)}); m.prisma(C, e, y(2), cor("#002776"));
  auto arco = [&](double r) { vector<V2> P; for (double g = 0; g <= PI; g += .004) { V2 q{-2 + r * std::cos(g), -7 + r * std::sin(g)}; if (std::hypot(q.x, q.y) <= 3.49) P.push_back({q.x * u, q.y * u}); } return P; };   // da direita para a esquerda
  F = arco(8.5); auto B = arco(8); for (size_t i = B.size(); i-- > 0;) F.push_back(B[i]); m.prisma(F, e, y(3), cor("#FFFFFF"));
  const string t = "ORDEM E PROGRESSO"; for (size_t i = 0; i < t.size(); i++) if (t[i] != ' ') { double g = 1.79 - i * .0445, r = 8.10; m.letreiro(string(1, t[i]), {c.x + (-2 + r * std::cos(g)) * u, c.y - 4 * e, c.z + (-7 + r * std::sin(g)) * u}, .30 * u, "#009C3B", {.r = {0, PI / 2 - g, 0}, .contorno = .01}, .30 * u, .004); }
  static const double S[][3] = {{.55, 1.95, .13}, {-2.6, -.35, .15}, {-2.2, -.95, .12}, {-1.75, -1.55, .15}, {-1.3, -.55, .09}, {-1.0, -1.0, .10}, {0, -.55, .13}, {0, -1.95, .16}, {-.55, -1.25, .13}, {.45, -1.1, .11}, {.28, -1.5, .08}, {0, -2.95, .08}, {.85, -2.15, .13}, {1.25, -1.95, .11}, {1.15, -2.45, .11}, {1.55, -1.0, .15}, {1.95, -1.25, .11}, {2.15, -1.6, .13}, {1.95, -1.95, .11}, {1.6, -2.1, .11}, {2.45, -1.15, .10}, {-1.5, -2.3, .11}, {-.9, -2.35, .09}, {2.6, -1.55, .10}, {-2.35, -1.5, .10}, {.75, -.75, .09}, {-.4, -2.4, .08}};
  auto br = mat("#FFFFFF", {.emi = .15}); for (auto& q : S) { vector<V2> P; for (int i = 0; i < 10; i++) { double a = PI / 2 + i * PI / 5, r = (i % 2 ? .5 : 1.25) * q[2]; P.push_back({(q[0] + r * std::cos(a)) * u, (q[1] + r * std::sin(a)) * u}); } m.prisma(P, .006, y(3), br); }
  m.cil(.035, w + .3, {c.x, c.y - .02, c.z + 7 * u + .03}, LATAO(), {.r = {0, PI / 2, 0}, .n = 16});
}
inline void lugar_P(Mundo& m) { sala(m, true); bandeira(m, {0, 3.90, 3.50}, 2.9); mesa_(m, 2.5, 1.5); urna(m, {0, 2.5, .80}, .85); }
inline void cena_P(Quadro& Q, int q) {
  static const Ator p("magn", V3(-1.85, .35, 0), {{0, G().E(-.5, .3).D(.62, -.35).r(8)}, {18, G().E(-.72, -.25).D(.45, .25).inc(4)}, {38, G().E(-.55, .2).D(.80, -.45).inc(-4)}, {QR + 6, G().E(-.72, -.7).D(.66, -.7).pula(.2).inc(-10).ramp(4)}, {QR + 13, G().pula(0)}}, {{0, "fala"}, {QR + 5, "uau"}}, 0, NQ, Op().U(.66).sem(3).fala(0, QR + 4).olhar({{0, nullptr}, {QR + 3, V3(.8, 1.0, 1.4)}}));
  static const Ator b("ruiva", V3(2.75, 1.7, 0), {{0, G().E(-.4, .3).D(.4, .3).r(-20)}, {QR + 8, G().E(-.7, -.7).D(.7, -.7).pula(.2).ramp(4)}, {QR + 15, G().pula(0)}}, {{0, "duvida"}, {QR + 6, "uau"}}, 0, NQ, Op().U(.60).sem(6).olhar({{0, V3(-1.3, .3, 1.6)}, {QR + 3, V3(.8, 1.0, 1.4)}}));
  static const Ator c("trab1", V3(-3.1, 2.1, 0), {{0, G().E(-.35, .3).D(.3, .1).r(18)}, {QR + 10, G().E(-.7, -.6).D(.7, -.6)}}, {{0, "confuso"}, {QR + 7, "uau"}}, 0, NQ, Op().U(.60).sem(9).olhar({{0, V3(-1.3, .3, 1.6)}, {QR + 3, V3(.8, 1.0, 1.4)}}));
  // cai do alto: toca no chao no quadro QR + 4
  double t = (QR + 4 - q) / 30., z = q < QR + 4 ? 9.0 * t * t + 3.4 * t : 0;
  static const Rino r0(V3(.38, 1.05, 0), RinoOp().U(.62).pulos({QR + 4 - 11, QR + 19}).olhos({{0, "anel"}, {QR + 18, "feliz"}}).masca({QR + 10}).flores(true));
  if (z < 5) { Rino r = r0; r.P = Caminho(V3(.38, 1.05, z)); if (q < QR + 4) r.o.pulos({}); r.o.chao(0); pinta(Q, q, c, b, r, p); } else pinta(Q, q, c, b, p);
  poeira(Q, q, V3(.38, 1.3, .1), .9, QR + 4, 9, Po().cor({"#B8A890", "#E0D4C0", "#FFF6E4"})); confete(Q, q, QR + 5, V3(.7, .9, 2.4), 50, {3, 2}, 2.2, 4);
  titulo(Q, q, QR, NQ + 8, "RINOCERONTE?!", V2{540, 420}, 150);
}
inline vector<Clipe> cenas() {
  Tons N{.csombra = "#4E3A6E", .esc = "#7A62A0", .luz = "#FFEBC4", .ar = {"#C8A880", 30, 300, .10}, .florada = .20, .vinheta = .20};
  return {{.nome = "P", .q0 = 0, .q1 = NQ - 1, .cam = {{0, {-2.4, -3.0, 1.3}, {-1.15, .5, 1.25}, 1200}, {46, {-1.5, -2.8, 1.7}, {-.85, .6, 1.25}, 1200}, {QR + 3, {-.3, -4.5, 1.5}, {.12, .9, 1.40}, 1120}, {NQ, {.6, -4.5, 1.9}, {.12, .9, 1.35}, 1120}}, .sol = SOL, .tons = N, .treme = {{QR + 4, .035, 7}}, .fo = {{0, 3.6}, {48, 3.3}, {QR + 3, 5.3}, {NQ, 5.3}}, .mundo = lugar_P, .cena = cena_P}};
}
