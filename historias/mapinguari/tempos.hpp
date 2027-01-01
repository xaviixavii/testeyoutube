// tempos.hpp : gerado por gera_tempos.py. I(n) = quadro em que comeca a fala n; w(n, i) = quadro da palavra i da fala n; f(n) = fim da fala n.
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (LO) e esses quadros sao o fim do filme (cena P).
#pragma once
#include <vector>
inline const std::vector<std::vector<int>> PALAVRAS{{2,4,12,24,32,48,52,72,78},
{107,113,123,129,136},
{156,161,168,180,183,208,211},
{238,242,257,272,285,288,294,305,317,321,323,330,342,346},
{370,374,376,404,424,431,436,444,448,455,471,481,483,488,502,513,518},
{547,553,574,580,586,594,597},
{623,628,633,636,642,663,665,685,689,691,695,701,705,711,715},
{733,737,746,750,754,759,765,786,807,812,829,839,845,851,859,870,884},
{911,920,945,950,954,956,970,975,984,998,1005,1021,1023,1033,1040,1050,1053,1062,1065},
{1085,1090,1103,1109,1113,1117,1131,1154,1160,1176,1179,1189,1194,1202,1210},
{1238,1255,1264,1284,1290,1306,1311,1316},
{1345,1365,1372,1376}};
inline const std::vector<int> FIM{100,150,231,361,537,611,725,902,1075,1230,1332,1396};
inline int I(int n) { return PALAVRAS[size_t(n)][0]; }
inline int w(int n, int i) { return PALAVRAS[size_t(n)][size_t(i)]; }
inline int f(int n) { return FIM[size_t(n)]; }
const int T_P = 1342, NQ = 1402;
const int LO = T_P - 9 - NQ;
