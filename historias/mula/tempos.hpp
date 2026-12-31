// tempos.hpp : gerado por gera_tempos.py. I(n) = quadro em que comeca a fala n; w(n, i) = quadro da palavra i da fala n; f(n) = fim da fala n.
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (LO) e esses quadros sao o fim do filme (cena P).
#pragma once
#include <vector>
inline const std::vector<std::vector<int>> PALAVRAS{{1,4,10,18,31,38,44,66,79,84,94,98,101},
{122,131,136,141,152,157,161,168},
{207,210,211,218,223,238,252,256},
{277,285,288,308,311,316,333,342,351,356,362,367},
{387,404,412,416,430,444,450},
{480,484,489,506,513,516,521,542,544,554,558,576,580,592,596},
{620,625,628,636,641,656,662,667},
{690,703,709,715,721,738,743,746,755,767,770,783,793,811,814,833},
{856,874,881,892,895,914,916,930,937,957,961,966,978,992,1008,1024,1028,1033},
{1064,1072,1079,1083,1105,1109,1116,1118,1127,1130,1147,1158,1160,1171,1176,1180,1206,1218,1219,1233,1238,1240,1246},
{1269,1274,1277,1284,1290,1293,1300,1309,1314,1334,1341,1347},
{1380,1382,1385,1396,1420,1426}};
inline const std::vector<int> FIM{115,201,269,378,469,607,682,847,1054,1261,1366,1434};
inline int I(int n) { return PALAVRAS[size_t(n)][0]; }
inline int w(int n, int i) { return PALAVRAS[size_t(n)][size_t(i)]; }
inline int f(int n) { return FIM[size_t(n)]; }
const int T_P = 1377, NQ = 1444;
const int LO = T_P - 9 - NQ;
