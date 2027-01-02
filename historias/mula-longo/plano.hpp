// plano.hpp : junta as tres partes do filme, na ordem das falas.
#pragma once
#include "cenas1.hpp"
#include "cenas2.hpp"
#include "cenas3.hpp"
inline void monta() { static bool feito = false; if (feito) return; feito = true; parte1(); parte2(); parte3(); auto& F = F_(); for (size_t i = 0; i + 1 < F.C.size(); i++) F.C[i].q1 = F.ini[i + 1] + 9; }
inline vector<Clipe> cenas() { monta(); return F_().C; }
inline vector<Emenda> trocas() { monta(); return F_().E; }
