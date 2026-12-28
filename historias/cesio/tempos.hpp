// tempos.hpp : os quadros que mandam em tudo (30 por segundo). Saem do comando "voz". Voz nova: mude aqui.
#pragma once
const int BRILHA = 50, PARA = 78, T_B = 110, CORPO = 186;                          // "nao encosta!" | a familia, "no corpo"
const int T_C = 236, T_D = 309, T_E = 421, T_F = 508, AZUL = 566, LEVA = 591, T_G = 637, T_H = 708;   // velas | clinica | ferro-velho | luz azul, "levou" | presente | doentes
const int T_I = 795, PO_Q = 870, T_J = 906, VIG = 980, T_K = 1020, DISPARA = 1086, DEFEITO = 1147, T_L = 1173, RAD = 1224;   // "desconfiou" | onibus | fisico | cesio
const int T_M = 1255, CEM = 1298, T_N = 1375, CAI = 1408, T_O = 1447, AVISO = 1500, T_P = 1587, NQ = 1684;   // estadio | demolidas | "o aviso dela" | "guarda essa regra..."
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (quadros negativos) e esses quadros sao o fim do filme (cena P).
const int LO = T_P - 9 - NQ;
