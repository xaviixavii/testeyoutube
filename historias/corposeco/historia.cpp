// O Corpo-Seco, lenda brasileira contada em Ituiutaba (MG). Fontes em fontes.md.
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  auto p = [](const char* n, const char* base, Roupa r, const char* chapeu, const char* c1, const char* c2) { EL()[n] = Personagem(personagem(base)).veste(r).usa(chapeu).cabelo(c1, c2); EL()[n].topo = -.20; };
  auto camisa = [](Tecido t, const char* calca) { return simples(t, calca, calca); };
  const Tecido verm{"#F0685A", "#D83A30", "#A8261E", "#701612"};
  p("filho", "marrom2", camisa(verm, "#3A3A52"), "", "#2E2428", "#1A1418"); EL()["morto"] = EL()["filho"];
  // o Corpo-Seco: casca, com o resto da mesma camisa vermelha
  EL()["seco"] = Personagem(personagem("marrom")).veste([](Canvas& c, double, double b, double h, double, bool) { tecido(c, b, h, {"#B0906E", "#8E7054", "#6A523C", "#453224"}); for (double x : {-.20, -.09, .03, .13, .22}) c.drawPath(cur({{x, .1}, {x + .02, .5 * h}, {x - .01, h}}), S(.014, "#3A261C", .8)); Linha L{{-b * 1.4, -.2}, {b * 1.4, -.2}, {b * 1.4, .52 * h}}; for (int i = 0; i < 9; i++) L.push_back({b * 1.3 - b * 2.6 * (i + 1) / 9., (i % 2 ? .52 : .34) * h + .05 * std::sin(i * 2.)}); cheio(c, pol(L), F(gl({-b, 0}, {b, 0}, {"#C8483E", "#9E2C26", "#6A1A18"})), .022); }).usa("").corpo(.20, .25, .98, .09); EL()["seco"].manga = "#8E7054"; EL()["seco"].calca = "#6E563F";
  p("mae", "moderna", xale(), "coque", "#D8D4DC", "#A8A2B0"); p("padre", "marrom2", vestido({"#5A5668", "#383444", "#2A2634", "#1A1722"}, "#F4F0EA"), "", "#A8A2AA", "#7E7882");
  p("coveiro1", "marrom", camisa({"#9AB0D8", "#6A86B8", "#4E6894", "#2E4264"}, "#5A4636"), "aba", "#2E2428", "#1A1418"); p("coveiro2", "marrom2", camisa({"#A8C88A", "#7A9E5C", "#5E7E44", "#3C542A"}, "#4A3E34"), "aba", "#6E4628", "#472C18");
  for (const char* n : {"bombeiro1", "bombeiro2"}) p(n, "func", farda({"#F0655A", "#D83A36", "#B82A2C", "#741820"}, "#6E161C", "#FFD23E"), "", "#4A3428", "#2E1E18"); EL()["bombeiro2"] = EL()["bombeiro2"].comBigode("#4A3428", 1, "escova");
  p("porteiro", "marrom2", vestido({"#FFFFFF", "#F0F2FA", "#C4CCE4", "#8E98B8"}), "", "#F0EEF2", "#C4C0CA"); EL()["porteiro"] = EL()["porteiro"].comBarba("#F0EEF2"); p("diabo", "marrom", camisa({"#6A3040", "#4A1C2C", "#34101E", "#1E0810"}, "#34101E"), "", "#2A1018", "#14060A");
  p("viajante", "marrom", camisa({"#FFD868", "#F2B32E", "#C98A18", "#80520C"}, "#2E4A8A"), "palheta", "#4A3028", "#2E1C16");
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
