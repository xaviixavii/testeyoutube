// som.hpp : musica e efeitos por codigo: o grito na mata, o rugido, os passos pesados, a boca, os tiros. Tudo marcado pelas falas: I(n), w(n, palavra).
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
/// grito ao longe, quase de gente: vogal "a" com a altura a subir e a cair
inline Som grito_(double d, double f, int sem) { Som r = norm(gera(d, [=](double t) { double u = t / d, g = f * (1 + .32 * std::sin(PI * std::min(1., u * 1.15)) - .18 * u), fa = 2 * PI * (f * t + f * .32 * d / (PI * 1.15) * (1 - std::cos(PI * std::min(1., u * 1.15))) - .09 * f * t * t / d) + .55 * std::sin(2 * PI * 6.2 * t + sem), x = 0; for (int h = 1; h < 13; h++) { double z = h * g, a = std::exp(-std::pow((z - 820) / 260, 2)) + .8 * std::exp(-std::pow((z - 1250) / 300, 2)) + .35 * std::exp(-std::pow((z - 2700) / 500, 2)) + .10 / h; x += a * std::sin(h * fa + h * .7); } return x * std::min(1., t * 14) * std::pow(1 - u, .7); })); Som e = r * 1.; size_t n = r.size(); e.a.resize(n + size_t(.9 * SR)); for (int k = 1; k < 6; k++) for (size_t i = 0; i < n; i++) { size_t z = i + size_t(k * .145 * SR); if (z < e.a.size()) e.a[z] += r.a[i] * std::pow(.52, k); } return norm(pb(std::move(e), 3200)); }
/// rugido do bicho: garganta funda, sopro e um segundo som por cima
inline Som rugido_(double d, int sem, double f = 62) { Som a = norm(gemido(d, f, 1.35, sem, .4)), b = norm(gemido(d, f * 1.52, 1.2, sem + 3, .5)), c = norm(pf(branco(d, sem), 120, 1400).cada([=](double t) { double u = t / d; return std::pow(std::sin(PI * std::pow(u, .6)), 1.2) * (.6 + .4 * std::sin(2 * PI * 31 * t)); })); return norm(a + b * .6 + c * .8); }
/// passo de bicho pesado
inline Som pisa_(int sem) { return norm(baque(.55, 38, sem) + clique(.3, 160, 900, .05, sem + 7) * .5); }
/// boca molhada a abrir
inline Som molha_(double d, int sem) { Sorte g(uint64_t(sem) + 9); Som x = pf(branco(d, sem), 300, 2200); double fase = 0; size_t i = 0; for (auto& v : x.a) { double t = i++ / double(SR); fase += (14 + 10 * std::sin(t * 23 + sem)) / SR; v *= std::pow(std::fabs(std::sin(PI * fase)), 6) * std::sin(PI * std::min(1., t / d)); } return norm(x); }
inline void som(Mesa& M) {
  const int SU = -12, NR = w(0, 7) - 2, VL = w(2, 4) - 2, VM = w(2, 5) - 3, OL = w(3, 3) - 2, E0 = w(3, 7) - 2, AB = w(3, 10) - 2, G0 = w(4, 3) - 2, CH = w(4, 6) - 2, H0 = w(4, 10) - 2, RO = w(4, 14) - 2, TI = w(5, 1) + 3, NE = w(5, 5) - 2, UM = w(6, 5) - 2, BO = w(6, 11) - 3, GE = w(7, 7) - 2, M0 = w(7, 8) - 2, QV = w(7, 12) - 2, VI = w(7, 15) - 2, CI = w(8, 4) - 2, O0 = w(8, 8) - 2, DU = w(8, 10) - 2, VR = w(8, 16) - 2, PR = w(9, 4) - 2, SS = w(9, 8) - 2, VC = w(10, 3) - 2, EN = w(10, 4) - 2;
  M.pancadas = {{double(AB), 9, 1.}, {double(I(4) + 2), 7, .9}, {double(TI), 6, .8}, {double(BO), 9, 1.}, {double(VI), 8, 1.}}; M.cam = -14; auto& X = M.X; auto seg = [](int a, int b) { return (b - a) / 30. + .3; };
  auto pisar = [&](double a, double b, double g0, double g1, double B) { int i = 0; for (double q = a; q < b; q += B, i++) { double g = g0 + (g1 - g0) * (q - a) / std::max(1., b - a); X(pisa_(i), q, g, i % 2 ? .2 : -.2); X(capim(.22, i), q + 1, g - 9, i % 2 ? .2 : -.2); } };
  auto coracao = [&](double a, double b, double p0, double p1, double g) { double q = a; int i = 0; while (q < b) { X(baque(.26, 54, i), q, g); X(baque(.22, 48, i + 9), q + 5, g - 3); q += p0 + (p1 - p0) * (q - a) / (b - a); i++; } };
  // ambientes: a mata de noite (grilos, vento) e de dia
  X.amb(norm(cigarra(seg(0, I(8)), 1, 3900)), 0, I(8), -36); X.amb(norm(vento(seg(0, I(8)), 3, 150, 520)), 0, I(8), -29); X.amb(norm(cigarra(seg(I(8), I(10)), 2)), I(8), I(10), -33); X.amb(norm(cigarra(seg(I(10), NQ), 3, 3900)), I(10), NQ, -36); X.amb(norm(vento(seg(I(10), NQ), 6, 150, 520)), I(10), NQ, -29);
  // A a C: o grito, a resposta, ele vem
  X(grito_(1.35, 330, 1), NQ + SU - 2, -14.5, .35); pisar(2, I(1), -21, -17, 17); X(zunido(.25, 1500, 400, 2), NR, -23); X(baque(.8, 42, 4), I(1) + 4, -10); X(rugido_(1.3, 5, 48), w(1, 2), -23); X(tinido(2100, .8), w(1, 2) + 2, -25);
  X(grito_(.55, 250, 4), I(2) - 1, -24, -.3); pisar(VL - 4, I(3) - 4, -17, -6, 8); X(rugido_(1.1, 8), VM + 3, -13); X(fibra(.4, 3), VM, -19, .3); X(fibra(.35, 5), VM + 9, -18, -.3);
  // D a F: o bicho
  X(baque(1.1, 36, 6), I(3), -7); X(molha_(.35, 2), OL - 1, -17); X(tinido(1700, .9), OL + 3, -20); X(zunido(.4, 300, 1300, 7), AB - 10, -17); X(baque(1.2, 36, 9), AB, -5); X(rugido_(1.5, 11, 58), AB, -9.5); X(molha_(.8, 4), AB + 2, -16); X(rugido_(1.6, 14, 66), I(4) - 1, -12); X(baque(1., 40, 10), I(4) + 2, -6);
  // G e H: o cheiro, a tontura
  X(norm(vapor(1.6, 3)), G0 + 4, -24); for (int i = 0; i < 5; i++) X(pop(140 + 26 * (i % 3), 300 + 40 * i), CH + i * 9, -25, .2 * (i % 3 - 1)); X(boing(.6, 120, 7), CH + 4, -25); X(onda(seg(H0, I(5)), [](double t) { return 210 + 70 * std::sin(2 * PI * .9 * t); }, [](double t, double) { return .5 * std::min(1., t * 2); }) * .8, H0 + 4, -29); coracao(H0 + 6, I(5) - 4, 20, 13, -14); for (int i = 0; i < 6; i++) X(tinido(1500 + 210 * (i % 4), .5), RO + i * 6, -28, .4 * std::sin(i * 1.3));
  // I: tres tiros que ricocheteiam
  X(madeira(900, .08, 3), I(5) + 2, -18); for (int k = 0; k < 3; k++) { int t0 = TI + k * 7; if (t0 > NE + 10) break; X(tiro(k), t0, -11 - k); X(tinido(2300 + 500 * k, .5), t0 + 3, -16, .3); X(assobio_cai(.35, 2600 + 300 * k, 900), t0 + 4, -27, .4); } X(rugido_(1.0, 17, 70), NE, -13); X(baque(.8, 44, 12), NE, -9);
  // J e K: o umbigo e a boca
  coracao(I(6), UM - 6, 20, 14, -15); X(zunido(.35, 400, 2200, 9), UM - 6, -17); X(tinido(1300, 1.0), UM + 4, -16); X(madeira(700, .1, 5), UM + 8, -17); X(zunido(.4, 300, 1500, 5), BO - 10, -15); X(baque(1.3, 34, 14), BO, -4); X(rugido_(1.7, 20, 54), BO, -8); X(molha_(1.0, 7), BO + 2, -15);
  // L e M: gente, e depois bicho
  X(gemido(.9, 88, 1.2, 6), I(7) + 8, -24); X(zunido(.4, 300, 1500, 7), GE - 9, -18); X(sino(62, 3.0), GE, -17); X(crepita(1.2, 30, 5), M0, -30); for (int i = 0; i < 5; i++) X(fibra(.28, 30 + i), QV + 3 + i * (VI - QV - 8) / 5., -21 + i, .2 * (i % 3 - 1)); coracao(QV, VI - 6, 18, 11, -15); X(baque(1.2, 36, 16), VI, -5); X(rugido_(1.5, 23, 64), VI, -10.5);
  // N a S: de dia, o cientista
  for (int i = 0; i < 5; i++) X(passo(i), I(8) + 2 + i * 9, -22, i % 2 ? .2 : -.2); X(celesta(86, .4, .6, {}), CI, -22); X(celesta(90, .5, .6, {}), CI + 4, -22); X(espanto(.8, 3), DU, -19); X(viva(1.3, 5), VR, -21); for (int i = 0; i < 3; i++) X(pop(320 + 60 * i, 900), i == 0 ? DU + 4 : i == 1 ? DU + 13 : VR + 3, -21);
  X(gemido(1.0, 130, 1.1, 31), PR + 2, -19); X(pisa_(40), PR - 2, -13); X(celesta(79, .5, .6, {}), PR, -23); for (int i = 0; i < 5; i++) X(celesta(91 - 3 * i, .5, .6, {}), SS + i * 3, -23); X(norm(vapor(1.1, 9)), SS, -19); X(zunido(.5, 1800, 300, 11), SS, -20);
  // Q e P: outra vez a mata
  X(madeira(260, .2, 6), w(10, 2) - 2, -15); coracao(VC - 4, T_P - 4, 20, 12, -14); X(baque(.9, 40, 18), EN + 4, -11); X(rugido_(1.2, 26, 50), EN + 14, -21); X(tinido(2100, .8), EN + 3, -24); for (int i = 0; i < 3; i++) X(passo(50 + i), T_P + 4 + i * 12, -23); (void)O0; (void)E0;
  // musica: re menor, 15 quadros por batida
  typedef vector<const char*> Ns; auto& U = M.musica(15, 0); auto roda_ = [&](int q0, int q1, const Ns& B, const Ns& A, double v, int perc, bool cordas = false) { int n = max(1, (q1 - q0) / 15); auto& m = U; const double o = q0 / 15.; for (int i = 0; i < n; i++) { int c = (i / 4) % int(B.size()); if (i % 2 == 0) m.toca("baixo", baixo, o + i, B[size_t(c)], 1.4, .9, -14 + v); m.ac("dedo", pizz, o + i + .5, A[size_t(c)], .35, como(.7, -18 + v, .2), .02); if (perc) m.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -15 + v); if (perc > 1) { m.toca("perc", bumbo, o + i + .5, {}, 0, .35, -19 + v); m.toca("perc", bumbo, o + i + .75, {}, 0, .3, -21 + v); } } if (cordas) for (int i = 0; i + 3 < n; i += 4) m.ac("cordas", arco, o + i, A[size_t((i / 4) % int(A.size()))], 3.8, como(.5, -19 + v)); };
  const Ns B0{"D2", "Bb1", "G2", "A2"}, A0{"D4 F4 A4", "D4 F4 Bb4", "D4 G4 Bb4", "C#4 E4 A4"}; auto mel = [&](int q0, const char* t, double v = -17) { U.mel("cel", caixinha, q0 / 15., t, como(1, v), 0); };
  auto cordas = [&](int q0, int q1, const char* n, double g) { U.ac("cordas", arco, q0 / 15., n, max(2., (q1 - q0) / 15. - .2), como(.7, g)); };
  roda_(0, I(1), B0, A0, 0, 2); mel(2, "A5:.5! D6:.5 F6:.5 E6:.5 D6:.5 A5:.5", -21); cordas(NR, I(1), "D3 Eb3 A3", -18); cordas(I(1), I(2), "D2 A2 Eb3", -16); roda_(I(2), I(3), {"D2"}, {"D4 Eb4 A4"}, 1, 2, true);
  cordas(I(3), AB - 4, "D2 A2 D3 F3", -15); roda_(I(3), AB - 6, {"D2"}, {"D4 F4 Ab4"}, 1, 2); mel(OL, "D6:.25! E6:.25 F6:.5 E6:.5", -19); cordas(AB, G0, "D2 G#2 D3 F3", -13); roda_(AB, G0, {"D2", "Bb1"}, {"D4 F4 Ab4", "D4 F4 Bb4"}, 2, 2);
  roda_(G0, H0, {"G2", "D2"}, {"D4 G4 Bb4", "D4 F4 A4"}, -1, 1); mel(CH, "Bb5:.5! A5:.5 G#5:.5 G5:.5", -19); cordas(H0, I(5), "D3 Ab3 D4", -18); roda_(H0, I(5), {"D2"}, {"D4 F4 Ab4"}, 0, 1); roda_(I(5), I(6) - 4, B0, A0, 2, 2, true);
  cordas(I(6), UM - 4, "D3 Eb3", -19); cordas(UM, BO - 4, "D3 F3 A3 Eb4", -16); cordas(BO, I(7), "D2 G#2 D3 F3", -12); roda_(BO, I(7), {"D2"}, {"D4 F4 Ab4"}, 2, 2);
  cordas(I(7), GE - 4, "D3 Eb3", -20); mel(GE, "F6:.5! E6:.5 D6:1", -18); cordas(GE, M0, "G2 D3 Bb3", -16); roda_(M0, VI - 4, {"D2", "Bb1"}, {"D4 F4 A4", "D4 F4 Bb4"}, 0, 1, true); cordas(VI, I(8), "D2 Ab2 D3 F3", -12); roda_(VI, I(8), {"D2"}, {"D4 F4 Ab4"}, 2, 2);
  roda_(I(8), I(9), {"G2", "D2", "Bb1", "A2"}, {"D4 G4 Bb4", "D4 F4 A4", "D4 F4 Bb4", "C#4 E4 A4"}, 1, 1, true); mel(CI, "D6:.25! E6:.25 F6:.25 G6:.25 A6:.5 F6:.5", -19); mel(DU, "A5:.5! D6:.5 E6:.5 F6:.5", -20); roda_(I(9), SS - 4, {"Bb1", "F2"}, {"D4 F4 Bb4", "C4 F4 A4"}, 1, 1, true); mel(PR, "F6:.5! A6:.5 G6:.5 F6:.5", -19); cordas(SS, I(10), "D3 F3 Bb3", -17);
  cordas(I(10), VC - 4, "D3 Eb3", -19); roda_(VC, T_P, {"D2", "Bb1"}, {"D4 F4 A4", "D4 F4 Bb4"}, 0, 2, true); cordas(EN + 2, T_P, "D3 G#3 B3", -17);
  { int n = max(2, (NQ - T_P) / 15); auto& t = U; const double o = NQ / 15. - n; t.ac("cordas", arco, o, "D3 A3 F4", n + .6, como(.6, -17)); for (int i = 0; i < n; i++) { double k = -5 + 5. * i / n; if (i % 2 == 0) t.toca("baixo", baixo, o + i, "A2", 1.4, .9, -13 + k); t.ac("dedo", pizz, o + i + .5, "C#4 E4 A4", .35, como(.7, -17 + k, .2), .02); t.toca("perc", bumbo, o + i, {}, 0, i % 2 ? .45 : .9, -14 + k); } }
}
}  // namespace audio
