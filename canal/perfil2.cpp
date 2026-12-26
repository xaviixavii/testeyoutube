// Foto de perfil do canal, sem a Cacareco: o contador de historias espantado, sobre as cores da bandeira.
// g++ -std=c++20 -O2 -pthread -I .claude/skills/rickclips-style-cpp/cpp canal/perfil2.cpp -o /tmp/perfil2 && SKILL=.claude/skills/rickclips-style-cpp /tmp/perfil2 canal/foto-de-perfil-2.png
#define main main_motor
#include "historia.hpp"
#undef main
Historia historia() { return {}; }
int main(int, char** v) {
  const char* sai = v[1]; PASTA_SKILL() = getenv("SKILL");
  const int N = 1600; Canvas c(N, N); c.save(); c.translate(N / 2, N / 2); c.scale(N / 2);                      // -1..1
  c.drawPath(ret(-1, -1, 1, 1, 0), F("#009C3B"));
  for (int i = 0; i < 16; i++) { double a = i * PI / 8, b = a + PI / 16; c.drawPath(pol({{0, 0}, {1.6 * std::cos(a), 1.6 * std::sin(a)}, {1.6 * std::cos(b), 1.6 * std::sin(b)}}), F("#0BB04A")); }
  cheio(c, pol({{-.99, .04}, {0, -.90}, {.99, .04}, {0, .98}}), F("#FFD21E"), .035);
  cheio(c, el(0, .05, .70, .70), F("#2447C8"), .035);
  Pose p; p.cara = Cara("susto").g(.25, -.1).pu(.034).r; p.cara.bk = 1.05; p.cara.k = 1.12; p.cara.sep = .28; p.cara.by = .06; p.sobe = .02; p.ang = -5; p.hp = 1;
  c.save(); c.translate(-.01, .14); c.scale(1.08); cabeca(c, personagem("pal"), p); c.restore();
  c.save(); c.translate(.60, -.47); c.rotate(12); letra(c, "?!", 0, 0, .40, "#FFFFFF", 1, .13, TR); c.restore();
  c.restore();
  Img o(N, N, 3); for (size_t j = 0; j < o.p.size() / 3; j++) for (int k = 0; k < 3; k++) o.p[j * 3 + k] = c.px[j * 4 + k]; grava_imagem(sai, o); return 0;
}
