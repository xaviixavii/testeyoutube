// tempos.hpp : os quadros que mandam em tudo (30 por segundo). Saem do comando "voz". Voz nova: mude aqui.
#pragma once
const int NAO = 48, T_B = 95, T_C = 165, PISA = 240, T_D = 275, VOZ = 340, T_E = 405;                 // "nao dorme" | "ela ta la em cima" | "ela desce", "pisa" | nao mexe, a voz | o nome
const int T_F = 460, ESCOLHE = 620, T_G = 660, CHEIA = 740, T_H = 770, T_I = 840, SONO = 910;          // Minas, "escolhendo" | "barriga cheia" | a avo | "paralisia do sono"
const int MENTE = 970, CORPO = 1010, T_J = 1060, T_K = 1150, T_M = 1240, COSTAS = 1340, T_N = 1400;    // "a mente", "o corpo" | Canada | Japao | os estudos | "a vo tava certa"
const int T_P = 1450, LUZ_ = 1570, NQ = 1640;                                                          // o fim, "apagar a luz"
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (quadros negativos) e esses quadros sao o fim do filme (cena P).
const int LO = T_P - 9 - NQ, APAGA = LUZ_ - NQ;
