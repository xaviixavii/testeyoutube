// O Corpo-Seco, o video longo: as versoes da lenda e a ciencia. Fontes em fontes.md.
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
  p("pai", "marrom2", camisa({"#C8BCA8", "#A4967E", "#847660", "#56493A"}, "#4A3E34"), "aba", "#C8C0C4", "#948C92"); EL()["pai"] = EL()["pai"].comBigode("#C8C0C4", 1.05, "escova");
  p("pedro", "marrom", camisa({"#8AD0B8", "#4EA88C", "#38806A", "#1E4E40"}, "#4A3A50"), "aba", "#3A2820", "#241812"); p("cientista", "moderna", vestido({"#FFFFFF", "#F0F4FA", "#C4D0E4", "#8E9CB8"}, "#4A8AC8"), "coque", "#4A3028", "#2E1C16");
  p("avo", "moderna", xale(), "touca", "#E4E0E8", "#B0AABA"); p("moco", "marrom2", camisa({"#7AC0F0", "#4A94D8", "#3472AE", "#1E4A78"}, "#3A3A52"), "", "#5A3828", "#38221A"); p("menino", "marrom2", camisa({"#FFD868", "#F2B32E", "#C98A18", "#80520C"}, "#3A3A52"), "", "#2E2428", "#1A1418"); p("menina", "moderna", vestido({"#F8A8C0", "#E8708E", "#B84A68", "#742A40"}), "", "#5A3828", "#38221A");
  p("cera", "marrom2", camisa({"#E8C888", "#C89A5A", "#98703A", "#5E4420"}, "#5A4A3A"), "", "#5A4630", "#382A1C");
  // o Unhudo: a mesma casca, com camisa de roca verde
  EL()["unhudo"] = Personagem(personagem("marrom")).veste([](Canvas& c, double, double b, double h, double, bool) { tecido(c, b, h, {"#6E9A5A", "#4E7A40", "#38602E", "#20401C"}); for (double x : {-.20, -.09, .03, .13, .22}) c.drawPath(cur({{x, .1}, {x + .02, .5 * h}, {x - .01, h}}), S(.014, "#1C3018", .7)); cheio(c, ret(-.13, .52, .03, .70, .01), F("#C8A060"), .014); }).usa("").corpo(.21, .29, .98, .10); EL()["unhudo"].manga = "#4E7A40"; EL()["unhudo"].calca = "#6A523C";
  return {.nq = NQ + (getenv("CAUDA") ? atoi(getenv("CAUDA")) : 0), .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
