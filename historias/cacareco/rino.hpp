// rino.hpp : a Cacareco. Desenho 2D em vetor, de perfil, com pernas que andam, olho, boca, faixa e coroa de flores.
//   static Rino r(V3(0, 1, 0), RinoOp().U(.72).dir(1).pulos({40, 52}).olhos({{0, "anel"}, {40, "feliz"}}));
//   pinta(Q, q, r, outros);
#pragma once
#include "historia.hpp"
struct OlhoEm { double q; string t; };
struct RinoOp { OPCAO(double, U, .72) OPCAO(int, dir, 1) OPCAO(vector<double>, pulos, {}) OPCAO(vector<OlhoEm>, olhos, {}) OPCAO(bool, faixa, true) OPCAO(bool, flores, false) OPCAO(vector<double>, masca, {}) OPCAO(double, chao, -1e9) };
/// origem no chao, olhando para +x, y para baixo. t = segundos, fs = fase do passo, run = 0 parada, 1 andando
inline void rino(Canvas& c, double t, double fs, double run, double boca, double esm, const string& ol, bool faixa, bool flores) {
  const Cores PELE{"#C6BCE0", "#9C90BE", "#6A5E90"}; const string ESC = "#7C709E", CLA = "#B4A8D2";
  double res = .022 * std::sin(t * 2.4), by = -1.42 + esm * .30 + res * .5 + run * .05 * std::cos(4 * PI * fs);
  auto perna = [&](double x, double f, bool tras) {
    double a = 2 * PI * (fs + f), px = x + run * .30 * std::cos(a), py = -run * .24 * max(0., -std::sin(a)); Path p = pol({{x - .30, by + .30}, {x + .30, by + .30}, {px + .25, py - .10}, {px + .27, py}, {px - .25, py}, {px - .23, py - .10}});
    c.drawPath(p, tras ? F(ESC) : F(gl({x, by + .2}, {x, 0}, {"#867AAA", "#8478A6", "#7C709E"}, {0, .3, 1}))); if (tras) c.drawPath(p, S(ESP)); else c.drawPath(cur({{x + .27, by + .62}, {x + .31, by + .86}, {px + .25, py - .12}, {px + .27, py}, {px, py + .01}, {px - .25, py}, {px - .23, py - .12}, {x - .31, by + .86}, {x - .27, by + .62}}, false, .3), S(ESP)); for (double k : {-.15, .02, .19}) cheio(c, el(px + k, py - .035, .065, .05), F("#EDE6F2"), .018);
  };
  perna(-.72, .5, true); perna(.98, 0, true);
  { double r = .12 * std::sin(t * 5); traco(c, {{-1.28, by - .15}, {-1.62, by + .10 + r}, {-1.58, by + .48 + r}}, {.10, .07, .05}, TR, 1, 16); traco(c, {{-1.60, by + .42 + r}, {-1.60, by + .62 + r}}, {.13, .03}, TR, 1, 8); }
  Path corpo = cur({{-1.36, by + .06}, {-1.22, by - .56}, {-.58, by - .82 - res}, {.22, by - .74 - res}, {.86, by - .90}, {1.30, by - .50}, {1.34, by + .16}, {.98, by + .58}, {.10, by + .74 + res}, {-.86, by + .64}}, true, .55);
  c.drawPath(corpo, F(gl({0, by - .85}, {0, by + .75}, PELE, {0, .5, 1}))); c.save(); c.clipPath(corpo);
  for (double x : {-.62, .62}) c.drawPath(cur({{x - .10, by - .95}, {x + .10, by - .30}, {x - .02, by + .30}, {x + .16, by + .8}}), S(.045, ESC, .85));                       // dobras da couraca
  Dado r(7); for (int i = 0; i < 26; i++) c.drawPath(el(r.entre(-1.2, 1.2), by + r.entre(-.7, .5), .035, .026), F(i % 2 ? CLA : ESC, .55)); c.restore(); c.drawPath(corpo, S(ESP));
  if (faixa) {   // faixa de candidata, com o nome
    Path f = pol({{-.52, by - .34}, {.56, by - .34}, {.56, by + .10}, {-.52, by + .10}}); c.save(); c.rotate(-3); cheio(c, f, F(gl({0, by - .34}, {0, by + .1}, {"#FFE27A", "#F2B326"})), .04); letra(c, "CACARECO", .02, by - .02, .235, "#2E6A3A", .98, .05, "#FFF3C0"); c.restore();
  }
  perna(-.98, 0, false); perna(.72, .5, false);
  double hy = by - .30 + .05 * std::sin(t * 1.9) + run * .06 * std::sin(4 * PI * fs + 1); c.save(); c.translate(1.34, hy); c.rotate(4 * std::sin(t * 1.5) + 7 * boca);
  for (double k : {-.02, .24}) { c.save(); c.translate(k - .16, -.44); c.rotate(-14 + 7 * std::sin(t * 3 + k * 9)); cheio(c, cur({{-.10, .10}, {-.16, -.16}, {.0, -.38}, {.13, -.14}, {.10, .10}}, true, .7), F(gl({0, -.4}, {0, .1}, {"#B4A8D2", "#8C80AE"})), .042); c.drawPath(cur({{0, -.24}, {.02, -.06}}), S(.07, "#E8A8B8")); c.restore(); }   // orelhas
  cheio(c, cur({{.50, .20}, {1.02, .22 + .22 * boca}, {.92, .44 + .24 * boca}, {.44, .44}}, true, .7), F("#8C80AE"), ESP * .9);                                                    // queixo
  if (boca > .08) c.drawPath(pol({{.52, .18}, {1.02, .20}, {.94, .28 + .18 * boca}, {.52, .30}}), F("#B2485A"));
  Path cab = cur({{-.42, -.40}, {.02, -.54}, {.46, -.36}, {.84, -.16}, {1.12, -.04}, {1.18, .16}, {.98, .28}, {.52, .30}, {.06, .44}, {-.40, .36}}, true, .6); cheio(c, cab, F(gl({0, -.5}, {0, .45}, PELE, {0, .45, 1})), ESP);
  cheio(c, cur({{.80, -.17}, {.95, -.44}, {1.24, -.80}, {1.20, -.36}, {1.12, -.03}}, true, .5), F(gl({.8, -.7}, {1.2, 0}, {"#FFFDF2", "#D8C8A8"})), ESP * .9); cheio(c, cur({{.46, -.35}, {.58, -.62}, {.70, -.24}}, true, .3), F("#EFE4CC"), ESP * .8);   // chifres
  c.drawPath(el(1.06, .06, .032, .024), F(TR)); c.drawPath(cur({{1.10, .22}, {.84, .27}, {.62, .21}, {.50, .10}}), S(.034)); c.drawPath(el(.42, .16, .11, .065), F("#F08CA0", .55));
  for (V2 o : {V2{.40, .82}, V2{.16, 1.}}) { c.save(); c.translate(o.x, -.17); c.scale(1.25 * o.y); olho(c, ol, 0, 0, 1, {.35, .1}, 0, 1, .040); c.restore(); }
  for (int i = 0; i < 3; i++) c.drawLine(.05 - i * .05, -.29 - i * .012, -.02 - i * .06, -.37 - i * .015, S(.022));                                                                    // cilios
  if (flores) for (int i = 0; i < 5; i++) { static const char* K[] = {"#E8322E", "#FFD23E", "#FFFFFF", "#F27AB0", "#FF8A2E"}; double x = -.24 + i * .15, y = -.50 - .07 * std::sin(i * PI / 4); for (int j = 0; j < 5; j++) { double a = j * 2 * PI / 5; cheio(c, el(x + .055 * std::cos(a), y + .055 * std::sin(a), .042, .042), F(K[i]), .014); } c.drawPath(el(x, y, .034, .034), F("#F2B326")); }
  c.restore();
}
struct Rino : EmPe {
  Caminho P; RinoOp o; Rino(Caminho P_, RinoOp o_ = {}) : P(std::move(P_)), o(std::move(o_)) {} V3 onde(double q) const override { return P.em(q); } using EmPe::desenha;
  void desenha(Quadro& Q, double q, const Sp& s) const override {
    V3 W = P.em(q), v = (P.em(q + 1) - P.em(q - 1)) * 15.; double vel = std::hypot(v.x, v.y), run = limita(vel / .8, 0., 1.), alt = 0, esm = 0, boca = 0; for (double p : o.pulos_) { double t = q - p; if (t >= 0 && t < 11) alt = max(alt, .42 * 4 * (t / 11) * (1 - t / 11)); if (t >= 11 && t < 24) esm += std::exp(-(t - 11) * .28) * std::cos((t - 11) * .6); if (t >= -6 && t < 0) esm += .8 * (t + 6) / 6; }
    for (double p : o.masca_) { double t = q - p; if (t >= 0 && t < 16) boca = max(boca, std::sin(PI * t / 16)); } string ol = "anel"; for (auto& e : o.olhos_) if (q >= e.q) ol = e.t; int pc = int(q + 700) % 83; if (ol == "anel" && pc < 3) ol = "fecho"; double tw = W.x / 1.5; Sp k = s; k.chao(o.chao_ > -1e8 ? o.chao_ : W.z);
    sprite(Q, q, W + V3(0, 0, alt), o.U_, [&](Canvas& c) { c.scale(1, 1); if (o.dir_ < 0) { c.scale(-1, 1); } rino(c, q / 30, std::fabs(tw), run, boca, esm, ol, o.faixa_ && o.dir_ > 0, o.flores_); }, {-2.9, 2.9, -3.7, .5}, k);
  }
};
