// O Mapinguari: lenda da Amazonia. Fontes em fontes.md. O fim emenda no comeco (anel.sh).
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  auto p = [](const char* n, const char* base, Roupa r, const char* chapeu, const char* c1, const char* c2) { EL()[n] = Personagem(personagem(base)).veste(r).usa(chapeu).cabelo(c1, c2); EL()[n].topo = -.20; };
  auto camisa = [](Tecido t, const char* calca) { return simples(t, calca, calca); };
  p("voce", "marrom2", camisa({"#FFD86A", "#F2B02E", "#C4821E", "#7E4E12"}, "#34405E"), "", "#3A2620", "#241612");
  p("cacador", "marrom", camisa({"#7AC88A", "#3E9458", "#2E7044", "#1A4628"}, "#5A4434"), "palheta", "#2E2428", "#1A1418");
  p("velho", "marrom2", camisa({"#F4E4CC", "#DCC4A4", "#B49A7C", "#7A644E"}, "#6A5446"), "", "#E4E0E8", "#B4AEBC");
  p("cientista", "marrom", camisa({"#F0E0B0", "#D8C080", "#AE9658", "#6E5C32"}, "#7A6440"), "aba", "#6A4630", "#48301F");
  p("gente1", "moderna", vestido({"#FF9AA8", "#E85A72", "#B83A54", "#782034"}), "", "#3A2420", "#241414");
  p("gente2", "marrom2", camisa({"#8AC8FF", "#4A8EE0", "#3468AE", "#1E4078"}, "#3A3A52"), "", "#2A1E1E", "#181010");
  p("gente3", "marrom", camisa({"#FFB870", "#F08A3A", "#BC6222", "#783A10"}, "#4A3E34"), "palheta", "#2E2428", "#1A1418");
  p("gente4", "moderna", vestido({"#C8A0F0", "#9A6AD0", "#7048A4", "#442868"}), "", "#5A3828", "#38221A");
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
