// tempos.hpp : os quadros que mandam em tudo (30 por segundo). Saem do comando "voz". Voz nova: mude aqui.
#pragma once
const int PARAR = 74, T_B = 96, DORMIR = 137, SANGUE = 198;                        // "mais parar!" | comer, dormir, "sangravam"
const int T_C = 223, ANO = 259;                                                    // Estrasburgo, "1518"
const int T_D = 305, FESTA = 350, ROSTO = 394;                                     // "Nao tinha musica", "festa", "rosto dela"
const int T_E = 458, TRINTA = 508, T_F = 551, QUATRO = 592;                        // "30 pessoas" | "400"
const int T_G = 622, DESMAIA = 641, LEVANTA = 669, VOLTA = 698;                    // cai, levanta, volta
const int T_H = 729, QUENTE = 798, T_I = 827, MAIS = 883;                          // "sangue quente" | "ainda mais"
const int T_J = 909, BANDA = 1002, T_K = 1011, PUXOU = 1034;                       // "uma banda" | "puxou"
const int T_L = 1080, QUINZE = 1136;                                               // "15 mortos por dia"
const int T_M = 1178, T_N = 1308, VERMELHOS = 1354, PARARAM = 1413;                // carroca | sapatos vermelhos, "pararam"
const int T_O = 1446, T_P = 1548, NQ = 1640;                                       // ninguem sabe | "So se sabe que, de repente, no meio da rua..."
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (quadros negativos) e esses quadros sao o fim do filme (cena P).
const int LO = T_P - 9 - NQ, PE = -56;                                             // comeco da cena A | o pe comeca a mexer sozinho
