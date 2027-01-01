// tempos.hpp : gerado por gera_tempos.py. I(n) = quadro em que comeca a fala n; w(n, i) = quadro da palavra i da fala n; f(n) = fim da fala n.
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (LO) e esses quadros sao o fim do filme (cena P).
#pragma once
#include <vector>
inline const std::vector<std::vector<int>> PALAVRAS{{4,11,20,32,45,61,67,78,86},
{115,128,137,145,153},
{176,183,192,205,211,224,232},
{252,259,273,288,294,300,310,318,323,331,335,345,358,364},
{391,395,400,421,439,450,455,468,474,485,498,503,508,516,528,541,546},
{569,579,592,600,605,614,622},
{645,652,660,666,677,690,695,709,714,719,727,735,743,752,757},
{779,783,793,797,805,813,821,834,847,853,865,878,885,895,905,918,927},
{959,972,988,994,1002,1008,1026,1034,1047,1052,1063,1078,1084,1098,1106,1118,1126,1137,1142},
{1165,1173,1186,1194,1202,1210,1226,1242,1250,1261,1268,1277,1283,1291,1299},
{1321,1334,1349,1361,1371,1387,1394,1401},
{1430,1443,1449,1455}};
inline const std::vector<int> FIM{104,166,242,380,559,635,768,948,1154,1311,1419,1473};
inline int I(int n) { return PALAVRAS[size_t(n)][0]; }
inline int w(int n, int i) { return PALAVRAS[size_t(n)][size_t(i)]; }
inline int f(int n) { return FIM[size_t(n)]; }
const int T_P = 1427, NQ = 1479;
const int LO = T_P - 9 - NQ;
