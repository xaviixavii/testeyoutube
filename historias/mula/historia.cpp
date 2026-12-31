// A Mula sem Cabeca: lenda contada no interior do Brasil. Fontes em fontes.md. O fim emenda no comeco (anel.sh).
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  auto p = [](const char* n, const char* base, Roupa r, const char* chapeu, const char* c1, const char* c2) { EL()[n] = Personagem(personagem(base)).veste(r).usa(chapeu).cabelo(c1, c2); EL()[n].topo = -.20; };
  auto camisa = [](Tecido t, const char* calca) { return simples(t, calca, calca); };
  p("voce", "marrom2", camisa({"#7AC0F0", "#4A94D8", "#3472AE", "#1E4A78"}, "#3A3A52"), "", "#5A3828", "#38221A");
  p("moca", "moderna", vestido({"#FFFFFF", "#F4E8EC", "#D0BCCC", "#9A8098"}), "", "#3A2420", "#241414");
  p("padre", "marrom2", vestido({"#5A5668", "#383444", "#2A2634", "#1A1722"}), "", "#A8A2AA", "#7E7882");
  p("heroi", "marrom", camisa({"#F0685A", "#D83A30", "#A8261E", "#701612"}, "#4A3E34"), "aba", "#2E2428", "#1A1418");
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
