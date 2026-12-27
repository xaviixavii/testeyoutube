// A praga da danca: a cidade que nao conseguia parar. Estrasburgo, 1518. Fontes em fontes.md.
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  auto p = [](const char* n, const char* base, Roupa r, const char* chapeu, const char* c1, const char* c2) { EL()[n] = Personagem(personagem(base)).veste(r).usa(chapeu).cabelo(c1, c2); };
  p("trof", "moderna", vestido({"#FFE27A", "#FFC62E", "#E09A1A", "#A0660E"}, "#FFF6E8"), "touca", "#C8502A", "#8E3418");      // a primeira: amarelo, que ninguem mais usa
  p("m_azul", "moderna", vestido({"#7A9AD0", "#4A6AA8", "#3A5488", "#243860"}, "#EFE6DA"), "coque", "#5A3A28", "#38241A"); p("m_verde", "moderna", vestido({"#7AB08A", "#4A8A62", "#3A6E4E", "#224832"}, "#F0E8DC"), "touca", "#8A5A34", "#5E3A1E"); p("m_roxa", "moderna", vestido(), "touca", "#3A2A28", "#221818"); p("m_rosa", "moderna", vestido({"#E09AA8", "#C06A80", "#9E5068", "#6A3044"}, "#F4ECE4"), "coque", "#D8A04A", "#A0702A"); p("m_creme", "moderna", vestido({"#C8B090", "#A08864", "#846E50", "#584630"}, "#F4ECE4"), "touca", "#7A4A2A", "#522E18");
  p("h_marrom", "marrom", simples({"#B08A68", "#8A6646", "#6E5036", "#483220"}, "#3A2820"), "plana2", "#5A3A24", "#3A2418"); p("h_verde", "velho2", simples({"#7AAE6A", "#4E8A4A", "#3E7040", "#264A2A"}, "#3A2820"), "", "#8A5A34", "#5E3A1E"); p("h_azul", "marrom", simples({"#6A90B8", "#42688E", "#345474", "#20384E"}, "#3A2820"), "plana", "#2E2428", "#1A1418"); p("h_velho", "velho1", simples({"#A88A98", "#806474", "#684E5E", "#44303E"}, "#3A2820"), "", "#C9C4CC", "#9A949E"); p("h_ocre", "marrom", simples({"#D89A5A", "#B0743A", "#8E5C2C", "#5E3A18"}, "#3A2820"), "", "#6A4426", "#442A16"); p("h_cinza", "op", simples({"#9A98A8", "#706E80", "#5A5868", "#3A3846"}, "#3A2820"), "plana2", "#4A3428", "#2E2018"); p("h_marido", "marrom", simples({"#6AB0A8", "#3E8880", "#306C66", "#1C4644"}, "#3A2820"), "plana2", "#5A3A24", "#3A2418");
  p("medico1", "barba", terno({"#6A4A8A", "#4A2E6A", "#382252", "#221436"}), "plana", "#D8D4DA", "#A8A2AC"); EL()["medico1"].barba = "#E4E0E6"; p("medico2", "leitor", terno({"#3E6A5A", "#264C40", "#1C3A32", "#10241E"}), "plana2", "#5A3A24", "#3A2418");
  p("musico1", "ajud", simples({"#F0705A", "#C83E34", "#A02E2A", "#6A1A1C"}, "#3A2820"), "capazul", "#5A3A24", "#3A2418"); p("musico2", "marrom", simples({"#6AC08A", "#3A9460", "#2C764C", "#184A2E"}, "#3A2820"), "aba", "#3A2A24", "#221814"); p("musico3", "marrom", simples({"#8A7AD8", "#5E4EB0", "#4A3C90", "#2E2460"}, "#3A2820"), "plana", "#D8A04A", "#A0702A");
  EL()["pal"] = Personagem(personagem("pal")).usa("palheta");
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
