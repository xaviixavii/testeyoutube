// som.hpp : musica e efeitos por codigo: o galope, o fogo, o ferro, o choro. Tudo marcado pelas falas: I(n), w(n, palavra).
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
/// casco com ferradura na terra: baque curto e um estalo de ferro
inline Som casco_(int sem) { Som a = norm(pf(branco(.13, 80 + sem), 160, 900).cada([](double t) { return std::exp(-t * 38); })), b = norm(pf(branco(.10, 140 + sem), 1500, 4200).cada([](double t) { return std::exp(-t * 70); })); return norm(gera(.13, [=](double t) { size_t i = size_t(t * SR); double u = i < a.size() ? a[i] : 0, v = i < b.size() ? b[i] : 0; return u + .35 * v; })); }
/// soluco: voz de mulher, sem palavras, a cair aos bocados
inline Som choro_(double d, double f, int sem) { return norm(gera(d, [=](double t) { double u = t / d, tr = .62 + .38 * std::sin(2 * PI * (6.5 - 2 * u) * t + sem), w = f * (1.16 - .28 * u); double fa = 2 * PI * f * (1.16 * t - .14 * t * t / d); (void)w; double x = std::sin(fa) + .55 * std::sin(2 * fa + .4) + .32 * std::sin(3 * fa + 1.1) + .16 * std::sin(4 * fa); return x * tr * std::pow(std::sin(PI * std::min(1., std::pow(u, .6))), 1.2); })); }
/// labareda: sopro que sobe
inline Som chama_(double d, int sem) { return norm(pf(branco(d, sem), 90, 1500).cada([=](double t) { double u = t / d; return std::pow(std::sin(PI * std::pow(u, .45)), 1.3) * (1 + .3 * std::sin(t * 41)); })); }
inline void som(Mesa& M) {
  const int BR = w(1, 3) - 2, FO = w(2, 5) - 2, AL = w(3, 5) - 2, CI = I(4) - 6, CH = w(5, 7) - 2, MU = w(5, 11) - 2, GE = w(6, 5) - 2, PA = w(7, 6) - 2, CA = w(7, 11) - 2, NA = w(7, 13) - 2, ND = w(7, 15) - 2, PE = w(8, 7) - 2, VI = w(8, 8) + 3, L0 = w(8, 9) - 2, L1 = w(8, 14) - 2, FR = w(9, 7) - 2, NB = w(9, 11) - 2, O0 = w(9, 16) - 2, PU = w(9, 18) + 2, VC = w(10, 9) - 2, DE = w(0, 7) - 3;
  M.pancadas = {{double(CI), 9, 1.}, {double(FO), 6, .8}, {double(CA), 8, 1.}, {double(PE), 7, .9}, {double(PU), 8, 1.}}; M.cam = -14; auto& X = M.X; auto seg = [](int a, int b) { return (b - a) / 30. + .3; };
  // galope: tres batidas e um silencio (o quarto casco mal se ouve)
  auto galope = [&](double a, double b, double g0, double g1, double B = 14, double pan = 0) { int i = 0; for (double q = a; q < b; q += B, i++) { double g = g0 + (g1 - g0) * (q - a) / std::max(1., b - a); const double d[4] = {0, .20, .42, .60}, v[4] = {-1, -3, 0, -7}; for (int k = 0; k < 4; k++) { double z = q + d[k] * B; if (z >= b || z < 0) continue; X(casco_(i * 4 + k), z, g + v[k], pan + .12 * (k % 2 ? 1 : -1)); X(baque(.16, 70 - 4 * k, i + k), z, g + v[k] - 2, pan); } } };
  auto passo_ = [&](double a, double b, double g, double B = 8) { int i = 0; for (double q = a; q < b; q += B, i++) { X(casco_(i + 60), q, g - (i % 2 ? 2 : 0), i % 2 ? .3 : -.3); } };
  auto coracao = [&](double a, double b, double p0, double p1, double g) { double q = a; int i = 0; while (q < b) { X(baque(.26, 54, i), q, g); X(baque(.22, 48, i + 9), q + 5, g - 3); q += p0 + (p1 - p0) * (q - a) / (b - a); i++; } };
  auto fogo_ = [&](int a, int b, double g) { X.amb(norm(crepita(seg(a, b), 60, 3 + a % 5)), a, b, g); };
  // ambientes
  X.amb(norm(vento(seg(0, I(7)), 3, 150, 520)), 0, I(7), -28); fogo_(0, I(1), -27); fogo_(I(1), I(2), -30); fogo_(I(2), I(5), -23); fogo_(I(5), I(6), -21); X.amb(norm(cigarra(seg(I(7), w(7, 8)))), I(7), w(7, 8), -33); fogo_(PE, L1, -21); fogo_(I(9), PU, -22); X.amb(norm(vento(seg(w(7, 8), NQ), 6, 150, 520)), w(7, 8), NQ, -29); fogo_(I(10), T_P, -24);
  // A a D: a perseguicao
  galope(0, I(1) - 4, -13, -10.5, 15); X(gemido(1.0, 120, 1.15, 3), 26, -28); X(zunido(.25, 1500, 400, 2), DE, -22); X(tinido(2400, 1.0), BR, -18); X(tinido(3100, .8), BR + 9, -21, .3); galope(w(1, 7) - 14, I(2) - 3, -22, -15, 15, .3);
  X(chama_(1.0, 7), FO - 4, -10); X(baque(.9, 42, 4), FO, -9); X(tinido(1300, .5), I(2) + 14, -25, .3); galope(I(3), w(3, 6), -13, -8, 14); X(espanto(.6, 3), AL - 4, -20);
  galope(w(3, 6), CI - 8, -9, -4, 13); X(zunido(.5, 260, 1300, 5), CI - 12, -13); X(baque(1.2, 36, 6), CI, -5); X(explode(1.0, 4), CI, -15);
  // F e G: o silencio, os cascos, o choro
  passo_(I(4) + 6, I(5) - 8, -17, 9); coracao(I(4) + 4, CH, 20, 15, -15); X(tinido(900, .6), I(5) + 12, -27, -.3); for (int i = 0; i < 4; i++) X(choro_(i % 2 ? .75 : 1.05, 470 - 26 * i, i), CH + 6 + i * 27, i ? -21 - i : -19, -.15); X(sino(50, 3.0), CH, -20);
  X(baque(.9, 40, 8), w(6, 2) - 2, -10); X(gemido(.9, 90, 1.25, 6), w(6, 2), -22); X(zunido(.4, 300, 1500, 7), GE - 9, -18); X(tinido(1700, 1.0), GE, -20);
  // I e J: o padre
  X(sino(64, 3.0), w(7, 2) + 4, -21, .3); for (int i = 0; i < 5; i++) X(celesta(79 + 2 * i, .4, .6, {}), PA - 8 + i * 4, -24); X(tinido(2000, .8), PA + 2, -22);
  X(norm(pf(branco(2.0, 41), 30, 420).cada([](double t) { return std::exp(-t * 1.6) * (1 + .5 * std::sin(t * 23)); })), CA, -8); X(baque(1.1, 36, 9), CA, -5); X(chama_(.9, 12), CA + 2, -16); X(madeira(300, .15, 4), ND, -12); X(baque(.4, 70, 10), ND, -14);
  // K a M: o pescoco pega fogo
  coracao(I(8) + 2, PE - 6, 18, 12, -16); X(chama_(1.2, 15), PE - 4, -8); X(baque(.9, 40, 11), PE, -8); X(zunido(.35, 250, 1700, 8), VI - 9, -16); X(baque(1.0, 38, 12), VI, -7); galope(VI + 6, L1 - 2, -10, -8, 12); for (int i = 0; i < 7; i++) X(tinido(1100 + 90 * i, .25), L0 + 2 + i * (L1 - L0 - 14) / 7., -24, .3 * (i % 3 - 1)); passo_(L1 + 6, I(9) - 6, -19, 11); X(sino(69, 2.6), L1 + 4, -21);
  // N e O: o freio
  X(tinido(1500, 1.2), FR, -14); X(tinido(1900, .9), FR + 5, -20, .3); X(madeira(260, .15, 6), NB, -16); X(range_(.7, 26, 3), O0 + 4, -19); X(range_(.5, 40, 5), PU - 14, -17); X(zunido(.3, 400, 2000, 9), PU - 8, -13); X(tinido(1200, 1.4), PU, -12); X(baque(1.1, 38, 13), PU, -5); X(chama_(.8, 18), PU, -14); X(tinido(2100, 1.0), PU + 14, -22);
  // Q e P: perto do fogo, e outra vez a noite (o que sobra cai sobre o comeco: anel.sh)
  coracao(I(10) + 2, T_P - 4, 19, 13, -15); X(chama_(1.0, 21), w(10, 8) - 4, -17); X(gemido(1.0, 86, 1.2, 9), VC + 6, -25); galope(T_P + 6, NQ - 1, -27, -13, 15);
  // musica: re menor, 15 quadros por batida
  typedef vector<const char*> Ns; auto& U = M.musica(15, 0); auto roda_ = [&](int q0, int q1, const Ns& B, const Ns& A, double v, int perc, bool cordas = false) { int n = max(1, (q1 - q0) / 15); auto& m = U; const double o = q0 / 15.; for (int i = 0; i < n; i++) { int c = (i / 4) % int(B.size()); if (i % 2 == 0) m.toca("baixo", baixo, o + i, B[size_t(c)], 1.4, .9, -14 + v); m.ac("dedo", pizz, o + i + .5, A[size_t(c)], .35, como(.7, -18 + v, .2), .02); if (perc) m.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -15 + v); if (perc > 1) { m.toca("perc", bumbo, o + i + .5, {}, 0, .35, -19 + v); m.toca("perc", bumbo, o + i + .75, {}, 0, .3, -21 + v); } } if (cordas) for (int i = 0; i + 3 < n; i += 4) m.ac("cordas", arco, o + i, A[size_t((i / 4) % int(A.size()))], 3.8, como(.5, -19 + v)); };
  const Ns B0{"D2", "Bb1", "G2", "A2"}, A0{"D4 F4 A4", "D4 F4 Bb4", "D4 G4 Bb4", "C#4 E4 A4"}; auto mel = [&](int q0, const char* t, double v = -17) { U.mel("cel", caixinha, q0 / 15., t, como(1, v), 0); };
  auto cordas = [&](int q0, int q1, const char* n, double g) { U.ac("cordas", arco, q0 / 15., n, max(2., (q1 - q0) / 15. - .2), como(.7, g)); };
  roda_(0, I(1), B0, A0, 0, 2); mel(0, "A5:.5! D6:.5 F6:.5 E6:.5 D6:.5 A5:.5", -20); cordas(DE, I(1), "D3 Eb3 A3", -17); roda_(I(1), I(2), {"D2"}, {"D4 Eb4 A4"}, 1, 2, true); mel(BR, "A6:.5! D7:.5 A6:.5", -21);
  cordas(I(2), FO - 4, "D2 A2 Eb3", -17); cordas(FO, I(3), "D2 G#2 D3 F3", -13); roda_(FO, I(3), {"D2"}, {"D4 F4 Ab4"}, 2, 2); roda_(I(3), CI - 8, {"D2", "Bb1"}, {"D4 F4 A4", "D4 F4 Bb4"}, 2, 2, true); mel(I(3), "D6:.25! E6:.25 F6:.5 E6:.5 D6:.5", -19); cordas(CI, CI + 40, "D2 G#2 D3", -14);
  cordas(I(4) + 20, CH - 4, "D3 Eb3", -21); mel(CH, "D6:1! C6:.5 Bb5:1 A5:1 G5:.5 A5:1.5", -17); cordas(CH, I(6), "D3 F3 Bb3", -17); roda_(I(6), GE - 4, {"D2"}, {"D4 F4 Ab4"}, 2, 2); mel(GE, "F6:.5! E6:.5 D6:1", -18); cordas(GE, I(7) - 14, "G2 D3 Bb3", -17);
  roda_(I(7), w(7, 8) - 4, {"Bb1", "F2"}, {"D4 F4 Bb4", "C4 F4 A4"}, 0, 0, true); mel(w(7, 2), "F6:.5! D6:.5 F6:.5 A6:.5 G6:.5 F6:.5", -19); cordas(CA, NA - 3, "D2 Ab2 D3 F3", -13); roda_(CA, NA - 3, {"D2"}, {"D4 F4 Ab4"}, 2, 2);
  cordas(I(8), PE - 4, "D3 Eb3", -19); roda_(PE, L1, B0, A0, 2, 2, true); mel(L0, "D6:.25! E6:.25 F6:.25 G6:.25 A6:.5 F6:.5", -19); mel(L1, "A5:.5! D6:.5 F#6:1", -17); cordas(L1, I(9), "D3 F#3 A3", -16);
  roda_(I(9), O0, {"G2", "D2", "Bb1", "A2"}, {"D4 G4 Bb4", "D4 F4 A4", "D4 F4 Bb4", "C#4 E4 A4"}, 0, 1, true); mel(FR, "A5:.5! D6:.5 E6:.5 F6:.5 E6:.5", -19); roda_(O0, PU - 4, {"A2"}, {"C#4 E4 A4"}, 2, 2); cordas(PU, I(10), "D3 F#3 A3 D4", -15); mel(PU + 6, "F#6:.5! A6:.5 D7:1", -18);
  roda_(I(10), VC - 4, {"D2", "Bb1"}, {"D4 F4 A4", "D4 F4 Bb4"}, 0, 1, true); cordas(VC, T_P, "D3 G#3 B3", -17);
  { int n = max(2, (NQ - T_P) / 15); auto& t = U; const double o = NQ / 15. - n; t.ac("cordas", arco, o, "D3 A3 F4", n + .6, como(.6, -17)); for (int i = 0; i < n; i++) { double k = -5 + 5. * i / n; if (i % 2 == 0) t.toca("baixo", baixo, o + i, "A2", 1.4, .9, -13 + k); t.ac("dedo", pizz, o + i + .5, "C#4 E4 A4", .35, como(.7, -17 + k, .2), .02); t.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -14 + k); } }
}
}  // namespace audio
