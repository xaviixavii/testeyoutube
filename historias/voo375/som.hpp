// som.hpp : musica e efeitos por codigo. Cada efeito cai no quadro da acao, sempre pelos nomes de tempos.hpp.
#pragma once
#include <som.hpp>
#include "tempos.hpp"
namespace audio {
inline void som(Mesa& M) {
  M.pancadas = {{CABECA, 5, .8}, {GIRA, 8, 1.}, {CAI_ + 6, 5, .8}}; M.cam = -14; auto& X = M.X; auto seg = [](int a, int b) { return (b - a) / 30.; };
  // turbina: por fora forte, por dentro abafada
  X.amb(norm(motor(seg(0, T_B) + .3, 62, 1)), 0, T_B, -25); X.amb(norm(vento(seg(0, T_B) + .3, 1, 300, 1100)), 0, T_B, -24);
  X.amb(norm(vento(seg(T_B, T_D) + .3, 2, 160, 420)), T_B, T_D, -30); X.amb(norm(vento(seg(T_D, T_E) + .3, 3)), T_D, T_E, -26); X.amb(norm(vento(seg(T_E, T_F) + .3, 4, 160, 420)), T_E, T_F, -31);
  X.amb(norm(vento(seg(T_G, T_H) + .3, 5, 160, 420)), T_G, T_H, -31); X.amb(norm(motor(seg(T_H, T_I) + .3, 58, 3)), T_H, T_I, -25); X.amb(norm(vento(seg(T_H, T_J) + .3, 6, 300, 1200)), T_H, T_J, -24); X.amb(norm(vento(seg(T_L, NQ) + .3, 8)), T_L, NQ, -29);
  // A e B: vira e despenca tudo
  X(passa(1.3, .55, 200, 1500, .8, 1), 2, -9); X(baque(.6, 48, 1), CABECA, -8); X(espanto(1.0, 2), T_B + 2, -17); for (int i = 0; i < 5; i++) X(baque(.3, 90 + 14 * i, i + 3), T_B + 20 + i * 5, -17, i % 2 ? .35 : -.35);
  X(zunido(.4, 500, 1900, 2), T_C + 4, -17); X(tinido(2400), T_C + 20, -17);
  X(passa(1.2, .5, 260, 1200, .8, 4), T_D + 2, -16);
  // E: porta, susto, ordem
  X(baque(.5, 62, 8), INVADE - 2, -7); X(baque(.25, 150, 9), INVADE - 1, -12); X(espanto(.6, 5), INVADE + 3, -20); X(baque(.5, 44, 10), JOGA, -10);
  X(passa(1.5, .8, 160, 900, .8, 6), T_F + 4, -13); X(pop(500, 1500), PRESID + 8, -13);
  // G: o combustivel acaba, bipe cada vez mais perto
  for (int q = SOQUE + 2, d = 12; q < T_H - 2; q += d, d = max(6, d - 1)) X(tinido(1500, .16, q), q, -18, -.3);
  // H e I: a volta
  X(passa(1.6, .7, 180, 1900, .8, 9), GIRA - 16, -7); X(baque(.8, 42, 12), GIRA, -6); X(zunido(.5, 400, 2200, 7), NOAR, -16); X(passa(1.1, .5, 240, 1500, .8, 11), T_I - 2, -12);
  X(assobio_cai(.6), CAI_ - 8, -20, .2); X(baque(.5, 58, 13), CAI_ + 14, -8, .2); X(tinido(3000), CAI_ + 18, -17, .3); X(tinido(2300), CAI_ + 25, -19, -.2);
  // J: pouso e festa
  X(freada(.7, 1), POUSA, -15); X(baque(.5, 50, 14), POUSA, -9); X(viva(1.6, 3), VIVOS - 8, -15); X(aplauso(1.3, 4), VIVOS - 4, -19);
  // K: o contador de anos
  for (int q = AGRADECE; q < ANOS + 4; q += 3) X(pop(700, 900), q, -25, q % 2 ? .2 : -.2); X(tinido(1900, 1.0), ANOS + 5, -15);
  // musica
  auto toca = [&](int q0, int n, const vector<const char*>& B, const vector<const char*>& A, double v, int perc) { auto& m = M.musica(15, q0); for (int i = 0; i < n; i++) { int c = (i / 4) % int(B.size()); m.toca("baixo", baixo, i, B[c], .6, .9, -13 + v); m.ac("dedo", pizz, i + .5, A[c], .3, como(.8, -17 + v, .2)); if (perc) m.toca("perc", bumbo, i, {}, 0, i % 2 ? .5 : .8, -16 + v); if (perc > 1) m.toca("perc", bumbo, i + .5, {}, 0, .45, -19 + v); } return &m; };
  toca(0, T_C / 15, {"D3", "Bb2"}, {"D4 F4 A4", "D4 F4 Bb4"}, 1, 2);                       // ja comeca a correr
  toca(T_D, max(1, (INVADE - T_D) / 15), {"F2", "C3"}, {"F4 A4 C5", "E4 G4 C5"}, 0, 1);      // Brasil, 1988: leve
  toca(INVADE, max(1, (T_G - INVADE) / 15), {"D3", "Bb2"}, {"D4 F4 A4", "D4 F4 Bb4"}, 0, 1);
  toca(T_G, max(1, (GIRA - 8 - T_G) / 15), {"D3", "Eb3", "D3", "A2"}, {"D4 F4 A4", "Eb4 G4 Bb4", "D4 F4 A4", "E4 G4 A4"}, 1, 2);   // para antes da volta
  auto* f = toca(T_J, max(4, (T_K - T_J) / 15), {"F2", "C3"}, {"F4 A4 C5", "E4 G4 C5"}, 2, 1); f->mel("sopro", assobio, 1, "C5:.5! F5:.5 A5:1! G5:.5 F5:.5 C5:1!", como(1, -19, .15, -10), 1);
  auto& h = M.musica(15, T_L); h.ac("cordas", arco, 0, "D3 A3 F4", 4, como(.6, -17)); h.ac("cordas", arco, 4, "Bb2 F3 D4", max(2., (NQ - T_L) / 15. - 4), como(.7, -16)); h.mel("sopro", assobio, 0, "A4:1! D5:1! F5:1.5! E5:.5 D5:2!", como(1, -21, .15, -9), 1);
}
}  // namespace audio
