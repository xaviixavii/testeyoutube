// O caso das mascaras de chumbo. Niteroi, 1966. Fontes em fontes.md.
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  auto p = [](const char* n, const char* base, Roupa r, const char* chapeu, const char* c1, const char* c2) { EL()[n] = Personagem(personagem(base)).veste(r).usa(chapeu).cabelo(c1, c2); };
  const Tecido az{"#7A86A8", "#56628A", "#424C70", "#2A3250"}, mr{"#A88A70", "#80644E", "#624A3A", "#3E2C22"};
  p("manoel", "marrom2", capa({"#F2E2AC", "#D8C07C", "#B89C5C", "#7C6636"}, az), "", "#2E2428", "#1A1418"); p("miguel", "marrom2", capa({"#F2E2AC", "#D8C07C", "#B89C5C", "#7C6636"}, mr), "", "#6E4628", "#472C18"); p("manoel0", "marrom2", terno(az), "", "#2E2428", "#1A1418"); p("miguel0", "marrom2", terno(mr), "", "#6E4628", "#472C18");
  p("guri", "marrom", simples({"#FF9A5A", "#F0702E", "#C8541E", "#8A3410"}, "#2E4A8A", "#2E4A8A"), "", "#3A2A24", "#221814"); p("pm1", "func", simples({"#8AA0C0", "#5E7698", "#48607E", "#2C3E56"}, "#2A2430"), "quepe", "#3A2A24", "#221814"); p("det", "marrom2", terno({"#9A8A78", "#74665A", "#5A4E46", "#38302C"}), "coco2", "#5A5058", "#38303A"); p("det0", "marrom2", simples({"#F4F0E8", "#DCD6CC", "#BEB6AE", "#8A827E"}, "#3A2820"), "", "#5A5058", "#38303A");
  p("esposa", "moderna", vestido({"#F0A0B0", "#D86A84", "#B04E68", "#7A3046"}, "#FFF6E8"), "coque", "#5A3424", "#3A2016"); p("garcom", "moderna", vestido({"#8AD0C0", "#4AA08E", "#388072", "#205248"}, "#FFFFFF"), "coque", "#C8682A", "#8E4418"); p("vizinha", "moderna", vestido({"#C8A8E0", "#9A74C0", "#7A5AA0", "#50386E"}, "#EDE4F4"), "coque", "#8A8490", "#5E5866");
  for (auto n : {"manoel", "miguel", "manoel0", "miguel0", "guri", "pm1", "det0"}) EL()[n].topo = -.20;
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
