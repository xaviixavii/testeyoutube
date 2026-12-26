// Banner do canal, 2560 x 1440. O que importa fica nos 1546 x 423 do centro (telemovel); o computador mostra a faixa inteira de 423; a TV mostra tudo.
// g++ -std=c++20 -O2 -pthread -I .claude/skills/rickclips-style-cpp/cpp canal/banner.cpp -o /tmp/banner && SKILL=.claude/skills/rickclips-style-cpp /tmp/banner canal/banner.png
#define main main_motor
#include "historia.hpp"
#undef main
Historia historia() { return {}; }
int main(int, char** v) {
  const char* sai = v[1]; PASTA_SKILL() = getenv("SKILL");
  const int W = 2560, H = 1440; Canvas c(W, H); c.save(); c.translate(W / 2, H / 2); c.scale(100);              // 1 = 100 px, centro em 0
  c.drawPath(ret(-13, -8, 13, 8, 0), F("#009C3B"));
  for (int i = 0; i < 24; i++) { double a = i * PI / 12 + .03, b = a + PI / 24; c.drawPath(pol({{0, 0}, {16 * std::cos(a), 16 * std::sin(a)}, {16 * std::cos(b), 16 * std::sin(b)}}), F("#0BB04A")); }
  c.drawPath(pol({{-12.5, 0}, {0, -6.9}, {12.5, 0}, {0, 6.9}}), F("#FFD21E")); c.drawPath(pol({{-12.5, 0}, {0, -6.9}, {12.5, 0}, {0, 6.9}}), S(.12, TR));
  auto cab = [&](const char* quem, const char* cara, double x, double y, double t, double ang, V2 olhar) {
    Pose p; p.cara = Cara(cara).g(olhar.x, olhar.y).r; p.ang = ang; p.hp = 1; if (p.cara.o == "anel") p.cara.pu = .034; c.save(); c.translate(x, y); c.scale(t); cabeca(c, personagem(quem), p); c.restore(); };
  // faixa do computador
  cheio(c, ret(-14, -2.08, 14, 2.08, 0), F("#2447C8"), .10);
  cab("magn", "susto", -11.45, .55, 2.0, -6, {.6, 0}); cab("ruiva", "uau", -9.2, .40, 1.9, 5, {.6, 0}); cab("major", "duvida", 9.2, .40, 1.9, -5, {-.6, 0}); cab("op", "uau", 11.45, .45, 2.0, 6, {-.6, 0});
  // centro
  Pose p; p.cara = Cara("susto").g(.35, -.1).pu(.034).r; p.cara.bk = 1.05; p.cara.k = 1.12; p.cara.sep = .28; p.cara.by = .06; p.sobe = .02; p.ang = -5; p.hp = 1;
  c.save(); c.translate(-5.85, .42); c.scale(2.6); cabeca(c, personagem("pal"), p); c.restore();
  letra(c, "BRASIL,", 1.45, -1.05, 1.42, "#FFD23E", 9.5, .13, TR); letra(c, "NEM TE CONTO", 1.45, .30, 1.30, "#FFFFFF", 11.2, .13, TR);
  letra(c, "HISTÓRIAS REAIS QUE PARECEM MENTIRA", 1.45, 1.36, .50, "#FFD23E", 11.2, .14, TR);
  // so na TV
  cab("velho1", "confuso", -3.1, -4.1, 2.0, -8, {.3, .5}); cab("vinc", "susto", 0, -4.75, 2.2, 0, {0, .6}); cab("barba", "uau", 3.1, -4.1, 2.0, 8, {-.3, .5});
  for (auto& q : vector<array<double, 4>>{{-9.6, -4.9, 2.2, -14}, {9.6, -4.9, 2.2, 14}, {-9.6, 5.0, 2.2, 12}, {9.6, 5.0, 2.2, -12}, {0, 4.35, 2.6, 0}}) { c.save(); c.translate(q[0], q[1]); c.rotate(q[3]); letra(c, "?!", 0, 0, q[2], "#FFFFFF", 9, .13, TR); c.restore(); }
  c.restore(); Img o(W, H, 3); for (size_t j = 0; j < o.p.size() / 3; j++) for (int k = 0; k < 3; k++) o.p[j * 3 + k] = c.px[j * 4 + k]; grava_imagem(sai, o); return 0;
}
