// A Mula sem Cabeca, filme longo em 1920 x 1080: a historia inteira, com a moca, o padre, a rainha do cemiterio e o preco de a salvar. Fontes em fontes.md.
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  auto p = [](const char* n, const char* base, Roupa r, const char* chapeu, const char* c1, const char* c2) { EL()[n] = Personagem(personagem(base)).veste(r).usa(chapeu).cabelo(c1, c2); EL()[n].topo = -.20; };
  auto camisa = [](Tecido t, const char* calca) { return simples(t, calca, calca); };
  p("voce", "marrom2", camisa({"#7AC0F0", "#4A94D8", "#3472AE", "#1E4A78"}, "#3A3A52"), "", "#5A3828", "#38221A");
  p("velho", "marrom2", camisa({"#A8C4E0", "#7A9CC4", "#5A7AA0", "#34506E"}, "#3A3A52"), "", "#F4F2F6", "#C4C0CC"); EL()["velho"] = EL()["velho"].comBigode("#F4F2F6", 1.0, "escova");
  p("moca", "moderna", vestido({"#FFFFFF", "#F4E8EC", "#D0BCCC", "#9A8098"}), "", "#3A2420", "#241414");
  p("moca2", "moderna", vestido({"#FFD868", "#F2B32E", "#C98A18", "#80520C"}), "coque", "#5A3020", "#3A1C14");
  p("velha", "moderna", xale(), "coque", "#E4E0E8", "#B0AABA");
  p("padre", "marrom2", vestido({"#5A5668", "#383444", "#2A2634", "#1A1722"}), "", "#A8A2AA", "#7E7882");
  p("aldeao", "marrom", camisa({"#F0685A", "#D83A30", "#A8261E", "#701612"}, "#4A3E34"), "aba", "#2E2428", "#1A1418");
  p("rainha", "moderna", vestido({"#D86AC0", "#A83A92", "#7A2468", "#4A1240"}), "", "#3A2A4A", "#241830");
  p("rei", "marrom2", vestido({"#6A8AF0", "#3E5AC8", "#2A3E96", "#182660"}), "", "#C87A3A", "#8E4E20"); EL()["rei"] = EL()["rei"].comBarba("#C87A3A", {"#E09A5A", "#C87A3A", "#8E4E20"});
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
