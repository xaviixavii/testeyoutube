// Cacareco, a rinoceronte que recebeu cerca de 100 mil votos em Sao Paulo, em 1959. Fontes em fontes.md.
#include "historia.hpp"
#include "plano.hpp"
#include "som.hpp"
Historia historia() {
  EL()["jorn"] = Personagem(personagem("juiz2")).veste(terno({"#FFD868", "#F2B32E", "#C98A18", "#80520C"})).usa("coco2");      // o jornalista: amarelo
  return {.nq = NQ, .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
