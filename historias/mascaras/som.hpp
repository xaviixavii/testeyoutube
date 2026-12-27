// som.hpp : musica e efeitos por codigo: caixinha de musica, cordas graves, radio e vento. Tudo marcado pelos nomes de tempos.hpp.
#pragma once
#include <som.hpp>
#include "tempos.hpp"
namespace audio {
/// caixinha de musica desafinada
inline Som caixinha(double m, double d, double v, const Op& o) { return celesta(m + .18 * std::sin(m * 3.1), d, v, o); }
/// radio sem estacao: chiado que respira e um apito que sobe e desce
inline Som estatica(double d, int s) { return norm(pf(branco(d, s), 900, 4200).cada([](double t) { return .55 + .45 * std::sin(2 * PI * 5.3 * t) * std::sin(2 * PI * .7 * t); })); }
inline Som teremim(double d, double f0, double f1) { return norm(gera(d, [=](double t) { double ph = 2 * PI * (f0 * t + (f1 - f0) * t * t / (2 * d) + 9 / (2 * PI * 5.5) * std::sin(2 * PI * 5.5 * t)); return std::sin(ph) * std::min(1., std::min(t * 6, (d - t) * 6)); })); }
inline void som(Mesa& M) {
  M.pancadas = {{ACHOU + 4, 5, .8}, {T_F + 8, 7, 1.}, {CAUSA - 4, 5, .8}}; M.cam = -14; auto& X = M.X; auto seg = [](int a, int b) { return (b - a) / 30. + .3; };
  X.amb(norm(vento(seg(0, T_C), 1, 180, 600)), 0, T_C, -27); X.amb(norm(vento(seg(T_C, T_E), 3)), T_C, T_E, -27); X.amb(norm(vento(seg(T_E, T_G), 5, 150, 520)), T_E, T_G, -25); X.amb(estatica(seg(T_G, T_H), 4), T_G, T_H, -34); X.amb(norm(gente_(seg(T_H, T_K), 14, 2)), T_H, T_K, -33); X.amb(norm(vento(seg(T_K, T_L), 8, 140, 480)), T_K, T_L, -25); X.amb(norm(vento(seg(T_M, T_P), 9, 140, 460)), T_M, T_P, -23);
  auto pes = [&](double a, double b, double g, int sem, double B = 11) { int i = 0; for (double q = a; q < b; q += B, i++) X(passo(sem + i % 5, 150 + 30 * (i % 3)), q, g, i % 2 ? .18 : -.18); };
  // A: a pancada do zero, o chumbo, e os dois vao embora
  X(baque(.7, 44, 1), 0, -16); X(tinido(1250, 1.0), 6, -21); X(tinido(900, 1.0), CHUMBO - 2, -19); X(baque(.5, 50, 2), CHUMBO - 3, -12); pes(DESCE - 6, T_B, -17, 1);
  // B: pipa, susto
  pes(T_B, ACHOU - 6, -17, 3, 7.5); X(passa(1.2, .5, 400, 1600, .6, 4), PIPA - 14, -22); X(freada(.3, 2), ACHOU - 4, -20); X(espanto(.8, 3), ACHOU + 4, -17); X(baque(.8, 42, 4), ACHOU + 4, -7); X(baque(.9, 38, 5), MORTOS, -8);
  X(sino(62, 3.0), T_C + 2, -18); X(sino(57, 3.4), ANO - 2, -14); X(passa(1.4, .5, 240, 1100, .8, 4), T_C + 4, -18);
  pes(T_D, T_D + 26, -19, 5); X(baque(.4, 54, 6), SINAIS - 2, -12); X(baque(.4, 50, 7), SINAIS + 14, -12);
  // E: a caneta escreve sozinha; relogio
  auto lapis = [&](int a, int d) { for (int q = a; q < a + d; q += 3) X(estalo(1500 + 400 * (q % 3), 3200), q, -25, .1 * (q % 3 - 1)); }; lapis(H16 - 6, 52); lapis(PROT, 16); lapis(AGUARDA, 18); for (int q = T_E + 6; q < T_F - 8; q += 15) X(madeira(900 + 150 * ((q / 15) % 2), .05, q), q, -21, (q / 15) % 2 ? .3 : -.3); X(tinido(1500, .8), H16 - 4, -19); X(sino(57, 3.0), T_S + 4, -15); X(tinido(800, 1.2), PROT + 2, -17);
  // F: sinal de quem?
  X(baque(1.0, 36, 9), T_F + 8, -6); X(teremim(1.3, 900, 1500), T_F + 4, -25); X(estatica(1.0, 7), T_F + 6, -27); X(espanto(1.0, 6), T_F + 12, -19);
  X(estatica(.4, 9), T_G + 12, -23, .1); X(teremim(.7, 1700, 700), T_G + 20, -30, .1); for (int q : {T_G + 12, T_G + 20, T_G + 28}) X(estalo(700, 2200), q, -18, -.2); X(pop(700, 1000), T_G + 40, -20);
  X.amb(norm(motor(seg(T_H, T_I), 26)), T_H, T_I, -25); X(freada(.4, 5), T_H + 16, -23); X(vapor(.7, 3), T_H + 26, -20); for (int k = 0; k < 4; k++) X(estalo(500, 1500), DESCEM - 9 + k * 3, -16); X(baque(.5, 52, 11), DESCEM, -9); pes(DESCEM + 4, T_I, -16, 6);
  X(zunido(.3, 500, 1500, 3), T_I + 6, -21); X(pop(600, 900), IGUAL, -17); X(pop(760, 1100), AGUA - 5, -17); X(tinido(2400, .6), AGUA - 2, -20);
  for (int q = T_J + 2; q < T_K; q += 15) X(madeira(1000 + 180 * ((q / 15) % 2), .05, q), q, q > RELOGIO - 8 ? -13 : -18, (q / 15) % 2 ? .3 : -.3); for (int q = RELOGIO - 6; q < T_K - 4; q += 19) { X(baque(.28, 54, q), q, -11); X(baque(.24, 48, q + 1), q + 5, -14); }
  // K: a coisa
  X(teremim(2.4, 220, 520), LUZ_Q - 6, -20); X(teremim(2.0, 330, 760), LUZ_Q, -25, .3); X(baque(1.0, 38, 12), LUZ_Q + 4, -8); X(espanto(.9, 8), LUZ_Q + 24, -18);
  for (int q : {T_L + 14, T_L + 26}) X(baforada(.12, q), q, -20); X(baque(.6, 44, 13), CAUSA - 4, -8); X(sino(50, 3.5), CAUSA + 2, -15); X(sino(45, 4.0), T_M + 2, -14);
  // P: o anel. Passos, as mascaras tocam no rosto e a pancada cai no quadro 0. O que soa depois de NQ e dobrado sobre o comeco (anel.sh)
  const int Z = NQ; X.amb(norm(vento(seg(T_P, Z + 9), 1, 180, 600)), T_P, Z + 9, -27); pes(T_P + 2, Z + POE - 14, -15, 2); X(tinido(1250, .9), Z + POE + 8, -17, -.2); X(tinido(1000, .9), Z + POE + 10, -18, .2); X(zunido(.7, 260, 1400, 12), Z - 20, -26);
  // musica: la menor, lenta, com um semitom que incomoda
  typedef vector<const char*> Ns; auto roda_ = [&](int q0, int q1, const Ns& B, const Ns& A, double v, int perc, bool cordas = false) { int n = max(1, (q1 - q0) / 15); auto& m = M.musica(15, q0); for (int i = 0; i < n; i++) { int c = (i / 4) % int(B.size()); if (i % 2 == 0) m.toca("baixo", baixo, i, B[size_t(c)], 1.4, .9, -14 + v); m.ac("dedo", pizz, i + .5, A[size_t(c)], .35, como(.7, -18 + v, .2), .02); if (perc) m.toca("perc", bumbo, i, {}, 0, i % 2 ? .45 : .9, -15 + v); if (perc > 1) { m.toca("perc", bumbo, i + .5, {}, 0, .35, -19 + v); m.toca("perc", bumbo, i + .75, {}, 0, .3, -21 + v); } } if (cordas) for (int i = 0; i + 3 < n; i += 4) m.ac("cordas", arco, i, A[size_t((i / 4) % int(A.size()))], 3.8, como(.5, -19 + v)); return &m; };
  const Ns B0{"A2", "Bb2", "A2", "F2"}, A0{"A3 C4 E4", "Bb3 D4 F4", "A3 C4 E4", "F3 A3 C4"}; auto mel = [&](int q0, const char* t, double v = -17) { M.musica(15, q0).mel("cel", caixinha, 0, t, como(1, v), 0); };
  roda_(0, T_B, B0, A0, 1, 2, true); mel(0, "E6:.5! C6:.5 B5:.5 C6:.5 A5:1! F6:.5 E6:.5 D6:.5! C6:.5 B5:1");
  roda_(T_B, ACHOU - 4, {"A2", "F2"}, {"A3 C4 E4", "F3 A3 C4"}, 0, 1); M.musica(15, ACHOU + 4).ac("cordas", arco, 0, "A2 Bb2 E3", max(2., (T_C - ACHOU - 4) / 15.), como(.6, -16));
  roda_(T_C, T_D, {"D2", "A2"}, {"D4 F4 A4", "A3 C4 E4"}, 1, 2, true); roda_(T_D, T_E, {"A2", "Bb2"}, {"A3 C4 E4", "Bb3 D4 F4"}, 0, 1, true);
  { auto& s = M.musica(15, T_E); double L = (T_F - T_E) / 15.; for (double b = 0; b + 3.5 < L; b += 4) s.ac("cordas", arco, b, int(b / 4) % 2 ? "Bb2 F3" : "A2 E3", 3.8, como(.5, -18)); mel(H16 - 6, "A5:.5 C6:.5 E6:1! D#6:1 E6:1!", -20); mel(T_S, "A5:.5 C6:.5 F6:1! E6:1 D#6:1!", -20); }
  M.musica(15, T_F + 8).ac("cordas", arco, 0, "A2 Bb2 D#3 E3", max(2., (T_G - T_F - 10) / 15.), como(.8, -13));
  roda_(T_G, T_H, {"A2", "D3"}, {"A3 C4 E4", "D4 F4 A4"}, 0, 1); mel(T_G, "A5:.5! E5:.5 A5:.5 C6:.5 B5:.5! A5:.5 G5:.5 E5:.5", -21); roda_(T_H, DESCEM - 6, {"A2", "D3"}, {"A3 C4 E4", "D4 F4 A4"}, 0, 1); roda_(DESCEM, T_I, {"F2", "Bb2"}, {"F3 A3 C4", "Bb3 D4 F4"}, 1, 2, true); roda_(T_I, T_J, B0, A0, 0, 1); mel(T_I, "E6:.5! C6:.5 B5:.5 C6:.5 A5:1! B5:.5 C6:.5", -21);
  { auto& s = M.musica(15, T_J); double L = (T_K - T_J) / 15.; for (double b = 0; b + 3 < L; b += 4) s.ac("cordas", arco, b, int(b / 4) % 2 ? "Bb2 E3 A3" : "A2 E3 A3", min(3.8, L - b), como(.5, -19)); }
  { auto& s = M.musica(15, T_K); s.ac("cordas", arco, 0, "D2 A2 D3", (LUZ_Q - T_K) / 15., como(.5, -18)); }
  { auto& s = M.musica(15, LUZ_Q); double L = (T_L - LUZ_Q) / 15.; s.ac("cordas", arco, 0, "D2 D#3 A3 C4", L - .3, como(.8, -14)); for (int i = 0; i < int(L); i++) s.toca("perc", bumbo, i, {}, 0, i % 2 ? .5 : .9, -13); }
  roda_(T_L, CAUSA - 6, {"A2"}, {"A3 C4 E4"}, 0, 1); M.musica(15, CAUSA - 4).ac("cordas", arco, 0, "A2 Bb2 E3", max(2., (T_M - CAUSA) / 15.), como(.6, -16));
  { auto& s = M.musica(15, T_M); double L = (T_P - T_M) / 15.; s.ac("cordas", arco, 0, "A2 E3 A3", L, como(.5, -18)); mel(T_M, "E6:1! C6:.5 B5:.5 A5:1!", -18); }
  { int n = (NQ - T_P) / 15; auto& t = M.musica(15, NQ - n * 15); double b0 = max(0, n - 4); t.ac("cordas", arco, 0, "A2 E3 A3", n + .6, como(.6, -15));   // cresce ate a batida 1 do comeco
    for (int i = 0; i < n - int(b0); i++) { double k = -6 + i * 2; if (i % 2 == 0) t.toca("baixo", baixo, b0 + i, i < 2 ? "A2" : "F2", 1.4, .9, -13 + k); t.ac("dedo", pizz, b0 + i + .5, i < 2 ? "A3 C4 E4" : "F3 A3 C4", .35, como(.7, -17 + k, .2), .02); t.toca("perc", bumbo, b0 + i, {}, 0, i % 2 ? .45 : .9, -14 + k); if (i > 0) { t.toca("perc", bumbo, b0 + i + .5, {}, 0, .35, -18 + k); t.toca("perc", bumbo, b0 + i + .75, {}, 0, .3, -20 + k); } } mel(NQ - 60, "A5:.5 B5:.5 C6:.5 B5:.5 A5:.5 G#5:.5 A5:.5 B5:.5", -19); }
}
}  // namespace audio
