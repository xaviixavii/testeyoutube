// Banner do canal, 2560 x 1440: uma cena 3D iluminada, como um quadro dos videos. Compilar e fazer: canal/banner.sh
// O que importa cabe nos 1546 x 423 do centro (telemovel). O computador mostra a faixa inteira de 423 e a TV mostra tudo.
#define main main_motor
#include "historia.hpp"
#undef main
#include "../historias/cacareco/personagens.hpp"
#include "../.claude/skills/historias-brasil/biblioteca/bandeira.hpp"
Historia historia() { return {}; }
inline void praca(Mundo& m) {
  cidade(m, 1); m.sol(V3(.42, .80, -.40), 3.9, "#FFD2A0"); auto md = MC();
  // letreiro de feira: tabua pintada, moldura, letras grossas e lampadas acesas
  const double cx = .42, cz = 1.70, L = 3.24, A = 1.00;
  for (int s : {-1, 1}) m.caixa({.13, .13, 2.5}, {cx + s * (L / 2 - .25), .16, 1.25}, md, {.bis = .01, .eixo = 2});
  m.caixa({L, .09, A}, {cx, 0, cz}, TB("#3E9468", 1.3), {.bis = .015, .eixo = 0});
  for (int s : {-1, 1}) { m.caixa({L + .16, .15, .11}, {cx, -.01, cz + s * A / 2}, md, {.bis = .015, .eixo = 0}); m.caixa({.11, .15, A + .1}, {cx + s * L / 2, -.01, cz}, md, {.bis = .015, .eixo = 2}); }
  m.letreiro("BRASIL,", {cx, -.055, cz + .205}, 1.9, "#E8A92E", {.contorno = .006}, .35, .06); m.letreiro("NEM TE CONTO", {cx, -.055, cz - .205}, 2.80, "#E6D6B8", {.contorno = .006}, .34, .06);
  auto lamp = mat("#FFC46A", {.emi = .95}); auto bola = [&](double x, double z) { m.torno({{.001, -.034}, {.018, -.028}, {.030, -.010}, {.032, .006}, {.022, .026}, {.001, .034}}, {x, -.115, z}, lamp); };
  for (int i = 0; i <= 14; i++) for (int s : {-1, 1}) bola(cx - L / 2 + L * i / 14, cz + s * A / 2); for (int i = 1; i < 5; i++) for (int s : {-1, 1}) bola(cx + s * L / 2, cz - A / 2 + A * i / 5);
  m.luz({cx, -1.1, cz + .6}, 9, "#FFC27A", .3);
  bandeira(m, {-5.0, 12.6, 6.0}, 4.4);
  canteiro(m, {-3.9, 1.5, 0}, 1.2, 2); canteiro(m, {4.4, 1.7, 0}, 1.2, 5); caixote(m, {2.75, -.55, 0}, {.62, .48, .42}, .25); barril(m, {-3.62, -.35, 0}); chapeu(m, {2.75, -.55, .42}, {0, 0, .3}, 1.1);
}
inline void cena(Quadro& Q, int q) {
  static const Ator n("pal", V3(-1.68, -.30, 0), {{0, G().E(-.42, .25).D(.80, -.42).r(12).cab(-4)}}, {{0, "susto"}}, 0, 60, Op().U(.66).sem(3).olhar({{0, nullptr}}));
  static const Ator a("ruiva", V3(-2.62, .25, 0), {{0, G().E(-.5, -.2).D(.30, -.50).r(20)}}, {{0, "uau"}}, 0, 60, Op().U(.62).sem(6).olhar({{0, V3(.3, 0, 1.8)}}));
  static const Ator b("magn", V3(2.72, .35, 0), {{0, G().E(-.40, -.50).D(.42, .3).r(-20)}}, {{0, "duvida"}}, 0, 60, Op().U(.62).sem(9).olhar({{0, V3(.3, 0, 1.8)}}));
  static const Ator c("barba", V3(3.46, .15, 0), {{0, G().E(-.62, -.45).D(.5, .3).r(-20)}}, {{0, "susto"}}, 0, 60, Op().U(.62).sem(4).olhar({{0, V3(.3, 0, 1.8)}}));
  static const Ator d("op", V3(-3.52, .85, 0), {{0, G().E(-.4, .3).D(.4, .3).r(20)}}, {{0, "sorri"}}, 0, 60, Op().U(.62).sem(2).olhar({{0, V3(.3, 0, 1.8)}}));
  pinta(Q, q, d, a, c, b, n);
  for (int i = 0; i <= 14; i++) for (int s : {-1, 1}) { V2 p = Q.proj(q, {.42 - 1.62 + 3.24 * i / 14, -.12, 1.70 + s * .5}).p; Q.brilho(p.x, p.y, 9, "#FFB85A", .55); }
  for (int i = 1; i < 5; i++) for (int s : {-1, 1}) { V2 p = Q.proj(q, {.42 + s * 1.62, -.12, 1.20 + i / 5.}).p; Q.brilho(p.x, p.y, 9, "#FFB85A", .55); }
}
int main(int, char** v) {
  PASTA_SKILL() = getenv("SKILL"); double e = atof(v[2]) / 1080; int r = atoi(v[3]);
  Tons S{.csombra = "#4A3458", .esc = "#7A6A98", .luz = "#FFDCA8", .ar = {"#F0D0B0", 22, 240, .45}, .florada = .22, .vinheta = .22};
  Clipe P{.nome = "X", .q0 = 0, .q1 = 60, .cam = {{0, {.02, -7.6, 1.55}, {.0, 0, 1.70}, 1090}, {60, {.0, -7.6, 1.55}, {.0, 0, 1.70}, 1090}}, .sol = SOL_POR, .tons = S, .fo = {{0, 7.4}, {60, 7.4}}, .mundo = praca, .cena = cena};
  P.prepara(); Mundo w = comando::monta(P); grava_imagem(v[1], quadro_pronto(P, w, 30, e, {r, r * 2})); return 0;
}
