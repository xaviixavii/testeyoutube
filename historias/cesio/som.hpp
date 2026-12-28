// som.hpp : musica e efeitos por codigo: o brilho do po, contador Geiger, velas, onibus, estadio e demolicao. Tudo marcado pelos nomes de tempos.hpp.
#pragma once
#include <som.hpp>
#include "tempos.hpp"
namespace audio {
inline Som caixinha(double m, double d, double v, const Op& o) { return celesta(m + .12 * std::sin(m * 3.1), d, v, o); }
/// o po a brilhar: zumbido grave que respira e um fio agudo
inline Som brilho(double d, double f = 110) { return norm(gera(d, [=](double t) { double a = .6 + .4 * std::sin(2 * PI * .8 * t); return a * (std::sin(2 * PI * f * t) + .5 * std::sin(2 * PI * f * 1.503 * t) + .10 * std::sin(2 * PI * f * 12.02 * t) * (.5 + .5 * std::sin(2 * PI * 3.1 * t))) * std::min(1., std::min(t * 5, (d - t) * 5)); })); }
inline Som apito(double d, double f) { return norm(gera(d, [=](double t) { return (std::sin(2 * PI * f * t) > 0 ? 1. : -1.) * .5 * std::min(1., std::min(t * 200, (d - t) * 200)); })); }
inline void som(Mesa& M) {
  M.pancadas = {{T_C + 2, 5, .8}, {DISPARA, 7, 1.}, {RAD, 6, .9}, {CAI + 14, 8, 1.}}; M.cam = -14; auto& X = M.X; auto seg = [](int a, int b) { return (b - a) / 30. + .3; };
  auto pes = [&](double a, double b, double g, int sem, double B = 11) { int i = 0; for (double q = a; q < b; q += B, i++) X(passo(sem + i % 5, 150 + 30 * (i % 3)), q, g, i % 2 ? .18 : -.18); };
  auto geiger = [&](int a, int b, double p0, double p1, double g) { double q = a; int i = 0; while (q < b) { double u = (q - a) / double(b - a), p = p0 + (p1 - p0) * u; X(estalo(1900 + 500 * (i % 3), 5200), q, g, .15 * (i % 3 - 1)); q += max(.5, p * (.45 + .55 * std::fabs(std::sin(i * 2.7 + 1)) * 2)); i++; } };
  // ambientes
  X.amb(brilho(seg(0, T_C)), 0, T_C, -27); X.amb(norm(vento(seg(T_D, T_E), 3)), T_D, T_E, -26); X.amb(norm(gente_(seg(T_E, T_F), 8, 2)), T_E, T_F, -35); X.amb(norm(vento(seg(T_F, T_G), 5, 150, 520)), T_F, T_G, -29); X.amb(brilho(seg(T_F, T_H), 116), T_F, T_H, -28); X.amb(brilho(seg(T_I, T_J), 104), T_I, T_J, -28); X.amb(norm(motor(seg(T_J, T_K), 26)), T_J, T_K, -21); X.amb(norm(gente_(seg(T_M, T_N), 40, 5)), T_M, T_N, -23); X.amb(norm(motor(seg(T_N, T_O), 34)), T_N, T_O, -24); X.amb(norm(vento(seg(T_O, T_P), 9, 160, 520)), T_O, T_P, -25);
  // A: a mao aproxima-se, "nao encosta!"
  X(tinido(2100, .8), 8, -27, .2); for (int i = 0; i < 4; i++) { X(baque(.26, 54, i), 14 + i * 19, -15 + i); X(baque(.22, 48, i + 9), 19 + i * 19, -18 + i); } X(espanto(.7, 3), PARA - 6, -18); X(baque(.8, 42, 1), PARA - 4, -7); X(zunido(.3, 1600, 300, 2), PARA - 2, -17);
  // B: esfregam o po
  for (int i = 0; i < 7; i++) { X(passa(.35, .5, 1800, 5200, .5, i), T_B + 14 + i * 12, -26, i % 2 ? .3 : -.3); X(tinido(1900 + 260 * (i % 4), .5), T_B + 18 + i * 12, -27, i % 2 ? -.3 : .3); }
  // C: quatro velas
  X(sino(45, 4.0), T_C + 2, -11); for (int i = 0; i < 4; i++) { X(baforada(.16, i + 3), T_C + 12 + i * 7, -17, -.4 + i * .27); X(baque(.5, 50 - i * 3, i), T_C + 12 + i * 7, -13); }
  pes(T_D, T_D + 44, -18, 1); X(tinido(520, 1.4), T_D + 38, -20); X(pop(500, 800), T_D + 50, -18);
  X(madeira(300, .1, 2), T_E + 4, -20); pes(T_E, T_E + 40, -18, 3); for (int i = 0; i < 6; i++) X(tinido(2300 + 300 * (i % 3), .5), T_E + 52 + i * 3, -21, .2); X(baque(.4, 60, 4), T_E + 44, -14);
  pes(T_F, AZUL - 10, -17, 5); X(espanto(.7, 5), AZUL - 8, -18); X(baque(.7, 46, 5), AZUL - 6, -10); X(zunido(.6, 300, 1300, 6), LEVA - 6, -20); pes(LEVA + 8, T_G, -18, 2, 9);
  X(pop(600, 900), T_G + 8, -16); X(tinido(2100, .6), T_G + 18, -19, .3); X(pop(700, 1050), T_G + 30, -16); X(tinido(2500, .6), T_G + 40, -19, -.3);
  for (int i = 0; i < 4; i++) X(norm(pf(branco(.22, i + 20), 300, 1500)), T_H + 12 + i * 21 + (i % 2) * 5, -23, i % 2 ? .4 : -.4); X(baque(.8, 40, 6), T_H + 4, -10);
  X(sino(57, 3.0), T_I + 14, -17); X(baque(.6, 46, 7), PO_Q - 6, -10); X(pop(420, 700), PO_Q - 4, -17);
  X(freada(.35, 5), T_J + 4, -24); for (int i = 0; i < 6; i++) { X(baque(.26, 54, i), T_J + 14 + i * 20, -14); X(baque(.22, 48, i + 9), T_J + 19 + i * 20, -17); }
  // K e L: o contador
  geiger(T_K, DISPARA - 8, 9, 5, -19); geiger(DISPARA - 8, T_L, 1.6, 1.3, -19); X(apito(1.0, 1480), DISPARA + 2, -31); X(espanto(.7, 8), DISPARA, -18); X(baque(1.0, 38, 8), DISPARA, -6); for (int i = 0; i < 3; i++) X(estalo(500, 1500), DEFEITO + i * 8, -14);
  geiger(T_L, T_M, 1.2, .9, -20); for (int q = T_L + 4; q < T_M - 4; q += 8) X(apito(.10, 1480), q, -28); X(baque(1.1, 36, 9), RAD - 20, -8); X(baque(1.1, 34, 10), RAD, -5);
  geiger(T_M + 6, T_N, 8, 5, -25); X(baque(.6, 46, 11), CEM, -11);
  X(norm(pf(branco(1.5, 31), 60, 900).cada([](double t) { return std::exp(-t * 2.2); })), CAI + 12, -10); X(baque(1.1, 34, 12), CAI + 14, -5); for (int i = 0; i < 9; i++) X(madeira(240 + 70 * (i % 4), .12, i), CAI + 2 + i * 4, -17, .3 * (i % 3 - 1));
  X(sino(50, 4.0), T_O + 2, -13); X(sino(57, 3.5), AVISO + 6, -17);
  // P: o anel. A mao volta a aproximar-se. O que soa depois de NQ e dobrado sobre o comeco (anel.sh)
  const int Z = NQ; X.amb(brilho(seg(T_P, Z + 9)), T_P, Z + 9, -27); X(tinido(1900, .8), T_P + 10, -24, -.2); X(zunido(.7, 260, 1300, 12), Z - 18, -27);
  // musica: re menor, 15 quadros por batida
  typedef vector<const char*> Ns; auto& U = M.musica(15, 0); auto roda_ = [&](int q0, int q1, const Ns& B, const Ns& A, double v, int perc, bool cordas = false) { int n = max(1, (q1 - q0) / 15); auto& m = U; const double o = q0 / 15.; for (int i = 0; i < n; i++) { int c = (i / 4) % int(B.size()); if (i % 2 == 0) m.toca("baixo", baixo, o + i, B[size_t(c)], 1.4, .9, -14 + v); m.ac("dedo", pizz, o + i + .5, A[size_t(c)], .35, como(.7, -18 + v, .2), .02); if (perc) m.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -15 + v); if (perc > 1) { m.toca("perc", bumbo, o + i + .5, {}, 0, .35, -19 + v); m.toca("perc", bumbo, o + i + .75, {}, 0, .3, -21 + v); } } if (cordas) for (int i = 0; i + 3 < n; i += 4) m.ac("cordas", arco, o + i, A[size_t((i / 4) % int(A.size()))], 3.8, como(.5, -19 + v)); };
  const Ns B0{"D2", "Bb1", "G2", "A2"}, A0{"D4 F4 A4", "D4 F4 Bb4", "D4 G4 Bb4", "C#4 E4 A4"}; auto mel = [&](int q0, const char* t, double v = -17) { U.mel("cel", caixinha, q0 / 15., t, como(1, v), 0); };
  auto cordas = [&](int q0, int q1, const char* n, double g) { U.ac("cordas", arco, q0 / 15., n, max(2., (q1 - q0) / 15. - .2), como(.7, g)); };
  roda_(0, PARA - 6, {"D2", "Bb1"}, {"D4 F4 A4", "D4 F4 Bb4"}, 1, 2, true); mel(0, "A5:.5! D6:.5 F6:.5 E6:.5 D6:1! C#6:.5 D6:.5", -19); cordas(PARA - 4, T_B, "D3 Eb3 A3", -14);
  roda_(T_B, T_C, {"D2", "G2"}, {"D4 F4 A4", "D4 G4 Bb4"}, 0, 1); mel(T_B, "F6:.5! E6:.5 D6:.5 A5:.5 Bb5:1! A5:.5 G5:.5 A5:1", -18); cordas(T_C, T_D, "D2 A2 F3", -15);
  roda_(T_D, T_F, B0, A0, 1, 2, true); mel(T_D + 30, "D6:.5! A5:.5 F5:.5 A5:.5 Bb5:1! A5:1", -20);
  cordas(T_F, AZUL - 6, "D2 A2", -18); cordas(AZUL - 6, T_G, "D3 F3 A3 E4", -16); mel(AZUL - 6, "A5:.5! D6:.5 E6:.5 F6:1! E6:.5 D6:.5 A6:1", -17);
  roda_(T_G, T_H, {"Bb1", "F2"}, {"D4 F4 Bb4", "C4 F4 A4"}, 1, 1); mel(T_G, "F6:.5! D6:.5 F6:.5 Bb6:.5 A6:.5! F6:.5 C6:.5 F6:.5", -19);
  roda_(T_H, T_I, {"D2", "Eb2"}, {"D4 F4 Ab4", "Eb4 G4 Bb4"}, 0, 1, true); cordas(T_I, T_J, "D2 A2 F3", -16); mel(T_I + 10, "A5:1! D6:1 C#6:1! E6:1", -20);
  roda_(T_J, T_K, {"D2", "Bb1"}, {"D4 F4 A4", "D4 F4 Bb4"}, 2, 2, true); cordas(T_K, DISPARA - 2, "D2 A2", -19); cordas(DISPARA, T_L, "D3 Eb3 G#3", -15);
  roda_(T_L, T_M, {"D2"}, {"D4 Eb4 A4"}, 2, 2, true); roda_(T_M, T_O, B0, A0, 2, 2, true);
  cordas(T_O, AVISO, "D2 A2 F3", -15); cordas(AVISO, T_P, "Bb1 F3 D4 A4", -14); mel(T_O + 8, "D6:1! F6:1 E6:.5! D6:.5 A5:1 Bb5:1! D6:1 A6:1.5", -18);
  { int n = max(2, (NQ - T_P) / 15); auto& t = U; const double o = NQ / 15. - n; t.ac("cordas", arco, o, "D3 A3 F4", n + .6, como(.6, -16)); for (int i = 0; i < n; i++) { double k = -5 + 6. * i / n; if (i % 2 == 0) t.toca("baixo", baixo, o + i, i < n / 2 ? "G2" : "A2", 1.4, .9, -13 + k); t.ac("dedo", pizz, o + i + .5, i < n / 2 ? "D4 G4 Bb4" : "C#4 E4 A4", .35, como(.7, -17 + k, .2), .02); t.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -14 + k); if (i > 0) { t.toca("perc", bumbo, o + i + .5, {}, 0, .35, -18 + k); t.toca("perc", bumbo, o + i + .75, {}, 0, .3, -20 + k); } } mel(NQ - 60, "D6:.5 E6:.5 F6:.5 E6:.5 D6:.5 C#6:.5 D6:.5 E6:.5", -20); }
}
}  // namespace audio
