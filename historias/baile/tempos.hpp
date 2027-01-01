// tempos.hpp : gerado por gera_tempos.py. I(n) = quadro em que comeca a fala n; w(n, i) = quadro da palavra i da fala n; f(n) = fim da fala n.
// O filme e um anel: o quadro NQ e o quadro 0. A cena A comeca antes do zero (LO) e esses quadros sao o fim do filme (cena P).
#pragma once
#include <vector>
inline const std::vector<std::vector<int>> PALAVRAS{{4,11,20,33,40,52,60,75,83},
{108,116,122,137,141,151,162,174,185},
{210,219,229,234,248,253,263,270,282,288,298,304},
{326,334,345,351,361,365,375,381,393,402},
{426,432,440,451,457,465,480,488,494,505,520,526},
{556,566,577,582,598,604,615,623},
{648,656,669,679,693,701,714},
{736,742,759,765,779,792,800,808,819,826,837,843,855,864,872,885,890,896,902},
{931,939,947,954,966,974,987,991,1002,1014,1027,1033},
{1056,1061,1072,1085,1095,1108,1114,1124,1136,1141,1156,1160,1167,1179,1186},
{1212,1219,1228,1241,1249,1260,1273,1283,1291,1299,1305,1316,1328,1336,1353,1358},
{1382,1394,1399}};
inline const std::vector<int> FIM{98,199,315,415,546,638,726,920,1046,1202,1371,1420};
inline int I(int n) { return PALAVRAS[size_t(n)][0]; }
inline int w(int n, int i) { return PALAVRAS[size_t(n)][size_t(i)]; }
inline int f(int n) { return FIM[size_t(n)]; }
const int T_P = 1379, NQ = 1426;
const int LO = T_P - 9 - NQ;
