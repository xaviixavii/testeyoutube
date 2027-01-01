// ferramenta.hpp : cena(), tit(), clarao e balao, como no Mapinguari.
#pragma once
#include "baile.hpp"
struct K { double f; V3 pos, alvo; double lente = 1200; double foco = 0; };      // f = 0 (comeco) a 1 (fim) da cena
inline Tons noite_() { Tons D{.csombra = "#10284E", .esc = "#3E66A0", .luz = "#D8E0F0", .ar = {"#2A5A86", 12, 130, .55}, .florada = .34, .vinheta = .38}; return D; }
inline Tons dia_() { return Tons{.csombra = "#5A3E6E", .esc = "#7A7AB0", .luz = "#FFF2D0", .ar = {"#E4D4D4", 22, 170, .35}, .florada = .20, .vinheta = .24}; }
inline Tons alva_() { return Tons{.csombra = "#4A2A5E", .esc = "#7A7AB0", .luz = "#FFC890", .ar = {"#F0A08C", 24, 260, .40}, .florada = .26, .vinheta = .30}; }
struct Cenas { vector<Clipe> C; vector<Emenda> E; };
inline Cenas& F_() { static Cenas f; return f; }
typedef function<void(Mundo&)> Faz; typedef function<void(Quadro&, int)> Pin;
/// uma cena por chamada, na ordem do filme. A primeira comeca em LO (antes do zero)
inline void cena(const string& nome, int a, int b, Tons t, V3 sol, const vector<K>& cam, Faz mundo, Pin pinta_, const string& passa = "tronco", int dx = 1, int dy = 0, vector<Tranco> treme = {}) {
  auto& G_ = F_(); Clipe c; bool pri = G_.C.empty(); c.nome = nome; c.q0 = pri ? a : a - 9; c.q1 = b + 9; c.sol = sol; c.tons = t; c.treme = std::move(treme); c.mundo = std::move(mundo); c.cena = std::move(pinta_); if (pri) c.entra = {true, double(T_P - NQ), 1, 0, .030};
  for (auto& k : cam) { double q = c.q0 + (c.q1 - c.q0) * k.f; c.cam.push_back({q, k.pos, k.alvo, k.lente}); c.fo.push_back({q, k.foco > 0 ? k.foco : tam(k.alvo - k.pos)}); }
  if (!pri) G_.E.push_back({G_.C.back().nome, nome, double(a), double(dx), double(dy), passa}); G_.C.push_back(std::move(c)); }
const string cAM = "#FFD23E", cVM = "#FF4A3E", cBR = "#FFFFFF";
inline void tit(Quadro& Q, int q, int a, int b, const string& s, double t = 150, const string& cor = cAM, V2 p = {540, 290}) { titulo(Q, q, a, b, s, p, t, cor); }
inline Tons mata_() { return Tons{.csombra = "#2E4A5E", .esc = "#6A96A0", .luz = "#FFF6D0", .ar = {"#CFE8D4", 16, 120, .45}, .florada = .22, .vinheta = .26}; }
inline void clarao_(Quadro& Q, double q, double q0, double dur = 9, const string& cor = "#FFF2D0") { double t = (q - q0) / dur; if (t < 0 || t > 1) return; Q.pinta([&](Canvas& c) { c.drawRect(0, 0, 1080, 1920, F(cor, .78 * (1 - t))); }); }
inline Linha liso_(const Linha& P, int n) { Linha R; int N = int(P.size()); for (int i = 0; i < N; i++) { V2 a = P[size_t((i + N - 1) % N)], b = P[size_t(i)], c = P[size_t((i + 1) % N)], d = P[size_t((i + 2) % N)]; for (int k = 0; k < n; k++) { double t = k / double(n), t2 = t * t, t3 = t2 * t; R.push_back((b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * t2 + (b * 3 - a - c * 3 + d) * t3) * .5); } } return R; }
inline Path pelo_(const Linha& P0, double amp, double passo, double q, int sem = 0) { Linha P = liso_(P0, 14); int N = int(P.size()); double A = 0, L = 0; for (int i = 0; i < N; i++) { V2 a = P[size_t(i)], b = P[size_t((i + 1) % N)]; A += a.x * b.y - b.x * a.y; L += tam(b - a); } double sg = A > 0 ? 1 : -1; int n = max(6, int(L / passo)); Linha R; double alvo = 0, ac = 0; int k = 0;
  for (int i = 0; i < N && k < n * 2; i++) { V2 a = P[size_t(i)], b = P[size_t((i + 1) % N)]; double d = tam(b - a); while (k < n * 2 && alvo <= ac + d) { double u = d > 1e-9 ? (alvo - ac) / d : 0; V2 p = a + (b - a) * u, t = (b - a) * (1 / (d + 1e-9)), m{t.y * sg, -t.x * sg}; if (k % 2) { double h = amp * (.65 + .7 * std::fabs(std::sin(k * 12.9898 + sem * 3.1))); p = p + m * (h * .75) + V2{.16 * h * std::sin(q * .11 + k * .7), h * .62}; } R.push_back(p); k++; alvo += L / (n * 2); } ac += d; }
  return pol(R); }
inline void balao_(Quadro& Q, double q, double q0, double q1, V3 P, const string& s, double t = 62, double lado = 1) { if (q < q0 || q >= q1) return; Visto v = Q.proj(q, P); double k = salta(q - q0, .8, .4, .6), w = fonte_letreiro().largura(s, t) * .5 + 34, h = t * .85, x = limita(v.p.x + 20 * lado, w + 24, 1056 - w), y = v.p.y; Q.pinta([&](Canvas& c) { c.save(); c.translate(x, y); c.scale(k); Path b = ret(-w, -h, w, h * .72, 34); c.drawPath(b, S(20, TR)); Path r = pol({{(v.p.x - x) * .6 - 18, h * .6}, {(v.p.x - x) * .6 + 22, h * .6}, {v.p.x - x, h * 1.45}}); c.drawPath(r, S(20, TR)); c.drawPath(b, F()); c.drawPath(r, F()); letra(c, s, 0, t * -.10, t, "#C8281E", 0, .02, "#C8281E"); c.restore(); }); }
inline void barba(Canvas& c, const EmCena&) { Path b = pelo_({{-.27, .20}, {-.24, .50}, {0, .72}, {.24, .50}, {.27, .20}, {0, .34}}, .07, .085, 0, 3); cheio(c, b, F("#E4E0E8"), .032); }
