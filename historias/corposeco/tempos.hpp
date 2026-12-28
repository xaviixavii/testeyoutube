// tempos.hpp : os quadros que mandam em tudo (30 por segundo). Saem do comando "voz". Voz nova: mude aqui.
#pragma once
const int ABRACA = 56, T_B = 79, T_C = 133, MORTO = 192, T_D = 212, T_E = 253;                      // "te abraca" | "nunca mais" | cara, "e um morto" | "nem a terra quis"
const int MAE = 328, T_F = 363, NEM = 437, T_G = 475, T_H = 533, FORA = 590, T_I = 624;             // "propria mae" | a praga | enterro | "do lado de fora"
const int FUNDO = 672, CUSPIU = 710, T_J = 758, T_K = 796, T_L = 841, T_M = 952, T_N = 1026;       // de novo, "cuspiu" | ceu | inferno | bombeiros | caverna
const int NOME = 1101, T_O = 1145, GRITO = 1216, T_Q = 1243, PERTO = 1370, T_R = 1399, SECA = 1491; // a serra | "os gritos" | de dia, "chegar perto" | "a mao seca"
const int T_P = 1521, NQ = 1640;                                                                    // "lembra bem disso:"
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (quadros negativos) e esses quadros sao o fim do filme (cena P).
const int LO = T_P - 9 - NQ;
