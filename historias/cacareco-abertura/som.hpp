// som.hpp : suspense de pizzicato, assobio que cai e o baque da rinoceronte.
#pragma once
#include <som.hpp>
namespace audio {
inline void som(Mesa& M) {
  M.pancadas = {{QR + 4, 6, .9}}; M.cam = -14; auto& X = M.X; X(pop(420, 1200), 6, -17, -.2);
  X(assobio_cai(.55, 1700, 480), QR - 13, -21, .15); X(baque(.6, 48, 5), QR + 4, -7); X(espanto(.8), QR + 6, -18); X(tinido(), QR + 6, -21, .2); X(baque(.4, 55, 3), QR + 30, -14);
  auto& m = M.musica(15, 0); const char* B[] = {"C3", "G2", "Ab2", "G2"}; const char* A[] = {"Eb4 G4", "D4 G4", "C4 Eb4", "B3 D4"};
  for (int i = 0; i < 4; i++) { m.toca("baixo", baixo, i, B[i], .6, .9, -13); m.ac("dedo", pizz, i + .5, A[i], .3, como(.8, -17, .2)); }
}
}  // namespace audio
