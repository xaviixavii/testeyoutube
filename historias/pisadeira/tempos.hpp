// tempos.hpp : os quadros que mandam em tudo (30 por segundo). Saem do comando "voz". Voz nova: mude aqui.
#pragma once
const int NAO = 54, T_B = 105, T_C = 175, PISA = 263, T_D = 301, VOZ = 398, T_E = 436;                 // "nao dorme" | "ela ta la em cima" | "ela desce", "pisa" | nao mexe, a voz | o nome
const int T_F = 493, ESCOLHE = 687, T_G = 714, CHEIA = 790, T_H = 822, T_I = 887, SONO = 955;          // Minas, "escolhendo" | "barriga cheia" | a avo | "paralisia do sono"
const int MENTE = 997, CORPO = 1030, T_J = 1080, T_K = 1176, T_M = 1254, COSTAS = 1345, T_N = 1378;    // "a mente", "o corpo" | Canada | Japao | os estudos | "a vo tava certa"
const int T_P = 1432, LUZ_ = 1537, NQ = 1592;                                                          // o fim, "apagar a luz"
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (quadros negativos) e esses quadros sao o fim do filme (cena P).
const int LO = T_P - 9 - NQ, APAGA = LUZ_ - NQ;
