// O cesio-137 e Maria Gabriela Ferreira. Goiania, 1987. Fontes em fontes.md.
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  auto p = [](const char* n, const char* base, Roupa r, const char* chapeu, const char* c1, const char* c2) { EL()[n] = Personagem(personagem(base)).veste(r).usa(chapeu).cabelo(c1, c2); EL()[n].topo = -.20; };
  auto camisa = [](Tecido t, const char* calca) { return simples(t, calca, calca); };
  p("dono", "marrom2", camisa({"#F08A5A", "#D8582E", "#AE3E1C", "#742610"}, "#3A3A52"), "", "#2E2428", "#1A1418"); EL()["dono"] = EL()["dono"].comBigode("#2E2428", 1, "escova"); p("irmao", "marrom2", camisa({"#8AC8B0", "#4A9A80", "#387A64", "#205040"}, "#4A3A30"), "", "#4A3028", "#2E1C16"); p("amigo", "marrom", camisa({"#FFD868", "#F2B32E", "#C98A18", "#80520C"}, "#2E4A8A"), "", "#3A2A24", "#221814");
  p("catador1", "marrom", camisa({"#9AB0D8", "#6A86B8", "#4E6894", "#2E4264"}, "#5A4636"), "", "#2E2428", "#1A1418"); p("catador2", "marrom2", camisa({"#D8C8A0", "#B8A070", "#8E7A50", "#5A4C30"}, "#3E4A5E"), "", "#6E4628", "#472C18"); p("velho", "marrom2", camisa({"#D8D8E8", "#B0B0CC", "#8A8AAC", "#5A5A7C"}, "#3A3A4A"), "", "#D8D4DC", "#A8A2B0");
  p("fisico", "marrom2", camisa({"#FFFFFF", "#ECEEF6", "#BCC2D6", "#8088A4"}, "#4A5A7A"), "", "#4A3428", "#2E1E18"); p("tecnico", "func", macacao(), "", "#4A3428", "#2E1E18");
  p("maria", "moderna", vestido({"#FFB0A0", "#F0705E", "#C44E42", "#842E2A"}, "#FFF6E8"), "coque", "#2E2024", "#1A1014"); p("prima", "moderna", vestido({"#C8A8E0", "#9A74C0", "#7A5AA0", "#50386E"}, "#EDE4F4"), "coque", "#6E4628", "#472C18"); p("moca", "moderna", vestido({"#8AD0C0", "#4AA08E", "#388072", "#205248"}, "#FFFFFF"), "coque", "#8A4A28", "#5A2E18");
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
