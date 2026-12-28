// tempos.hpp : os quadros que mandam em tudo (30 por segundo). Saem do comando "voz". Voz nova: mude aqui.
#pragma once
const int ABRACA = 66, T_B = 92, T_C = 146, MORTO = 206, T_D = 240, T_E = 288;                      // "te abraca" | "nunca mais" | cara, "e um morto" | "nem a terra quis"
const int MAE = 352, T_F = 394, NEM = 460, T_G = 526, T_H = 584, FORA = 634, T_I = 676;             // "propria mae" | a praga | enterro | "do lado de fora"
const int FUNDO = 712, CUSPIU = 764, T_J = 816, T_K = 862, T_L = 914, T_M = 1010, T_N = 1084;       // de novo, "cuspiu" | ceu | inferno | bombeiros | caverna
const int NOME = 1140, T_O = 1204, GRITO = 1262, T_Q = 1300, PERTO = 1410, T_R = 1460, SECA = 1540; // a serra | "os gritos" | de dia, "chegar perto" | "a mao seca"
const int T_P = 1590, NQ = 1700;                                                                    // "lembra bem disso:"
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (quadros negativos) e esses quadros sao o fim do filme (cena P).
const int LO = T_P - 9 - NQ;
