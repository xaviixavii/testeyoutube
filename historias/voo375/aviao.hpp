// aviao.hpp : o Boeing de desenho animado. Nariz para +x, comprimento perto de 10 m, janelas dos dois lados com passageiros que reagem.
#pragma once
#include "historia.hpp"
#include "tempos.hpp"
/// cara simples numa janela. jeito: 0 calmo, 1 grito, 2 feliz
inline void cara_janela(Canvas& c, double w, double h, const string& cabelo_, int jeito, double q, bool piloto = false) {
  c.drawRect(0, 0, w, h, F(gl({0, 0}, {0, h}, {"#FFE9B8", "#E8B070"}))); double s = std::sin(q * 1.9 + w + cabelo_[2]) * (jeito == 1 ? .035 : .01); c.save(); c.translate(w * (.5 + s), h * (jeito == 2 ? .60 + .03 * std::sin(q * .8) : .60)); c.scale(min(w, h) * .92);
  cheio(c, ret(-.30, .30, .30, .9, .1), F(piloto ? "#2F62C4" : cabelo_[1] > '9' ? "#3E9E54" : "#E0503A"), .03); cheio(c, el(0, 0, .46, .38), F("#FFFFFF"), .035);
  if (piloto) { cheio(c, ret(-.44, -.50, .44, -.24, .08), F("#24407E"), .03); cheio(c, ret(-.40, -.27, .40, -.19, .03), F("#F2BE3A"), .02); } else { Path p; p.moveTo(-.46, -.02).cubicTo(-.50, -.52, .50, -.52, .46, -.02).cubicTo(.30, -.26, -.30, -.26, -.46, -.02).close(); cheio(c, p, F(cabelo_), .03); }
  for (int k : {-1, 1}) { olho(c, jeito == 1 ? "anel" : jeito == 2 ? "feliz" : "ponto", k * .17, -.02, k); } boca(c, jeito == 1 ? "grito" : jeito == 2 ? "dentes" : "canto", 0, .19, jeito == 1 ? 1.35 : 1.1, .9); c.restore();
}
struct OpAviao { function<Lugar(double)> move; function<int(double)> jeito = [](double) { return 0; }; bool rodas = false; double janela = 1; };
inline double raio_av(double x) { static const vector<double> X{-5, -4, -2.9, -1.6, 2.4, 3.2, 3.8, 4.25, 4.5}, R{.14, .52, .95, 1.15, 1.15, 1.06, .84, .48, .02}; return interp(x, X, R); }
inline double eixo_av(double x) { return x < -1.6 ? .055 * (x + 1.6) * (x + 1.6) : x > 2.6 ? -.05 * (x - 2.6) * (x - 2.6) : 0; }     // a cauda sobe, o nariz desce
/// pedaco da casca: x de a ate b, angulo de g0 a g1 (graus; 0 = lado -y, 90 = topo)
inline No* casca_av(Mundo& m, No* g, double x0, double x1, double g0, double g1, double fora, Tinta t, double px = 0, int nx = 28, int ng = 14) {
  vector<V3> V; vector<Face> FF; for (int i = 0; i <= nx; i++) for (int j = 0; j <= ng; j++) { double x = x0 + (x1 - x0) * i / nx, a = rad(g0 + (g1 - g0) * j / ng), r = raio_av(x) + fora; V.push_back({x, -std::cos(a) * r, std::sin(a) * r + eixo_av(x)}); }
  int k = ng + 1; for (int i = 0; i < nx; i++) for (int j = 0; j < ng; j++) FF.push_back({i * k + j, (i + 1) * k + j, (i + 1) * k + j + 1, i * k + j + 1}); return m.malha(V, FF, t, {.pai = g, .liso = 1, .contorno = px});
}
/// placa de 4 cantos com espessura
inline No* laje(Mundo& m, No* g, array<V3, 4> A, V3 e, Tinta t, double px = 4) { vector<V3> V; for (auto& p : A) V.push_back(p - e * .5); for (auto& p : A) V.push_back(p + e * .5); return m.malha(V, {{3, 2, 1, 0}, {4, 5, 6, 7}, {0, 1, 5, 4}, {1, 2, 6, 5}, {2, 3, 7, 6}, {3, 0, 4, 7}}, t, {.pai = g, .contorno = px}); }
inline No* aviao(Mundo& m, OpAviao o) {
  No* g = m.vazio(); g->move = o.move; auto br = tinta3("#F6F8FF", .30, 0, .7), az = tinta3("#1F5FD0", .32, 0, .7), cz = tinta3("#B8C4D8", .35, .2, .6), am = tinta3("#FFC22E", .35), es = tinta3("#2A3352", .3, .1, .7), vd = tinta3("#12A05A", .35);
  casca_av(m, g, -5, 4.5, -180, 180, 0, br, 5, 60, 48); casca_av(m, g, -4.95, 4.1, -34, -13, .014, az, 0, 50, 5); casca_av(m, g, -4.95, 4.1, 193, 214, .014, az, 0, 50, 5); casca_av(m, g, -4.9, 4.0, -12, -7, .014, am, 0, 50, 3); casca_av(m, g, -4.9, 4.0, 187, 192, .014, am, 0, 50, 3);
  // para-brisa e janelas da frente
  for (int s : {0, 1}) { double a = s ? 98 : 40, b = s ? 140 : 82; casca_av(m, g, 3.30, 3.78, a, b, .018, es, 3, 6, 8); }
  static const char* CB[] = {"#5A3A24", "#D8702E", "#2E2428", "#C89250", "#8A8490", "#B0302E", "#3A2018"}; auto jt = o.jeito; int i = 0;
  for (int s : {-1, 1}) {
    for (double x : {-2.55, -1.75, -.95, -.15, .65, 1.45, 2.25}) { string cb = CB[i++ % 7]; double r = raio_av(x) + .02, z = .30, y = s * std::sqrt(max(r * r - z * z, .01)); double inc = std::asin(z / r); V3 giro = s < 0 ? V3(-inc, 0, 0) : V3(-inc, 0, PI); if (s > 0) giro = V3(inc, 0, 0); auto aro = m.vazio({x, y, z + eixo_av(x)}, g); aro->l = lugar({x, y - s * .035, z + eixo_av(x)}, giro);
      m.contorna(m.caixa({.60, .10, .72}, {}, cz, {.bis = .05, .pai = aro}), 3.2); m.tela({0, s * .056, 0}, .50, .62, mdesenho(150, 186, [=](Canvas& c, int q) { cara_janela(c, 150, 186, cb, jt(q), q + x * 7); }, .4), {.r = {0, 0, s < 0 ? 0 : PI}, .pai = aro}); }
    // o piloto, na janela da frente
    double x = 3.28, r = raio_av(x) + .02, z = .34, y = s * std::sqrt(r * r - z * z); auto aro = m.vazio({}, g); aro->l = lugar({x, y - s * .05, z + eixo_av(x)}, {s * std::asin(z / r), 0, -s * .16}); m.contorna(m.caixa({.84, .12, .84}, {}, es, {.bis = .05, .pai = aro}), 3.6); m.tela({0, s * .066, 0}, .72, .72, mdesenho(210, 210, [=](Canvas& c, int q) { cara_janela(c, 210, 210, "#5A3A24", 0, q * .5, true); }, .4), {.r = {0, 0, s < 0 ? 0 : PI}, .pai = aro});
    // asa, turbina, cauda
    laje(m, g, {V3(1.5, s * .7, -.55), V3(-.9, s * .7, -.55), V3(-2.3, s * 5.4, .05), V3(-1.45, s * 5.4, .05)}, {0, 0, .16}, cz); laje(m, g, {V3(-1.4, s * 5.35, .05), V3(-2.3, s * 5.35, .05), V3(-2.7, s * 5.5, .85), V3(-2.2, s * 5.5, .85)}, {0, .07, 0}, az, 3);
    auto tb = m.vazio({}, g); tb->l = lugar({.75, s * 2.3, -.98}, {0, PI / 2, 0}); m.torno({{.02, -1.0}, {.26, -.95}, {.42, -.3}, {.46, .45}, {.42, .62}, {.36, .60}, {.34, .3}, {.02, .3}}, {}, az, {.pai = tb, .contorno = 4}); auto pas = m.vazio({}, tb); pas->move = [](double q) { return lugar({0, 0, .42}, {0, 0, q * .9}); }; for (int k = 0; k < 6; k++) m.caixa({.62, .07, .03}, {}, br, {.r = {0, 0, k * PI / 6}, .pai = pas}); m.cil(.09, .14, {}, am, {.pai = pas});
    laje(m, g, {V3(-3.5, s * .3, .30), V3(-4.5, s * .3, .30), V3(-5.0, s * 2.0, .55), V3(-4.4, s * 2.0, .55)}, {0, 0, .10}, cz, 3.4);
  }
  laje(m, g, {V3(-3.1, 0, .95), V3(-4.8, 0, .75), V3(-5.5, 0, 3.1), V3(-4.7, 0, 3.1)}, {0, .14, 0}, az, 4.5); laje(m, g, {V3(-3.95, 0, 1.75), V3(-5.05, 0, 1.75), V3(-5.2, 0, 2.2), V3(-4.22, 0, 2.2)}, {0, .17, 0}, am, 0); laje(m, g, {V3(-4.22, 0, 2.2), V3(-5.2, 0, 2.2), V3(-5.33, 0, 2.6), V3(-4.45, 0, 2.6)}, {0, .17, 0}, vd, 0);
  if (o.rodas) { auto pr = tinta3("#2A2630", .8); for (V3 k : {V3(3.0, 0, 0), V3(-.6, -.75, 0), V3(-.6, .75, 0)}) { m.caixa({.10, .10, .8}, {k.x, k.y, -1.35}, cz, {.pai = g}); for (int s : {-1, 1}) m.contorna(m.cil(.27, .16, {k.x, k.y + s * .15, -1.70}, pr, {.r = {PI / 2, 0, 0}, .pai = g}), 3); } }
  return g;
}
