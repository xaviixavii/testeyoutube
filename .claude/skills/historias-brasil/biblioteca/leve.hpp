// leve.hpp : cenario mais barato para filmes longos (motor_horizontal.sh junta este arquivo ao motor).
// CENARIO=.667 fotografa o cenario menor; as personagens continuam na resolucao inteira.
// SALTA=1 fotografa so os quadros pares: os impares saem dos dois vizinhos, reprojetados pela distancia de cada ponto. Cena com objeto que se move fotografa todos.
#pragma once
#include "foto.hpp"
namespace leve {
inline float cub(float t, int i) { switch (i) { case 0: return ((-.5f * t + 1) * t - .5f) * t; case 1: return (1.5f * t - 2.5f) * t * t + 1; case 2: return ((-1.5f * t + 2) * t + .5f) * t; default: return (.5f * t - .5f) * t * t; } }
inline void cor(const Img& a, float x, float y, float* o) {
  int X = int(std::floor(x)), Y = int(std::floor(y)); float u = x - X, v = y - Y, s[3] = {}, mn[3] = {9, 9, 9}, mx[3] = {-9, -9, -9};
  for (int j = 0; j < 4; j++) { float wy = cub(v, j); for (int i = 0; i < 4; i++) { const float* p = a.em(limita(X + i - 1, 0, a.w - 1), limita(Y + j - 1, 0, a.h - 1)); float w = wy * cub(u, i); bool d = i && j && i < 3 && j < 3; for (int k = 0; k < 3; k++) { s[k] += p[k] * w; if (d) mn[k] = min(mn[k], p[k]), mx[k] = max(mx[k], p[k]); } } }
  for (int k = 0; k < 3; k++) o[k] = limita(s[k], mn[k] - .03f, mx[k] + .03f);
}
inline float fundo(const Img& z, float x, float y) { return *z.em(limita(int(x + .5f), 0, z.w - 1), limita(int(y + .5f), 0, z.h - 1)); }
inline bool vivo(const Mundo& w) { for (auto& n : w.nos) if (n->move || n->vis) return true; return false; }
inline shared_ptr<Placa> chave(const Mundo& w, const Clipe& P, int q, double e, Grau g) {
  static std::mutex mx; static vector<std::tuple<const Mundo*, string, int, shared_ptr<Placa>>> C;
  { std::lock_guard<std::mutex> l(mx); for (auto& c : C) if (std::get<0>(c) == &w && std::get<1>(c) == P.nome && std::get<2>(c) == q) return std::get<3>(c); }
  auto r = std::make_shared<Placa>(fotografa(w, P, q, e, g)); std::lock_guard<std::mutex> l(mx); C.push_back({&w, P.nome, q, r}); if (C.size() > 5) C.erase(C.begin()); return r;
}
inline Placa placa(const Mundo& w, const Clipe& P, int q, double e, Grau g) {
  static const double ce = getenv("CENARIO") ? atof(getenv("CENARIO")) : 1; static const bool pula = getenv("SALTA") && atoi(getenv("SALTA"));
  bool dois = pula && (q & 1) && q > P.q0 && q < P.q1 && !vivo(w); if (!dois && ce >= 1 && !pula) return fotografa(w, P, q, e, g);
  int W = int(std::lround(1920 * e)), H = int(std::lround(1080 * e)); Placa R{Img(W, H, 3), Img(W, H, 1)}; float k = float(ce); double ec = e * ce; auto A = chave(w, P, dois ? q - 1 : q, ec, g);
  if (!dois) { paralelo(H, [&](int y) { for (int x = 0; x < W; x++) { float X = (x + .5f) * k - .5f, Y = (y + .5f) * k - .5f; cor(A->a, X, Y, R.a.em(x, y)); *R.z.em(x, y) = fundo(A->z, X, Y); } }, 16); return R; }
  auto B = chave(w, P, q + 1, ec, g); Cam c = posec(P, q), ca = posec(P, q - 1), cb = posec(P, q + 1);
  paralelo(H, [&](int y) { for (int x = 0; x < W; x++) {
    double u = ((x + .5) / e - 960) / c.f, v = ((y + .5) / e - 540) / c.f; float C2[2][3], er[2], zz[2];
    for (int l = 0; l < 2; l++) {
      const Placa& K = l ? *B : *A; const Cam& cc = l ? cb : ca; double z = fundo(K.z, (x + .5f) * k - .5f, (y + .5f) * k - .5f), d = 0; float X = 0, Y = 0;
      for (int i = 0; i < 4; i++) { V3 p = c.C + c.R * V3(u * z, v * z, z); Visto t = projeta(cc, p); X = float(t.p.x * ec - .5); Y = float(t.p.y * ec - .5); d = fundo(K.z, X, Y) - t.z; if (i < 3) z = max(.05, z + d); }
      cor(K.a, X, Y, C2[l]); er[l] = float(std::fabs(d) / max(z, .05)); zz[l] = float(z);
    }
    float a = 1 / (er[0] + .004f), b = 1 / (er[1] + .004f); a *= a; b *= b; float t = b / (a + b); float* o = R.a.em(x, y); for (int j = 0; j < 3; j++) o[j] = C2[0][j] * (1 - t) + C2[1][j] * t; *R.z.em(x, y) = t > .5f ? zz[1] : zz[0];
  } }, 16);
  return R;
}
}  // namespace leve
