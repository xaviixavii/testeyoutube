// som.hpp : musica e efeitos por codigo: os passos nas telhas, a respiracao, o pisao, o coracao e o aparelho do sono. Tudo marcado pelos nomes de tempos.hpp.
#pragma once
#include <som.hpp>
#include "tempos.hpp"
namespace audio {
inline Som caixinha(double m, double d, double v, const Op& o) { return celesta(m + .12 * std::sin(m * 3.1), d, v, o); }
/// tronco a ranger
inline Som range_(double d, double f, int sem) { return norm(gera(d, [=](double t) { double r = f * (1 + .5 * t / d + .25 * std::sin(t * 9 + sem)), p = std::fmod(t * r, 1.); return std::exp(-p * 9) * std::sin(2 * PI * (330 + 40 * sem) * p / r * 6) * std::min(1., std::min(t * 9, (d - t) * 7)); })); }
/// respiracao de quem dorme
inline Som sopro_(double d, int sem, double lo = 180, double hi = 900) { return norm(pf(branco(d, sem), lo, hi).cada([=](double t) { double u = t / d; return std::pow(std::sin(PI * u), 1.6); })); }
/// passo em telha de barro: baque seco e a telha a mexer
inline Som telha_(int sem) { return norm(pf(branco(.16, 60 + sem), 700, 3600).cada([](double t) { return std::exp(-t * 34); })); }
/// apito curto do aparelho
inline Som bipe_(double f) { return norm(gera(.12, [=](double t) { return std::sin(2 * PI * f * t) * std::min(1., std::min(t * 90, (.12 - t) * 60)); })); }
inline void som(Mesa& M) {
  M.pancadas = {{PISA, 9, 1.}, {PISA + 14, 6, .8}, {PISA + 28, 5, .7}, {T_E + 11, 6, .9}, {T_J + 23, 7, .9}}; M.cam = -14; auto& X = M.X; auto seg = [](int a, int b) { return (b - a) / 30. + .3; };
  auto pes = [&](double a, double b, double g, int sem, double B = 11) { int i = 0; for (double q = a; q < b; q += B, i++) X(passo(sem + i % 5, 150 + 30 * (i % 3)), q, g, i % 2 ? .18 : -.18); };
  auto coracao = [&](double a, double b, double p0, double p1, double g) { double q = a; int i = 0; while (q < b) { X(baque(.26, 54, i), q, g); X(baque(.22, 48, i + 9), q + 5, g - 3); q += p0 + (p1 - p0) * (q - a) / (b - a); i++; } };
  auto pisada = [&](double q, double g, int i) { X(telha_(i), q, g, -.5 + .12 * i); X(baque(.30, 62, i + 20), q, g + 2, -.4 + .1 * i); X(range_(.22, 46 + 4 * i, i), q + 3, g - 7, -.4 + .1 * i); };
  // ambientes
  X.amb(norm(vento(seg(0, T_C), 3)), 0, T_C, -27); X.amb(norm(vento(seg(T_C, T_F), 4, 120, 420)), T_C, T_F, -26); X.amb(norm(vento(seg(T_F, T_G), 5, 150, 520)), T_F, T_G, -29); X.amb(norm(crepita(seg(T_G, T_I), 50, 5)), T_G, T_I, -28); X.amb(norm(vento(seg(T_J, T_M), 6, 180, 900)), T_J, T_M, -26); X.amb(norm(crepita(seg(T_N, T_P), 50, 8)), T_N, T_P, -28);
  // A: os passos no telhado (os mesmos quadros do po em cena_A)
  for (int k = 0; k < 7; k++) { double q = APAGA + 16 + k * 14; if (q >= 0 && q < NAO - 8) pisada(q, -11 + .5 * k, k); if (q < 0) pisada(q + NQ, -12, k); }
  X(sopro_(1.1, 3), 8, -25); X(espanto(.7, 3), NAO - 26, -20); X(baque(.9, 44, 1), NAO - 2, -9); X(tinido(1700, .8), NAO - 2, -24);
  // B: as unhas na telha, o olho
  for (int i = 0; i < 4; i++) X(range_(.20, 90 + 14 * i, i), T_B + 2 + i * 5, -21, i % 2 ? .4 : -.4); X(baque(1.0, 38, 2), T_B + 12, -9); X(gemido(1.0, 92, 1.2, 4), T_B + 24, -23); X(espanto(.6, 5), T_B + 34, -20);
  // C: ela desce e pisa
  X(sopro_(1.2, 7), T_C + 2, -23); X(range_(1.1, 20, 3), T_C + 12, -21); X(zunido(.3, 1700, 260, 2), PISA - 9, -14); for (int k = 0; k < 3; k++) { X(baque(1.0 - .2 * k, 38 + 3 * k, k + 3), PISA + 14 * k, -5 - 2 * k); X(madeira(190, .25, k + 2), PISA + 14 * k, -14 - k); } for (int i = 0; i < 6; i++) X(telha_(i + 8), PISA + 2 + i * 4, -17, .3 * (i % 3 - 1));
  // D: so o coracao e o ar preso
  coracao(T_D + 2, T_E - 4, 17, 11, -11); X(sopro_(1.0, 9, 300, 1500), T_D + 26, -21); X(sopro_(.8, 10, 300, 1500), VOZ + 6, -20); X(gemido(.9, 150, 1.1, 6), VOZ + 14, -26);
  X(baque(1.1, 36, 9), T_E + 11, -7); X(sino(43, 3.5), T_E + 11, -14); X(gemido(1.2, 80, 1.25, 7), T_E + 14, -21);
  // F: a rua
  pes(T_F, T_G, -20, 2); X(sino(57, 3.2), T_F + 6, -18, -.3); X(range_(.25, 80, 5), T_F + 126, -21, .3); X(range_(.25, 95, 6), T_F + 134, -21, .3); X(tinido(1400, .8), ESCOLHE - 4, -19); X(baque(.8, 44, 10), ESCOLHE - 4, -11); X(espanto(.5, 8), ESCOLHE + 6, -21);
  // G e H: a cozinha
  for (int q = T_G + 4, i = 0; q < CHEIA - 10; q += 10, i++) X(tinido(1900 + 140 * (i % 3), .25), q, -23, i % 2 ? .2 : -.2); X(baque(.6, 60, 11), CHEIA - 5, -11); X(range_(.5, 24, 6), CHEIA + 6, -22); X(madeira(300, .15, 6), T_H + 17, -16); X(tinido(1500, .6), T_H + 24, -23);
  // I: o aparelho
  for (int q = T_I + 4, i = 0; q < T_J - 4; q += q > MENTE ? 13 : 24, i++) X(bipe_(q > MENTE ? 1180 : 880), q, -25, .4); X(tinido(1800, 1.0), SONO - 5, -20); X(baque(.6, 50, 12), MENTE - 4, -13); X(baque(.6, 44, 13), CORPO - 4, -12);
  X(zunido(.3, 1400, 260, 4), T_J + 13, -17); X(baque(1.0, 38, 14), T_J + 23, -7); X(madeira(180, .25, 8), T_J + 23, -15); X(gemido(1.3, 190, 1.15, 9), T_K + 4, -25); for (int i = 0; i < 4; i++) X(range_(.25, 60 + 8 * i, i), T_K + 26 + i * 5, -19, i % 2 ? .3 : -.3);
  X(bipe_(990), T_M + 8, -21); X(tinido(1700, .9), T_M + 22, -20); X(bipe_(660), COSTAS - 26, -20); X(baque(.9, 40, 15), COSTAS - 4, -9); X(madeira(300, .15, 9), T_N + 6, -15); X(tinido(2000, .9), T_N + 6, -21);
  // P: o anel. A luz apaga-se e os passos comecam (o resto cai sobre o comeco: anel.sh)
  const int Z = NQ; X.amb(norm(vento(seg(T_P, Z + 9), 3)), T_P, Z + 9, -27); X(sopro_(1.2, 12), T_P + 20, -24); X(tinido(2400, .12), LUZ_ - 1, -17); X(baque(.2, 90, 16), LUZ_ - 1, -15);
  // musica: re menor, 15 quadros por batida
  typedef vector<const char*> Ns; auto& U = M.musica(15, 0); auto roda_ = [&](int q0, int q1, const Ns& B, const Ns& A, double v, int perc, bool cordas = false) { int n = max(1, (q1 - q0) / 15); auto& m = U; const double o = q0 / 15.; for (int i = 0; i < n; i++) { int c = (i / 4) % int(B.size()); if (i % 2 == 0) m.toca("baixo", baixo, o + i, B[size_t(c)], 1.4, .9, -14 + v); m.ac("dedo", pizz, o + i + .5, A[size_t(c)], .35, como(.7, -18 + v, .2), .02); if (perc) m.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -15 + v); if (perc > 1) { m.toca("perc", bumbo, o + i + .5, {}, 0, .35, -19 + v); m.toca("perc", bumbo, o + i + .75, {}, 0, .3, -21 + v); } } if (cordas) for (int i = 0; i + 3 < n; i += 4) m.ac("cordas", arco, o + i, A[size_t((i / 4) % int(A.size()))], 3.8, como(.5, -19 + v)); };
  const Ns B0{"D2", "Bb1", "G2", "A2"}, A0{"D4 F4 A4", "D4 F4 Bb4", "D4 G4 Bb4", "C#4 E4 A4"}; auto mel = [&](int q0, const char* t, double v = -17) { U.mel("cel", caixinha, q0 / 15., t, como(1, v), 0); };
  auto cordas = [&](int q0, int q1, const char* n, double g) { U.ac("cordas", arco, q0 / 15., n, max(2., (q1 - q0) / 15. - .2), como(.7, g)); };
  roda_(0, NAO - 6, {"D2", "Bb1"}, {"D4 F4 A4", "D4 F4 Bb4"}, 0, 2); mel(0, "A5:.5! Bb5:.5 A5:.5 F5:.5 E5:.5 F5:.5", -19); cordas(NAO - 3, T_B, "D3 Eb3 A3", -14);
  roda_(T_B, T_C, {"D2"}, {"D4 Eb4 A4"}, 2, 2, true); cordas(T_C, PISA - 6, "D2 A2 Eb3", -17); mel(T_C + 4, "D6:1! C#6:1 D6:.5 A5:.5", -20); cordas(PISA, T_D, "D2 G#2 D3 F3", -13); cordas(T_D, T_E, "D3 Eb3", -20);
  cordas(T_E, T_F, "D2 G#2 D3 F3", -14); roda_(T_E, T_F, {"D2"}, {"D4 F4 Ab4"}, 2, 2);
  roda_(T_F, T_G, B0, A0, 0, 1, true); mel(T_F, "A5:.5! D6:.5 F6:.5 E6:.5 D6:1! C#6:.5 D6:.5 E6:1! F6:1 E6:.5 D6:.5", -19); roda_(T_G, T_H, {"G2", "A2"}, {"D4 G4 Bb4", "C#4 E4 A4"}, 1, 2, true); mel(T_G, "D6:.25! E6:.25 F6:.5 E6:.5 D6:.5 G6:.5! F6:.5 E6:.5 D6:.5", -19);
  roda_(T_H, T_I - 6, {"Bb1"}, {"D4 F4 Bb4"}, -2, 0); mel(T_H, "F6:1! D6:1 Bb5:1", -19); roda_(T_I, T_J, B0, A0, 1, 2, true); mel(T_I, "D6:.5! A5:.5 D6:.5 F6:.5 E6:.5 A5:.5 E6:.5 G6:.5", -21);
  cordas(T_J, T_J + 20, "D2 A2", -17); cordas(T_J + 23, T_K, "D2 Ab2 D3 F3", -14); roda_(T_J + 23, T_K, {"D2"}, {"D4 F4 Ab4"}, 2, 2); cordas(T_K, T_M, "E3 F3 B3", -16); mel(T_K, "E6:.5! F6:.5 B5:.5 A5:1 F5:.5 E5:1", -17); roda_(T_K + 24, T_M, {"E2", "D2"}, {"E4 F4 B4", "D4 F4 A4"}, 0, 2);
  roda_(T_M, COSTAS - 8, B0, A0, 1, 2, true); mel(T_M, "A5:.5! D6:.5 F6:.5 E6:.5 D6:.5 E6:.5 F6:.5", -20); cordas(COSTAS - 4, T_N, "D3 G#3 B3", -14); roda_(COSTAS - 4, T_N, {"D2"}, {"D4 F4 Ab4"}, 2, 2);
  roda_(T_N, T_P, {"Bb1", "A2"}, {"D4 F4 Bb4", "C#4 E4 A4"}, 1, 1, true); mel(T_N, "F6:.5! D6:.5 Bb5:.5 D6:.5 A6:1!", -18);
  { int n = max(2, (NQ - T_P) / 15); auto& t = U; const double o = NQ / 15. - n; t.ac("cordas", arco, o, "D3 A3 F4", n + .6, como(.6, -16)); for (int i = 0; i < n; i++) { double k = -5 + 6. * i / n; if (i % 2 == 0) t.toca("baixo", baixo, o + i, i < n / 2 ? "G2" : "A2", 1.4, .9, -13 + k); t.ac("dedo", pizz, o + i + .5, i < n / 2 ? "D4 G4 Bb4" : "C#4 E4 A4", .35, como(.7, -17 + k, .2), .02); t.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -14 + k); if (i > 0) { t.toca("perc", bumbo, o + i + .5, {}, 0, .35, -18 + k); t.toca("perc", bumbo, o + i + .75, {}, 0, .3, -20 + k); } } mel(NQ - 60, "D6:.5 E6:.5 F6:.5 E6:.5 D6:.5 C#6:.5 D6:.5 E6:.5", -20); }
}
}  // namespace audio
