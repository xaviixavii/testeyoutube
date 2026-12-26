// Foto de perfil, 1600 x 1600: retrato do contador de historias na praca do banner. Compilar e fazer: canal/retrato.sh
#define main main_motor
#include "historia.hpp"
#undef main
#include "../historias/cacareco/personagens.hpp"
#include "../.claude/skills/historias-brasil/biblioteca/bandeira.hpp"
Historia historia() { return {}; }
inline void praca(Mundo& m) { cidade(m, 1); m.sol(V3(.42, .80, -.40), 3.9, "#FFD2A0"); bandeira(m, {-1.75, 10.5, 2.55}, 3.0); }
inline void cena(Quadro& Q, int q) {
  static const Ator n("pal", V3(0, 0, 0), {{0, G().E(-.42, .5).D(.47, -.20).cab(-5)}}, {{0, "susto"}}, 0, 60, Op().U(.66).sem(3).olhar({{0, nullptr}}));
  pinta(Q, q, n);
}
int main(int, char** v) {
  PASTA_SKILL() = getenv("SKILL"); double e = atof(v[2]) / 1080; int r = atoi(v[3]);
  Tons S{.csombra = "#4A3458", .esc = "#7A6A98", .luz = "#FFDCA8", .ar = {"#F0D0B0", 22, 240, .45}, .florada = .20, .vinheta = .20};
  Clipe P{.nome = "X", .q0 = 0, .q1 = 60, .cam = {{0, {.02, -3.2, 1.50}, {.0, 0, 1.60}, 2950}, {60, {.0, -3.2, 1.50}, {.0, 0, 1.60}, 2950}}, .sol = V3(.42, .80, -.40), .tons = S, .fo = {{0, 3.2}, {60, 3.2}}, .mundo = praca, .cena = cena};
  P.ab = [](double) { return 15.; }; P.prepara(); Mundo w = comando::monta(P); grava_imagem(v[1], quadro_pronto(P, w, 30, e, {r, r * 2})); return 0;
}
