#!/usr/bin/env python3
"""motor_rapido.py PASTA_DO_MOTOR : a mesma imagem em cerca de metade do tempo. Chamado por motor_vertical.sh, sobre a copia do motor (o original fica intacto).
1. Caixa vazia: juntar uma caixa vazia (+1e30, -1e30) estragava o custo na escolha do corte, e a arvore de triangulos saia mal dividida. Era o que mais atrasava os cenarios com arvores.
2. A limpeza do ruido faz a mesma conta, mas por linhas inteiras (8 a 16 pontos de cada vez).
3. Tres quadros ao mesmo tempo, com os nucleos partilhados, e cada foto feita uma vez so.
4. ANEL=NQ copia para a cena P os quadros da cena A antes do zero."""
import sys
d=sys.argv[1]+"/cpp/"
def rd(f): return open(d+f,encoding="utf-8").read()
def wr(f,s): open(d+f,"w",encoding="utf-8").write(s)
# a caixa de um conjunto: minimos e maximos, sem passar por uma caixa vazia
s=rd("raio.hpp"); a="void junta(const Caixa3& c) { junta(c.a); junta(c.b); }"; assert s.count(a)==1
wr("raio.hpp",s.replace(a,"void junta(const Caixa3& c) { a = {min(a.x, c.a.x), min(a.y, c.a.y), min(a.z, c.a.z)}; b = {max(b.x, c.b.x), max(b.y, c.b.y), max(b.z, c.b.z)}; }"))
# limpeza do ruido por linhas inteiras: a mesma conta, 8 a 16 pontos de cada vez
s=rd("foto.hpp"); i=s.index("inline void limpa(Img& L"); j=s.index("inline F3 em3(const Img& a")
s=s[:i]+'''inline void limpa(Img& L, Img& V, const Img& N, const Img& Z, int vezes, float fl) {
  const int W = L.w, H = L.h, c = L.c; const size_t T = size_t(W) * H; Img V2_ = borra(V, 1.2); V = std::move(V2_); static const float K[3] = {.375f, .25f, .0625f}; vector<vector<float>> A(c, vector<float>(T)), B(c, vector<float>(T)), M(3, vector<float>(T)); vector<float> la(T);
  paralelo(H, [&](int y) { for (size_t o = size_t(y) * W; o < size_t(y + 1) * W; o++) { for (int k = 0; k < c; k++) A[k][o] = L.p[o * c + k]; for (int k = 0; k < 3; k++) M[k][o] = N.p[o * 3 + k]; } }, 16);
  for (int v = 0; v < vezes; v++) {
    const int p = 1 << v; Img OV(W, H, 1); paralelo(H, [&](int y) { for (size_t o = size_t(y) * W; o < size_t(y + 1) * W; o++) la[o] = claro({A[0][o], A[1][o], A[2][o]}); }, 16);
    paralelo(H, [&](int y) {
      static thread_local vector<float> buf; buf.assign(size_t(W) * 8, 0.f); float *iv = &buf[0], *iz = iv + W, *sw = iz + W, *sv = sw + W, *s[4] = {sv + W, sv + 2 * W, sv + 3 * W, sv + 4 * W}; const size_t o = size_t(y) * W; const float *z = &Z.p[o], *l0 = &la[o], *v0 = &V.p[o], *n0 = &M[0][o], *n1 = &M[1][o], *n2 = &M[2][o];
      for (int x = 0; x < W; x++) { iv[x] = 1 / (fl * std::sqrt(max(0.f, v0[x])) + .012f + .02f * l0[x]); iz[x] = 1 / (.012f * z[x] * p * .35f + .02f); }
      for (int j = -2; j <= 2; j++) { int Y = y + j * p; if (Y < 0 || Y >= H) continue; for (int i = -2; i <= 2; i++) {
        const int e0 = i * p, x0 = max(0, -e0), x1 = min(W, W - e0); const float k0 = K[std::abs(i)] * K[std::abs(j)]; const size_t q = size_t(Y) * W; const float *__restrict m0 = &M[0][q], *__restrict m1 = &M[1][q], *__restrict m2 = &M[2][q], *__restrict zq = &Z.p[q], *__restrict lq = &la[q], *__restrict vq = &V.p[q], *__restrict a0 = &A[0][q], *__restrict a1 = &A[1][q], *__restrict a2 = &A[2][q], *__restrict a3 = &A[c - 1][q]; float *__restrict s0 = s[0], *__restrict s1 = s[1], *__restrict s2 = s[2], *__restrict s3 = s[3], *__restrict w_ = sw, *__restrict r_ = sv;
        #pragma GCC ivdep
        for (int x = x0; x < x1; x++) { int X = x + e0; float d = m0[X] * n0[x] + m1[X] * n1[x] + m2[X] * n2[x], e = std::fabs(zq[X] - z[x]) * iz[x] + std::fabs(lq[X] - l0[x]) * iv[x], g = d; g = g * g; g = g * g; g = g * g; g = g * g; float t = (e < 6.f ? e : 6.f) * (-1.f / 64), h = 1 + t * (1 + t * (.5f + t * (1.f / 6 + t * (1.f / 24)))); h = h * h; h = h * h; h = h * h; h = h * h; h = h * h; h = h * h; float w = k0 * g * h; w = d < .55f ? 0.f : w; w = e > 6.f ? 0.f : w; w_[x] += w; r_[x] += w * w * vq[X]; s0[x] += a0[X] * w; s1[x] += a1[X] * w; s2[x] += a2[X] * w; s3[x] += a3[X] * w; } } }
      for (int x = 0; x < W; x++) { bool fora = z[x] > 9000, ok = !fora && sw[x] > 1e-6f; for (int k = 0; k < c; k++) B[k][o + x] = ok ? s[k][x] / sw[x] : A[k][o + x]; OV.p[o + x] = fora ? 0.f : ok ? sv[x] / (sw[x] * sw[x]) : v0[x]; } }, 8);
    std::swap(A, B); V = std::move(OV); }
  paralelo(H, [&](int y) { for (size_t o = size_t(y) * W; o < size_t(y + 1) * W; o++) for (int k = 0; k < c; k++) L.p[o * c + k] = A[k][o]; }, 16);
}
'''+s[j:]; wr("foto.hpp",s)
# varios quadros ao mesmo tempo, e cada foto feita uma vez so
s=rd("leve.hpp"); i=s.index("inline shared_ptr<Placa> chave"); j=s.index("inline Placa placa(")
s=s[:i]+'''/// foto de um quadro par, feita uma vez so: quem chega primeiro faz, os vizinhos esperam por ela
inline shared_ptr<Placa> chave(const Mundo& w, const Clipe& P, int q, double e, Grau g) {
  typedef std::shared_future<shared_ptr<Placa>> Fut; static std::mutex mx; static vector<std::tuple<const Mundo*, string, int, Fut>> C; std::promise<shared_ptr<Placa>> pr; Fut f; bool minha = false;
  { std::lock_guard<std::mutex> l(mx); for (auto& c : C) if (std::get<0>(c) == &w && std::get<1>(c) == P.nome && std::get<2>(c) == q) { f = std::get<3>(c); break; } if (!f.valid()) { minha = true; f = pr.get_future().share(); C.push_back({&w, P.nome, q, f}); if (C.size() > 12) C.erase(C.begin()); } }
  if (minha) pr.set_value(std::make_shared<Placa>(fotografa(w, P, q, e, g))); return f.get();
}
'''+s[j:]; s=s.replace('#include "foto.hpp"','#include "foto.hpp"\n#include <future>'); wr("leve.hpp",s)
s=rd("compoe.hpp"); a="par = min(n, max(1, T / 3)), cada = max(1, T / max(1, par));"; assert a in s
s=s.replace(a,'par = min(n, getenv("PAR") ? atoi(getenv("PAR")) : 3), cada = T;'); wr("compoe.hpp",s)
# anel: ANEL=NQ copia os quadros de A (antes do zero) para P, em vez de os fazer outra vez
s=rd("historia.hpp"); a="quadros(P, qs, sai / P.nome, e, g); }"; assert s.count(a)==1
s=s.replace(a,'''if (const char* an = getenv("ANEL"); an && P.nome == "P") { fs::create_directories(sai / "P"); for (int q : qs) { fs::path de = sai / "A" / fmt("q%04d.jpg", q - atoi(an)); if (fs::exists(de)) fs::copy_file(de, sai / "P" / fmt("q%04d.jpg", q), fs::copy_options::overwrite_existing); } } '''+a); wr("historia.hpp",s)
