// tempos.hpp : os quadros que mandam em tudo (30 por segundo). Saem do comando "voz". Voz nova: mude aqui.
#pragma once
const int BRILHA = 45, PARA = 90, T_B = 125, CORPO = 170;
const int T_C = 230, T_D = 285, T_E = 385, T_F = 470, AZUL = 510, LEVA = 550, T_G = 600, T_H = 670;
const int T_I = 760, PO_Q = 810, T_J = 850, VIG = 930, T_K = 980, DISPARA = 1040, DEFEITO = 1090, T_L = 1140, RAD = 1170;
const int T_M = 1210, CEM = 1250, T_N = 1330, CAI = 1360, T_O = 1410, AVISO = 1450, T_P = 1530, NQ = 1610;
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (quadros negativos) e esses quadros sao o fim do filme (cena P).
const int LO = T_P - 9 - NQ;
