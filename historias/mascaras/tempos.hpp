// tempos.hpp : os quadros que mandam em tudo (30 por segundo). Saem do comando "voz". Voz nova: mude aqui.
#pragma once
const int CHUMBO = 65, DESCE = 108;                                                // "mascaras de chumbo" | "nunca mais desceram!"
const int T_B = 142, PIPA = 196, ACHOU = 236, MORTOS = 256;                        // tres dias depois | pipa, "achou", "mortos"
const int T_C = 286, ANO = 306, T_D = 367, SINAIS = 440;                           // Niteroi, "1966" | "sem nenhum sinal"
const int T_E = 492, H16 = 570, T_S = 660, T_U = 738, PROT = 770, AGUARDA = 807;   // bilhete | 18:30 no morro | bilhete outra vez
const int T_F = 840, T_G = 885, T_H = 950, DESCEM = 1036;                          // sinal de quem? | oficina | onibus
const int T_I = 1079, IGUAL = 1130, AGUA = 1158, T_J = 1194, RELOGIO = 1266;       // capas iguais | bar
const int T_K = 1301, LUZ_Q = 1362, T_L = 1452, CAUSA = 1505;                      // a luz laranja | sem causa
const int T_M = 1540, T_P = 1586, NQ = 1660;                                       // 60 anos depois | "ninguem sabe por que, naquela tarde..."
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (quadros negativos) e esses quadros sao o fim do filme (cena P).
const int LO = T_P - 9 - NQ, POE = -30;                                            // comeco da cena A | poem a mascara
