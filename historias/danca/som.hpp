// som.hpp : musica e efeitos por codigo. A musica corta em "nao tinha musica" e volta torta. Tudo marcado pelos nomes de tempos.hpp.
#pragma once
#include <som.hpp>
#include "tempos.hpp"
namespace audio {
/// caixinha de musica desafinada
inline Som caixinha(double m, double d, double v, const Op& o) { return celesta(m + .18 * std::sin(m * 3.1), d, v, o); }
inline void som(Mesa& M) {
  M.pancadas = {{SANGUE, 5, .7}, {QUATRO + 2, 8, 1.}, {DESMAIA + 8, 5, .8}, {QUINZE, 6, .9}}; M.cam = -14; auto& X = M.X; auto seg = [](int a, int b) { return (b - a) / 30. + .3; };
  X.amb(norm(vento(seg(0, T_C), 1, 180, 600)), 0, T_C, -29); X.amb(norm(gente_(seg(T_C, T_D), 14, 2)), T_C, T_D, -32); X.amb(norm(vento(seg(T_D, T_E), 3, 160, 520)), T_D, T_E, -24); X.amb(norm(gente_(seg(T_E, T_G), 26, 4)), T_E, T_G, -27); X.amb(norm(gente_(seg(T_G, T_H), 26, 5)), T_G, T_H, -30); X.amb(norm(crepita(seg(T_F, T_H), 40, 1)), T_F, T_H, -33);
  X.amb(norm(crepita(seg(T_H, T_J), 30, 2)), T_H, T_J, -31); X.amb(norm(gente_(seg(T_J, T_L), 26, 7)), T_J, T_L, -28); X.amb(norm(vento(seg(T_L, T_M), 8, 140, 480)), T_L, T_M, -21); X.amb(norm(vento(seg(T_M, T_N), 9)), T_M, T_N, -29); X.amb(norm(rolar(seg(T_M, T_N), 3)), T_M, T_N, -25); X.amb(norm(vento(seg(T_O, T_P), 11, 140, 460)), T_O, T_P, -22);
  // pes no chao de pedra
  auto pes = [&](double a, double b, double g, int sem, double B = 7.5) { int i = 0; for (double q = a; q < b; q += B, i++) X(passo(sem + i % 5, 190 + 30 * (i % 3)), q + 5, g, i % 2 ? .18 : -.18); }; pes(0, T_B, -13, 1); pes(T_B, T_C, -14, 2); pes(T_D, T_E - 6, -9, 3); pes(T_E, T_F, -17, 4); pes(T_G, DESMAIA - 4, -14, 5); pes(VOLTA, T_H, -13, 6); pes(PUXOU, T_L, -15, 7); pes(T_M, T_N, -19, 8); pes(T_N, PARARAM - 30, -13, 9); pes(PARARAM - 30, PARARAM - 12, -15, 9, 10);
  X(baque(.6, 46, 1), 0, -11); X(baque(.5, 50, 2), PARAR, -10); X(zunido(.4, 400, 1600, 2), T_B - 6, -19);
  X(espanto(.8, 3), DORMIR + 2, -24); X(baque(.6, 44, 4), SANGUE, -8); X(gemido(1.0, 88, 1.2, 1), SANGUE - 4, -20);
  X(sino(67, 3.0), ANO - 2, -15); X(sino(62, 3.0), ANO + 18, -18); X(passa(1.3, .5, 260, 1200, .8, 4), T_C + 2, -16);
  // D: a musica foi cortada; so pes, vento e coracao
  X(freada(.35, 2), T_D - 2, -19); X(estalo(300, 900), T_D + 5, -15); X(estalo(340, 1000), FESTA - 3, -15); for (int q = ROSTO - 10; q < T_E; q += 19) { X(baque(.28, 54, q), q, -9); X(baque(.24, 48, q + 1), q + 5, -12); }
  for (int q = T_E + 8; q < TRINTA + 4; q += 3) X(pop(700, 900), q, -25, q % 2 ? .2 : -.2); X(tinido(1700, 1.0), TRINTA + 5, -16); for (int q = T_F + 4; q < QUATRO + 3; q += 2) X(pop(560, 820), q, -24, q % 4 ? .2 : -.2); X(timpano(38, 1.6, 1, Op{}), QUATRO + 4, -7); X(baque(.9, 40, 5), QUATRO + 4, -7); X(espanto(1.1, 6), QUATRO + 4, -18);
  X(gemido(.8, 100, 1.4, 3), DESMAIA - 4, -18); X(assobio_cai(.4, 1300, 420), DESMAIA - 2, -23); X(baque(.6, 50, 7), DESMAIA + 8, -7); X(zunido(.35, 500, 1800, 4), LEVANTA, -18); X(baque(.4, 60, 8), VOLTA, -10);
  X.amb(norm(filtra(bolinha(.3), {})), 0, 1, -90); for (int q = T_H + 4; q < T_J - 4; q += 5) X(bolinha(.12 + .02 * (q % 3), q), q, -24, .1); X(vapor(1.0, 3), QUENTE - 4, -20); X(tinido(2300, .7), QUENTE + 6, -19); X(risada(1.0, 3), MAIS + 10, -22, -.2); X(baque(.4, 58, 9), MAIS + 4, -10);
  X(viva(1.2, 5), BANDA + 6, -20); X(aplauso(1.0, 6), BANDA + 8, -24); for (int d : {-32, -20, -12}) for (int k = 0; k < 3; k++) X(madeira(240 + 20 * k, .2, k), PUXOU + d + k * 6, -16, d == -20 ? .3 : -.3); X(espanto(.8, 8), PUXOU + 4, -19);
  // L: sino de finados e velas que apagam
  X(sino(50, 4.0), T_L + 2, -11); X(sino(50, 4.0), T_L + 46, -12); X(baque(.9, 38, 10), QUINZE, -7); for (int i = 0; i < 12; i++) X(baforada(.14, i), T_L + 14 + i * 5, -20, -.2 + .03 * i);
  for (int q = T_M + 6; q < T_N; q += 23) X(madeira(170 + q % 40, .3, q), q, -20, q % 2 ? .2 : -.2);
  X(sino(74, 3.0), T_N + 4, -17); X(brilho_(), VERMELHOS + 15, -15); X(sino(62, 4.0), PARARAM - 4, -13);
  // O: os sapatos batem sozinhos. P: o seu pe tambem
  for (double q = T_O + 22; q < T_P - 4; q += 3.75) { int k = int((q - T_O) / 3.75); X(madeira(210 + 40 * (k % 2), .18, k), q, -11, k % 2 ? .25 : -.25); } X(zunido(.6, 300, 1300, 9), T_O + 10, -21);
  // P: o anel. O pe mexe sozinho, a danca arranca e cai no primeiro tempo do quadro 0. O que soa depois de NQ e dobrado sobre o comeco (anel.sh)
  const int Z = NQ; X.amb(norm(vento(3.8 + .3, 1, 180, 600)), T_P, Z + 9, -29); for (int q = Z + PE; q < Z - 24; q += 10) X(madeira(230, .18, q), q, -12, .15); X(baque(.3, 52, 11), Z + PE + 6, -14); X(espanto(.6, 12), Z + PE + 20, -22); pes(Z - 22.5, Z, -13, 3); X(zunido(.7, 260, 1500, 12), Z - 20, -15);
  // musica: tambor de aro, alaude e fagote em re menor
  auto roda_ = [&](int q0, int q1, const vector<const char*>& B, const vector<const char*>& A, double v, int perc, bool fag = false) { int n = max(1, (q1 - q0) / 15); auto& m = M.musica(15, q0); for (int i = 0; i < n; i++) { int c = (i / 4) % int(B.size()); m.toca("baixo", baixo, i, B[c], .8, .9, -13 + v); m.ac("dedo", viola, i + .5, A[c], .4, como(.8, -17 + v, .2), .02); if (fag) m.toca("sopro", fagote, i, B[c], .45, .8, -18 + v); if (perc) m.toca("perc", bumbo, i, {}, 0, i % 2 ? .5 : .9, -14 + v); if (perc > 1) { m.toca("perc", bumbo, i + .5, {}, 0, .4, -18 + v); m.toca("perc", bumbo, i + .75, {}, 0, .3, -20 + v); } } return &m; };
  const vector<const char*> Bm{"D3", "Eb3", "D3", "C3"}, Am{"D4 F4 A4", "Eb4 G4 Bb4", "D4 F4 A4", "C4 E4 G4"};
  auto* a = roda_(0, T_C, Bm, Am, 1, 2); a->mel("sopro", assobio, 0, "D5:.5! F5:.5 E5:.5 D5:.5 A5:1! G5:.5 F5:.5 Eb5:1! D5:1 F5:.5 Eb5:.5 D5:1!", como(1, -21, .15, -9), 0);
  auto* c = roda_(T_C, T_D - 3, {"D3", "A2"}, {"D4 F4 A4", "C#4 E4 A4"}, 0, 1); c->mel("sopro", assobio, 0, "A4:.5 D5:.5 E5:.5 F5:.5! E5:.5 D5:.5 C#5:.5 D5:.5!", como(1, -21, .1, -9), 0);
  { auto& s = M.musica(15, T_D); s.ac("cordas", arco, 1, "D2 Eb2", max(2., (T_E - T_D) / 15. - 1.5), como(.5, -20)); }
  roda_(T_E, T_F, Bm, Am, 0, 1); auto* f = roda_(T_F, T_G, Bm, Am, 2, 2, true); f->ac("cordas", arco, 0, "D3 A3 D4 F4", max(2., (T_G - T_F) / 15.), como(.7, -16)); roda_(T_G, DESMAIA + 4, Bm, Am, 0, 1); roda_(VOLTA, T_H, Bm, Am, 2, 2);
  { auto& s = M.musica(15, T_H); int n = (T_J - T_H) / 15; static const char* L[] = {"D2", "F2", "A2", "F2", "Eb2", "G2", "Bb2", "A2"}; for (int i = 0; i < n; i++) if (i * 15 + T_H < MAIS - 14 || i * 15 + T_H > MAIS) { s.toca("sopro", fagote, i, L[i % 8], .4, .9, -16); s.ac("dedo", pizz, i + .5, i % 8 < 4 ? "D4 F4" : "Eb4 G4", .25, como(.7, -19)); } }
  // J e K: a banda toca de verdade
  { auto& s = M.musica(15, T_J); int n = (T_L - 6 - T_J) / 15; for (int i = 0; i < n; i++) { int k = (i / 4) % 2; s.toca("perc", bumbo, i, {}, 0, 1, -12); s.toca("perc", bumbo, i + .5, {}, 0, .5, -16); s.toca("perc", bloco, i + .5, {}, .1, .5, -22); s.ac("dedo", viola, i, k ? "C4 E4 G4" : "D4 F4 A4", .4, como(.9, -14, .2), .02); s.ac("dedo", viola, i + .5, k ? "C4 G4" : "D4 A4", .3, como(.7, -17, .2), .02); s.toca("baixo", baixo, i, k ? "C3" : "D3", .6, .9, -14); } double b = 0; for (int v = 0; v < 6 && b < n - 4; v++) b = s.mel("sopro", assobio, b, v % 2 ? "G5:.5! E5:.5 C5:.5 E5:.5 D5:.5! E5:.5 F5:.5 E5:.5" : "D5:.5! F5:.5 A5:.5 F5:.5 G5:.5! F5:.5 E5:.5 D5:.5", como(1, -17, -.15, -10), 0); }
  { auto& s = M.musica(15, T_L); s.ac("cordas", arco, 0, "D2 A2 Eb3", max(3., (T_M - T_L) / 15. - .5), como(.6, -18)); }
  { auto& s = M.musica(15, T_M); int n = (T_N - T_M) / 15; for (int i = 0; i < n; i++) { s.toca("perc", bumbo, i, {}, 0, i % 2 ? .4 : .8, -17); s.ac("dedo", viola, i, i % 8 < 4 ? "D3 A3 D4" : "Bb2 F3 D4", .8, como(.6, -18), .03); } s.mel("sopro", assobio, 0, "D5:1 F5:1! E5:.5 D5:.5 C5:1 D5:2!", como(1, -22, .15, -8), 0); }
  { auto& s = M.musica(15, T_N); double L = (T_O - T_N) / 15.; s.ac("cordas", arco, 0, "D3 A3 D4 F4", L * .55, como(.6, -17)); s.ac("cordas", arco, L * .55, "D3 A3 D4 F#4", L * .45, como(.7, -16)); }
  { auto& s = M.musica(15, T_O); s.mel("cel", caixinha, .5, "D6:.5! F6:.5 E6:.5 D6:.5 A5:1! Bb5:.5 A5:.5 G5:1! Eb6:.5 D6:1!", como(1, -15), 0); }
  { int n = (NQ - T_P) / 15; auto& t = M.musica(15, NQ - n * 15); double b0 = n - 5; t.mel("cel", caixinha, 0, "D6:.5! F6:.5 E6:.5 D6:.5", como(1, -19), 0); t.ac("cordas", arco, 0, "D3 A3 D4", n + .6, como(.6, -14));   // cresce ate a batida 1 do comeco
    for (int i = 0; i < 5; i++) { double k = -8 + i * 2; const char* bx = i < 3 ? "D3" : "C3"; t.toca("baixo", baixo, b0 + i, bx, .8, .9, -13 + k); if (i) t.ac("dedo", viola, b0 + i + .5, i < 3 ? "D4 F4 A4" : "C4 E4 G4", .4, como(.8, -16 + k, .2), .02); t.toca("perc", bumbo, b0 + i, {}, 0, i % 2 ? .5 : .9, -13 + k); if (i > 1) { t.toca("perc", bumbo, b0 + i + .5, {}, 0, .4, -17 + k); t.toca("perc", bumbo, b0 + i + .75, {}, 0, .3, -19 + k); } } t.mel("sopro", assobio, n - 2, "A4:.5 C5:.5 D5:.5 E5:.5", como(1, -23, .15, -9), 0); }
}
}  // namespace audio
