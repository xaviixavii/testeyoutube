// tempos.hpp : gerado por gera_tempos.py. I(n) = quadro em que comeca a fala n; w(n, i) = quadro da palavra i da fala n; f(n) = fim da fala n.
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (LO) e esses quadros sao o fim do filme (cena P).
#pragma once
#include <vector>
inline const std::vector<std::vector<int>> PALAVRAS{{1,6,13,20,28,37,41,63,71},
{97,102,107,127,129,135,148,161,175},
{195,202,210,214,228,237,245,250,263,267,273,278},
{299,306,314,320,329,339,345,349,360,366},
{401,408,416,426,432,435,456,462,466,481,495,498},
{529,536,554,565,574,581,592,595},
{627,630,651,660,675,682,692},
{719,722,746,749,773,779,785,790,796,800,806,811,827,832,842,851,854,858,870},
{896,900,903,908,916,922,945,946,954,962,974,977},
{1003,1006,1011,1039,1042,1057,1064,1081,1097,1100,1113,1126,1130,1141,1145},
{1179,1184,1190,1210,1214,1221,1244,1251,1256,1260,1266,1278,1290,1302,1320,1323},
{1349,1369,1375}};
inline const std::vector<int> FIM{89,188,291,391,517,614,710,886,992,1171,1335,1404};
inline int I(int n) { return PALAVRAS[size_t(n)][0]; }
inline int w(int n, int i) { return PALAVRAS[size_t(n)][size_t(i)]; }
inline int f(int n) { return FIM[size_t(n)]; }
const int T_P = 1346, NQ = 1404;
const int LO = T_P - 9 - NQ;
