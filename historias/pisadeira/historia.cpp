// A Pisadeira, a velha dos telhados: lenda do interior de Minas e de Sao Paulo. Fontes em fontes.md.
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  auto p = [](const char* n, const char* base, Roupa r, const char* chapeu, const char* c1, const char* c2) { EL()[n] = Personagem(personagem(base)).veste(r).usa(chapeu).cabelo(c1, c2); EL()[n].topo = -.20; };
  auto camisa = [](Tecido t, const char* calca) { return simples(t, calca, calca); };
  p("voce", "marrom2", camisa({"#7AC0F0", "#4A94D8", "#3472AE", "#1E4A78"}, "#3A3A52"), "", "#5A3828", "#38221A"); EL()["voce2"] = EL()["voce"];
  // a Pisadeira: vestido preto esfarrapado, corpo magro, pernas curtas
  EL()["velha"] = Personagem(personagem("marrom")).veste([](Canvas& c, double, double b, double h, double, bool) { tecido(c, b, h, {"#6A4A78", "#4A3258", "#34223E", "#1E1226"}); for (double x : {-.20, -.09, .03, .13, .22}) c.drawPath(cur({{x, .1}, {x + .02, .5 * h}, {x - .01, h}}), S(.014, "#1E1226", .7)); cheio(c, ret(-.13, .52, .03, .70, .01), F("#8A6A4A"), .014); cheio(c, ret(.06, .28, .18, .42, .01), F("#6E7A5A"), .014); Linha L{{-b * 1.5, h + .1}, {b * 1.5, h + .1}}; for (int i = 0; i <= 10; i++) L.push_back({b * 1.4 - b * 2.8 * i / 10., (i % 2 ? .99 : .86) * h}); c.drawPath(pol(L), F("#B9C49C")); }).usa("").corpo(.19, .27, .92, .10); EL()["velha"].manga = "#4A3258"; EL()["velha"].calca = "#B9C49C";
  p("moca", "moderna", vestido({"#FFD868", "#F2B32E", "#C98A18", "#80520C"}), "coque", "#2E2428", "#1A1418"); p("comilao", "marrom2", camisa({"#A8D88A", "#6AB05C", "#4E8A44", "#2E5A2A"}, "#4A3E34"), "", "#2E2428", "#1A1418"); EL()["comilao"] = EL()["comilao"].corpo(.30, .50, .94, .12).comBigode("#2E2428", 1.05, "escova");
  p("avo", "moderna", xale(), "coque", "#E4E0E8", "#B0AABA"); p("cientista", "moderna", vestido({"#FFFFFF", "#F0F4FA", "#C4D0E4", "#8E9CB8"}, "#4A8AC8"), "coque", "#4A3028", "#2E1C16");
  p("velha_neve", "moderna", xale(), "touca", "#D8D4DC", "#A8A2B0"); p("lenha", "marrom2", camisa({"#F0685A", "#D83A30", "#A8261E", "#701612"}, "#3A3A52"), "", "#C87A3A", "#8E4E20"); EL()["lenha"] = EL()["lenha"].comBarba("#C87A3A", {"#E09A5A", "#C87A3A", "#8E4E20"});
  p("fantasma", "moderna", vestido({"#FFFFFF", "#E4ECFF", "#B0C0F0", "#7A8AD0"}), "", "#1A1626", "#0E0A18"); p("japa", "marrom2", camisa({"#8A9AF0", "#5A6AC8", "#44509A", "#2A3268"}, "#2A3268"), "", "#1E1A26", "#0E0C14");
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
