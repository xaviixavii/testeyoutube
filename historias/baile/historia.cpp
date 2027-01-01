// O Baile dos Mortos de Arapoti: lenda do Parana. Fontes em fontes.md. O fim emenda no comeco (anel.sh).
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  auto p = [](const char* n, const char* base, Roupa r, const char* chapeu, const char* c1, const char* c2) { EL()[n] = Personagem(personagem(base)).veste(r).usa(chapeu).cabelo(c1, c2); EL()[n].topo = -.20; };
  auto camisa = [](Tecido t, const char* calca) { return simples(t, calca, calca); };
  p("voce", "marrom2", camisa({"#FFD86A", "#F2B02E", "#C4821E", "#7E4E12"}, "#3E4A68"), "aba", "#3A2620", "#241612");
  p("velho", "marrom2", camisa({"#F4E4CC", "#DCC4A4", "#B49A7C", "#7A644E"}, "#6A5446"), "palheta", "#E4E0E8", "#B4AEBC");
  p("conv1", "marrom", terno({"#5A7AA8", "#3A5680", "#2A4058", "#182638"}), "cartola", "#2E2428", "#1A1418");
  p("conv3", "marrom", terno({"#8A5068", "#663A4E", "#4A2E3E", "#2E1A26"}), "", "#6A4630", "#48301F");
  p("conv2", "moderna", vestido({"#F0A0B8", "#E07A98", "#B04868", "#6E2844"}), "", "#5A3828", "#38221A");
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
