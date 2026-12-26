// Abertura de 3 s da Cacareco: a pergunta, com a rinoceronte a cair na sala na palavra dela (quadro 45).
#include "historia.hpp"
#include "../cacareco/personagens.hpp"
#include "../../.claude/skills/historias-brasil/biblioteca/bandeira.hpp"
#include "cena.hpp"
#include "som.hpp"
Historia historia() { return {.nq = NQ, .clipes = cenas(), .emendas = {}, .som = audio::som}; }
