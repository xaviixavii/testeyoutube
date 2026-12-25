// som.hpp : musica e efeitos por codigo. Cada efeito cai no quadro da acao.
#pragma once
#include <som.hpp>
namespace audio {
inline void som(Mesa& M) {
  M.pancadas = {{621, 6, .9}}; M.cam = -14; auto& X = M.X;
  X.amb(norm(vento(5, 1)), 0, 260, -30); X.amb(norm(vento(5, 4)), 242, 443, -29); X.amb(norm(vento(5, 7)), 638, 832, -30);
  for (int q : {66, 87}) X(baque(.45, 52, 1), q, -11);                                        // a rinoceronte pousa
  X(pop(420, 1200), 8, -17); X(baque(.35, 70, 2), 106, -16);
  X(pop(500, 1400), 284, -13, -.3); X(tinido(), 286, -20, -.3);                                // a ideia
  for (int q = 296; q < 338; q += 8) X(passo(), q, -15, .4); for (int q : {349, 395}) X(baque(.4, 55, 3), q, -13, .2);
  for (int q = 410; q < 440; q += 7) X(pop(300 + q % 5 * 40, 520), q, -21, q % 2 ? -.3 : .3);
  for (int i = 0; i < 6; i++) X(estalo(700, 3000), 466 + i * 8, -19, i % 2 ? .2 : -.2); for (int q = 500; q < 578; q += 5) X(estalo(900, 3600), q, -24, q % 2 ? .3 : -.3);
  X(viva(1.6), 579, -17); X(madeira(), 621, -7); X(baque(.6, 48, 5), 621, -7);
  for (int q : {687, 727, 793, 817}) X(baque(.4, 52, 6), q, -13); X(aplauso(2.0), 778, -17); X(viva(1.8), 782, -17);
  auto toca = [&](int q0, int n, const vector<const char*>& B, const vector<const char*>& A, double v, bool cheia) { auto& m = M.musica(15, q0); for (int i = 0; i < n; i++) { int c = (i / 4) % int(B.size()); m.toca("baixo", baixo, i, B[c], .6, .9, -13 + v); m.ac("dedo", pizz, i + .5, A[c], .3, como(.8, -17 + v, .2)); if (cheia) m.toca("perc", bumbo, i, {}, 0, i % 2 ? .5 : .8, -16 + v); } return &m; };
  auto* a = toca(0, 40, {"C3", "F2", "G2", "C3"}, {"E4 G4 C5", "F4 A4 C5", "F4 G4 B4", "E4 G4 C5"}, 0, true);
  a->mel("sopro", assobio, 0, "G4:.5! G4:.25 G4:.25 C5:1! E5:.5 C5:.5 G5:1! F5:.5 D5:.5 C5:1 A4:.5 C5:.5 F5:1! E5:.5 D5:.5 C5:1!", como(1, -20, .15, -10), 1);
  toca(434, 12, {"A2", "F2", "G2"}, {"E4 A4 C5", "F4 A4 C5", "D4 G4 B4"}, 1, true);           // a urna enche. Antes do carimbo, silencio
  auto* f = toca(647, 12, {"C3", "F2", "G2"}, {"E4 G4 C5", "F4 A4 C5", "F4 G4 B4"}, 1.5, true);
  f->mel("sopro", assobio, 4, "C5:1! E5:.5 C5:.5 G5:1! F5:.5 D5:.5 B4:.5 D5:.5 G5:1! C5:1!", como(1, -19, .15, -10), 1);
}
}  // namespace audio
