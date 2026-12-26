// Foto de perfil do canal: a Cacareco, com o mesmo desenho do video.
// g++ -std=c++20 -O2 -pthread -I .claude/skills/rickclips-style-cpp/cpp canal/perfil.cpp -o /tmp/perfil && SKILL=.claude/skills/rickclips-style-cpp /tmp/perfil canal/foto-de-perfil.png
#define main main_motor
#include "historia.hpp"
#undef main
#include "../historias/cacareco/rino.hpp"
Historia historia() { return {}; }
int main(int, char** v) {
  const char* sai = v[1]; PASTA_SKILL() = getenv("SKILL");
  const int N = 1600; Canvas c(N, N); c.save(); c.translate(N / 2, N / 2); c.scale(N / 2);                      // -1..1
  c.drawPath(ret(-1, -1, 1, 1, 0), F("#FFD21E"));
  for (int i = 0; i < 16; i++) { double a = i * PI / 8 + .10, b = a + PI / 16; c.drawPath(pol({{0, .1}, {1.6 * std::cos(a), .1 + 1.6 * std::sin(a)}, {1.6 * std::cos(b), .1 + 1.6 * std::sin(b)}}), F("#FFB800")); }
  c.save(); c.clipPath(el(0, 0, .95, .95)); c.translate(-.02, .10); c.scale(.86); c.translate(-1.72, 1.86); rino(c, .35, 0, 0, .06, 0, "anel", false, true); c.restore();
  c.save(); c.translate(.20, -.50); c.rotate(8); letra(c, "?!", 0, 0, .46, "#FFFFFF", 1, .13, TR); c.restore();
  c.drawPath(el(0, 0, .955, .955), S(.09, "#009C3B")); c.restore();
  Img o(N, N, 3); for (size_t j = 0; j < o.p.size() / 3; j++) for (int k = 0; k < 3; k++) o.p[j * 3 + k] = c.px[j * 4 + k]; grava_imagem(sai, o); return 0;
}
