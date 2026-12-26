// Voo 375: o piloto que virou um Boeing para salvar os passageiros. Brasil, 1988. Fontes em fontes.md.
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  EL()["murilo"] = Personagem(personagem("func")).veste(farda()).usa("quepe").cabelo("#5A3A24", "#3A2418");                                    // o piloto: azul
  EL()["seq"] = Personagem(personagem("marrom")).veste(simples({"#F06A50", "#D03A2A", "#A82A20", "#701614"})).usa("").cabelo("#2E2428", "#1A1418");   // o sequestrador: vermelho
  Roupa terno_ = terno({"#5A5F78", "#3C4058", "#2E3246", "#1C1E2E"});
  EL()["pres"] = Personagem(personagem("magn")).veste([=](Canvas& c, double a, double b, double h, double t, bool k) { terno_(c, a, b, h, t, k); if (!k) { double u = t * .5; for (auto& [d, cor] : vector<pair<double, string>>{{.0, "#0FA050"}, {.075, "#FFD21E"}, {.15, "#0FA050"}}) c.drawPath(pol({{-b * 1.2 + u, -.10 + d}, {b * 1.2 + u, h * .92 + d}, {b * 1.2 + u, h * .92 + d + .08}, {-b * 1.2 + u, -.10 + d + .08}}), F(cor)); } }).usa("").cabelo("#4A4048", "#2E262C");
  EL()["presv"] = Personagem(personagem("magn")).veste(terno_).usa("").cabelo("#E8E4EA", "#B8B2BE");
  for (auto n : {"trab1", "trab2", "verm", "riso3", "velho1", "op", "ruiva", "marrom2"}) EL()[string("p_") + n] = Personagem(personagem(n)).usa("");
  return {.nq = NQ, .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
