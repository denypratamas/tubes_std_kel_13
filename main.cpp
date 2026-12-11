#include "balatro.h"
#include <iostream>
using namespace std;


const int JUMLAH_KATALOG = 7;
Joker katalog[JUMLAH_KATALOG] = {
    {1, "Joker",        "+4 Mult",                       ADD_MULT,      4,  false, HIGH_CARD, false, HEART,   4},
    {2, "Jolly Joker",  "+8 Mult jika ada Pair",         ADD_MULT,      8,  true,  PAIR,      false, HEART,   4},
    {3, "Sly Joker",    "+50 Chips jika ada Pair",       ADD_CHIPS,     50, true,  PAIR,      false, HEART,   3},
    {4, "Droll Joker",  "+10 Mult jika Flush",           ADD_MULT,      10, true,  FLUSH,     false, HEART,   5},
    {5, "Greedy Joker", "+3 Mult per scoring card Diamond", ADD_MULT,   3,  false, HIGH_CARD, true,  DIAMOND, 5},
    {6, "Joker Pengali","x2 Mult",                       MULTIPLY_MULT, 2,  false, HIGH_CARD, false, HEART,   6},
    {7, "Joker Chips",  "+20 Chips",                     ADD_CHIPS,     20, false, HIGH_CARD, false, HEART,   3}
};
