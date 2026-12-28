// som.hpp : musica e efeitos por codigo: a madeira que range, a terra que cospe, o sino, o fogo, o caminhao e os gritos. Tudo marcado pelos nomes de tempos.hpp.
#pragma once
#include <som.hpp>
#include "tempos.hpp"
namespace audio {
inline Som caixinha(double m, double d, double v, const Op& o) { return celesta(m + .12 * std::sin(m * 3.1), d, v, o); }
/// tronco a ranger
inline Som range_(double d, double f, int sem) { return norm(gera(d, [=](double t) { double r = f * (1 + .5 * t / d + .25 * std::sin(t * 9 + sem)), p = std::fmod(t * r, 1.); return std::exp(-p * 9) * std::sin(2 * PI * (330 + 40 * sem) * p / r * 6) * std::min(1., std::min(t * 9, (d - t) * 7)); })); }
/// grito distante, sem palavras
inline Som grito_(double d, double f) { return norm(gera(d, [=](double t) { double u = t / d, w = f * (1 + .35 * std::sin(PI * u) + .02 * std::sin(2 * PI * 6 * t)), a = std::pow(std::sin(PI * u), .6); return a * (std::sin(2 * PI * w * t) + .6 * std::sin(4 * PI * w * t + 1) + .35 * std::sin(6 * PI * w * t)); })); }
inline void som(Mesa& M) {
  M.pancadas = {{ABRACA - 2, 6, .9}, {MORTO, 6, .9}, {T_D + 10, 5, .8}, {NEM, 7, 1.}, {CUSPIU - 4, 9, 1.}, {T_K + 6, 5, .8}}; M.cam = -14; auto& X = M.X; auto seg = [](int a, int b) { return (b - a) / 30. + .3; };
  auto pes = [&](double a, double b, double g, int sem, double B = 11) { int i = 0; for (double q = a; q < b; q += B, i++) X(passo(sem + i % 5, 150 + 30 * (i % 3)), q, g, i % 2 ? .18 : -.18); };
  auto coracao = [&](double a, double b, double p0, double p1, double g) { double q = a; int i = 0; while (q < b) { X(baque(.26, 54, i), q, g); X(baque(.22, 48, i + 9), q + 5, g - 3); q += p0 + (p1 - p0) * (q - a) / (b - a); i++; } };
  // ambientes
  X.amb(norm(vento(seg(0, T_D), 3)), 0, T_D, -25); X.amb(norm(vento(seg(T_D, T_E), 4, 120, 420)), T_D, T_E, -24); X.amb(norm(crepita(seg(T_E, T_F), 60, 3)), T_E, T_F, -27); X.amb(norm(vento(seg(T_F, T_G), 6, 180, 900)), T_F, T_G, -21); X.amb(norm(vento(seg(T_G, T_J), 5, 150, 520)), T_G, T_J, -29); X.amb(norm(crepita(seg(T_K, T_L), 90, 8)), T_K, T_L, -19); X.amb(norm(motor(seg(T_L, T_M), 30)), T_L, T_M, -21); X.amb(norm(vento(seg(T_M, T_O), 7, 150, 520)), T_M, T_O, -27); X.amb(norm(vento(seg(T_O, T_Q), 9)), T_O, T_Q, -23); X.amb(norm(cigarra(seg(T_Q, T_R))), T_Q, T_R, -30); X.amb(norm(crepita(seg(T_R, T_P), 50, 5)), T_R, T_P, -28);
  // A: a arvore range, a mao aproxima-se, o abraco
  coracao(10, ABRACA - 10, 20, 13, -14); X(range_(.9, 24, 1), 22, -24, -.3); X(range_(.5, 40, 2), ABRACA - 16, -20, .3); X(espanto(.7, 3), ABRACA - 6, -18); X(baque(.9, 40, 1), ABRACA - 2, -6); X(madeira(210, .3, 2), ABRACA - 1, -12); X(zunido(.3, 1600, 300, 2), ABRACA - 7, -18);
  for (int i = 0; i < 4; i++) X(range_(.45, 34 + 5 * i, i), T_B + 4 + i * 13, -20, i % 2 ? .4 : -.4); X(gemido(.8, 110, 1.2, 4), T_B + 18, -25);
  X(range_(1.2, 18, 3), T_C + 14, -21); X(baque(1.0, 38, 3), MORTO, -6); X(sino(43, 3.5), MORTO, -14);
  for (int k : {T_D + 9, T_D + 24}) { X(baque(.9, 40, k), k, -8); X(norm(pf(branco(.7, k), 80, 1100).cada([](double t) { return std::exp(-t * 5); })), k, -14); }
  // E e F: a casa e a praga
  pes(T_E, MAE - 20, -18, 1); X(madeira(260, .12, 4), T_E + 26, -17); X(espanto(.6, 6), MAE - 14, -19); X(zunido(.25, 500, 1500, 3), MAE - 16, -22); X(baque(.7, 46, 4), MAE - 8, -10);
  X(norm(pf(branco(2.0, 41), 30, 420).cada([](double t) { return std::exp(-t * 1.6) * (1 + .5 * std::sin(t * 23)); })), NEM, -9); X(baque(1.1, 36, 5), NEM, -6); X(norm(pf(branco(1.4, 42), 30, 360).cada([](double t) { return std::exp(-t * 2); })), NEM + 15, -13);
  // G a I: o cemiterio
  X(sino(50, 4.0), T_G + 4, -11); X(sino(50, 3.5), T_G + 40, -14); for (int i = 0; i < 4; i++) X(range_(.25, 50, i), T_G + 12 + i * 9, -25); X(baque(.6, 48, 6), T_G + 44, -13);
  pes(T_H, T_H + 28, -18, 3); X(espanto(.7, 7), FORA - 8, -18); X(baque(.8, 44, 7), FORA - 5, -9);
  for (int q = T_I + 6, i = 0; q < CUSPIU - 16; q += 13, i++) { X(norm(pf(branco(.24, i + 20), 300, 2400).cada([](double t) { return std::exp(-t * 13); })), q, -17, i % 2 ? .4 : -.4); X(baque(.25, 70, i), q + 5, -16); }
  X(baque(.5, 34, 8), CUSPIU - 20, -14); X(baque(.5, 34, 9), CUSPIU - 12, -11); X(explode(1.5, 5), CUSPIU - 5, -9); X(baque(1.2, 34, 10), CUSPIU - 4, -5); for (int i = 0; i < 8; i++) X(baque(.18, 90 + 14 * i, i), CUSPIU + 16 + i * 4, -20, .4 * (i % 3 - 1));
  // J e K: portao fechado, inferno
  for (int i = 0; i < 6; i++) X(tinido(1500 + 260 * i, .9), T_J + 2 + i * 3, -24, .15 * (i % 3 - 1)); X(madeira(170, .3, 5), T_J + 12, -13); X(tinido(520, 1.2), T_J + 12, -17); X(baque(1.0, 38, 11), T_K + 6, -7); X(zunido(.4, 900, 200, 5), T_K - 6, -21);
  // L e M: bombeiros
  for (int i = 0; i < 3; i++) for (double d : {0., .22}) X(tinido(d > 0 ? 1180 : 1420, .5), T_L + 6 + i * 26 + d * 30, -19, .3); for (int i = 0; i < 6; i++) X(madeira(200 + 40 * (i % 3), .12, i), T_L + 9 + i * 15, -24); X(baque(.6, 48, 12), T_L + 42, -12); X(espanto(.6, 9), T_L + 42, -21);
  X(gemido(1.0, 84, 1.2, 7), T_M + 18, -21); X(baque(.9, 40, 13), T_M + 36, -9); X(espanto(.7, 10), T_M + 30, -19); pes(T_M + 32, T_N, -17, 2, 6);
  pes(T_N, T_N + 34, -19, 4); X(sino(57, 3.0), NOME - 4, -15); X(tinido(1900, .9), NOME - 4, -23, .3);
  // O: os gritos
  pes(T_O, GRITO - 14, -18, 1); X(grito_(1.5, 420), GRITO - 14, -21, .35); X(grito_(1.3, 520), GRITO + 6, -25, .5); X(baque(.9, 40, 14), GRITO - 12, -9);
  pes(T_Q + 30, PERTO - 8, -18, 5, 12); X(range_(.6, 26, 4), PERTO - 28, -20, .2); X(baque(.7, 42, 15), PERTO - 24, -11); coracao(PERTO - 14, T_R - 6, 15, 11, -14);
  for (int i = 0; i < 7; i++) X(range_(.22, 60 + 6 * i, i), SECA - 26 + i * 4, -20, i % 2 ? .3 : -.3); X(baque(.9, 40, 16), SECA, -8); X(madeira(240, .25, 6), SECA, -14);
  // P: o anel. O que soa depois de NQ e dobrado sobre o comeco (anel.sh)
  const int Z = NQ; X.amb(norm(vento(seg(T_P, Z + 9), 3)), T_P, Z + 9, -25); X(range_(.8, 22, 5), T_P + 16, -23, -.3); X(range_(.6, 26, 6), Z - 36, -24, .2);
  // musica: re menor, 15 quadros por batida
  typedef vector<const char*> Ns; auto& U = M.musica(15, 0); auto roda_ = [&](int q0, int q1, const Ns& B, const Ns& A, double v, int perc, bool cordas = false) { int n = max(1, (q1 - q0) / 15); auto& m = U; const double o = q0 / 15.; for (int i = 0; i < n; i++) { int c = (i / 4) % int(B.size()); if (i % 2 == 0) m.toca("baixo", baixo, o + i, B[size_t(c)], 1.4, .9, -14 + v); m.ac("dedo", pizz, o + i + .5, A[size_t(c)], .35, como(.7, -18 + v, .2), .02); if (perc) m.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -15 + v); if (perc > 1) { m.toca("perc", bumbo, o + i + .5, {}, 0, .35, -19 + v); m.toca("perc", bumbo, o + i + .75, {}, 0, .3, -21 + v); } } if (cordas) for (int i = 0; i + 3 < n; i += 4) m.ac("cordas", arco, o + i, A[size_t((i / 4) % int(A.size()))], 3.8, como(.5, -19 + v)); };
  const Ns B0{"D2", "Bb1", "G2", "A2"}, A0{"D4 F4 A4", "D4 F4 Bb4", "D4 G4 Bb4", "C#4 E4 A4"}; auto mel = [&](int q0, const char* t, double v = -17) { U.mel("cel", caixinha, q0 / 15., t, como(1, v), 0); };
  auto cordas = [&](int q0, int q1, const char* n, double g) { U.ac("cordas", arco, q0 / 15., n, max(2., (q1 - q0) / 15. - .2), como(.7, g)); };
  roda_(0, ABRACA - 6, {"D2", "Bb1"}, {"D4 F4 A4", "D4 F4 Bb4"}, 1, 2); mel(0, "A5:.5! Bb5:.5 A5:.5 F5:.5 E5:.5 F5:.5 D5:.5 E5:.5", -19); cordas(ABRACA - 4, T_B, "D3 Eb3 A3", -14);
  roda_(T_B, T_C, {"D2"}, {"D4 Eb4 A4"}, 2, 2, true); cordas(T_C, MORTO - 4, "D2 A2", -18); mel(T_C + 6, "D6:1! C#6:1 D6:.5 A5:.5", -20); cordas(MORTO, T_E, "D2 G#2 D3 F3", -14); roda_(T_D, T_E, {"D2"}, {"D4 F4 Ab4"}, 2, 2);
  roda_(T_E, T_F, B0, A0, 0, 1, true); mel(T_E, "A5:.5! D6:.5 F6:.5 E6:.5 D6:1! C#6:.5 D6:.5", -20); cordas(T_F, NEM - 4, "Bb1 F2 D3", -17); roda_(NEM, T_G, {"D2"}, {"D4 F4 Ab4"}, 2, 2); cordas(NEM, T_G, "D2 Ab2 D3 F3", -14);
  cordas(T_G, T_H, "D2 A2 F3", -15); mel(T_G + 10, "D6:1! C#6:.5 D6:.5 A5:1! F5:1", -19); roda_(T_H, T_I, {"G2", "A2"}, {"D4 G4 Bb4", "C#4 E4 A4"}, 0, 1); cordas(FORA - 5, T_I, "D3 G#3 B3", -15);
  roda_(T_I, CUSPIU - 8, B0, A0, 1, 2, true); mel(T_I, "F6:.5! E6:.5 D6:.5 E6:.5 F6:.5! E6:.5 D6:.5", -20); roda_(CUSPIU - 4, T_J, {"D2"}, {"D4 Eb4 A4"}, 2, 2, true);
  U.ac("cordas", arco, T_J / 15., "F3 A3 C4 F4", 3, como(.7, -15)); mel(T_J, "C6:.25! F6:.25 A6:.5 C7:.5! A6:.5 F6:.5", -18); roda_(T_K, T_L, {"D2", "Eb2"}, {"D4 F4 Ab4", "Eb4 G4 Bb4"}, 2, 2, true);
  roda_(T_L, T_M, {"D2", "G2", "Bb1", "A2"}, {"D4 F4 A4", "D4 G4 Bb4", "D4 F4 Bb4", "C#4 E4 A4"}, 2, 2, true); mel(T_L, "D6:.5! D6:.25 D6:.25 F6:.5 D6:.5 A6:.5! G6:.5 F6:.5 E6:.5", -20); cordas(T_M, T_N, "D2 A2 Eb3", -14); roda_(T_M + 30, T_N, {"D2"}, {"D4 Eb4 A4"}, 2, 2);
  roda_(T_N, T_O, {"Bb1", "F2"}, {"D4 F4 Bb4", "C4 F4 A4"}, 0, 1, true); mel(T_N, "F6:.5! D6:.5 Bb5:.5 D6:.5 A6:1! F6:1", -19); cordas(T_O, GRITO - 14, "D2 A2", -17); cordas(GRITO - 14, T_Q, "D3 Eb3 G#3", -15);
  roda_(T_Q, PERTO - 28, {"D2", "G2"}, {"D4 F4 A4", "D4 G4 Bb4"}, -1, 1); mel(T_Q, "A5:.5! D6:.5 E6:.5 F6:.5 E6:1! D6:1", -20); cordas(PERTO - 26, T_R, "D2 G#2 D3", -15);
  roda_(T_R, T_P, B0, A0, 1, 2, true); mel(T_R, "D6:1! F6:1 E6:.5! D6:.5 A5:1", -19);
  { int n = max(2, (NQ - T_P) / 15); auto& t = U; const double o = NQ / 15. - n; t.ac("cordas", arco, o, "D3 A3 F4", n + .6, como(.6, -16)); for (int i = 0; i < n; i++) { double k = -5 + 6. * i / n; if (i % 2 == 0) t.toca("baixo", baixo, o + i, i < n / 2 ? "G2" : "A2", 1.4, .9, -13 + k); t.ac("dedo", pizz, o + i + .5, i < n / 2 ? "D4 G4 Bb4" : "C#4 E4 A4", .35, como(.7, -17 + k, .2), .02); t.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -14 + k); if (i > 0) { t.toca("perc", bumbo, o + i + .5, {}, 0, .35, -18 + k); t.toca("perc", bumbo, o + i + .75, {}, 0, .3, -20 + k); } } mel(NQ - 60, "D6:.5 E6:.5 F6:.5 E6:.5 D6:.5 C#6:.5 D6:.5 E6:.5", -20); }
}
}  // namespace audio
