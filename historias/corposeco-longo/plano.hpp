// plano.hpp : junta as tres partes. Cada cena traz as suas chaves de camera e a troca com que entra.
#pragma once
#include "cenas3.hpp"
inline void monta() { static bool feito = false; if (feito) return; feito = true; parte1(); parte2(); parte3(); }
inline vector<Clipe> cenas() { monta(); return F_().C; }
inline vector<Emenda> trocas() { monta(); return F_().E; }
