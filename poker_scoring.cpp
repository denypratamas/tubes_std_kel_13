#include "balatro.h"

// Menginisialisasi tabel 9 jenis kombinasi Poker Hand beserta base chips, base mult, dan level awalnya
void initializeHandTypes(Game &G) {
    G.handTypes[HIGH_CARD]       = {HIGH_CARD, "High Card", 5, 1, 1};
    G.handTypes[PAIR]            = {PAIR, "Pair", 10, 2, 1};
    G.handTypes[TWO_PAIR]        = {TWO_PAIR, "Two Pair", 20, 2, 1};
    G.handTypes[THREE_OF_A_KIND] = {THREE_OF_A_KIND, "Three of a Kind", 30, 3, 1};
    G.handTypes[STRAIGHT]        = {STRAIGHT, "Straight", 30, 4, 1};
    G.handTypes[FLUSH]           = {FLUSH, "Flush", 35, 4, 1};
    G.handTypes[FULL_HOUSE]      = {FULL_HOUSE, "Full House", 40, 4, 1};
    G.handTypes[FOUR_OF_A_KIND]  = {FOUR_OF_A_KIND, "Four of a Kind", 60, 7, 1};
    G.handTypes[STRAIGHT_FLUSH]  = {STRAIGHT_FLUSH, "Straight Flush", 100, 8, 1};
}

// Mengambil semua kartu yang sedang dipilih di hand ke dalam array cards dan mengembalikan jumlahnya
int getSelectedCards(Deck D, adrCard cards[]) {
    int n = 0;
    adrSuit P = D.first;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            if (C->info.status == IN_HAND && C->info.selected && n < MAX_PLAY) {
                cards[n++] = C;
            }
            C = C->next;
        }
        P = P->next;
    }
    return n;
}

// Menghitung frekuensi kemunculan setiap rank (2-14) dari daftar kartu yang diberikan
void countRanks(adrCard cards[], int n, int rankCount[]) {
    for (int r = 0; r <= 14; r++) {
        rankCount[r] = 0;
    }
    for (int i = 0; i < n; i++) {
        int r = cards[i]->info.rank;
        if (r >= 2 && r <= 14) {
            rankCount[r]++;
        }
    }
}

// Menghitung frekuensi kemunculan setiap suit (0-3) dari daftar kartu yang diberikan
void countSuits(adrCard cards[], int n, int suitCount[]) {
    for (int s = 0; s < 4; s++) {
        suitCount[s] = 0;
    }
    for (int i = 0; i < n; i++) {
        suitCount[cards[i]->info.suit]++;
    }
}

// Mengecek apakah 5 kartu yang dimainkan membentuk kombinasi Flush (semua suit sama)
bool isFlush(adrCard cards[], int n) {
    if (n != 5) return false;
    int suitCount[4];
    countSuits(cards, n, suitCount);
    for (int s = 0; s < 4; s++) {
        if (suitCount[s] == 5) {
            return true;
        }
    }
    return false;
}

// Mengecek apakah 5 kartu yang dimainkan membentuk kombinasi Straight (rank berurutan)
bool isStraight(adrCard cards[], int n) {
    if (n != 5) return false;
    int rankCount[15];
    countRanks(cards, n, rankCount);

    // Pastikan tidak ada rank yang kembar
    for (int r = 2; r <= 14; r++) {
        if (rankCount[r] > 1) return false;
    }

    // Kasus khusus Ace rendah: A-2-3-4-5
    if (rankCount[14] == 1 && rankCount[2] == 1 &&
        rankCount[3] == 1 && rankCount[4] == 1 && rankCount[5] == 1) {
        return true;
    }

    // Kasus berurutan standar (termasuk 10-J-Q-K-A saat start = 10)
    for (int start = 2; start <= 10; start++) {
        if (rankCount[start] == 1 &&
            rankCount[start + 1] == 1 &&
            rankCount[start + 2] == 1 &&
            rankCount[start + 3] == 1 &&
            rankCount[start + 4] == 1) {
            return true;
        }
    }
    return false;
}

// Mengevaluasi kartu yang dipilih di Deck dan menentukan tipe kombinasi Poker Hand tertinggi
HandType evaluatePokerHand(Deck D) {
    adrCard cards[MAX_PLAY];
    int n = getSelectedCards(D, cards);
    if (n == 0) return HIGH_CARD;

    int rankCount[15];
    countRanks(cards, n, rankCount);

    bool hasFour = false;
    bool hasThree = false;
    int pairCount = 0;

    for (int r = 2; r <= 14; r++) {
        if (rankCount[r] == 4) hasFour = true;
        else if (rankCount[r] == 3) hasThree = true;
        else if (rankCount[r] == 2) pairCount++;
    }

    bool flush = isFlush(cards, n);
    bool straight = isStraight(cards, n);

    if (straight && flush) return STRAIGHT_FLUSH;
    if (hasFour) return FOUR_OF_A_KIND;
    if (hasThree && pairCount == 1) return FULL_HOUSE;
    if (flush) return FLUSH;
    if (straight) return STRAIGHT;
    if (hasThree) return THREE_OF_A_KIND;
    if (pairCount == 2) return TWO_PAIR;
    if (pairCount == 1) return PAIR;
    return HIGH_CARD;
}

// Memfilter kartu mana saja yang ikut dihitung skornya (scoring cards) sesuai tipe HandType
int getScoringCards(adrCard cards[], int n, HandType type, adrCard scoringCards[]) {
    int count = 0;
    if (n == 0) return 0;

    // Kelima kartu ikut scoring pada kombinasi ini
    if (type == STRAIGHT_FLUSH || type == FULL_HOUSE || type == FLUSH || type == STRAIGHT) {
        for (int i = 0; i < n; i++) {
            scoringCards[count++] = cards[i];
        }
        return count;
    }

    int rankCount[15];
    countRanks(cards, n, rankCount);

    if (type == FOUR_OF_A_KIND) {
        for (int i = 0; i < n; i++) {
            if (rankCount[cards[i]->info.rank] == 4) {
                scoringCards[count++] = cards[i];
            }
        }
    } else if (type == THREE_OF_A_KIND) {
        for (int i = 0; i < n; i++) {
            if (rankCount[cards[i]->info.rank] == 3) {
                scoringCards[count++] = cards[i];
            }
        }
    } else if (type == TWO_PAIR || type == PAIR) {
        for (int i = 0; i < n; i++) {
            if (rankCount[cards[i]->info.rank] == 2) {
                scoringCards[count++] = cards[i];
            }
        }
    } else {
        // HIGH_CARD: hanya kartu dengan rank tertinggi yang dihitung
        int maxIdx = 0;
        for (int i = 1; i < n; i++) {
            if (cards[i]->info.rank > cards[maxIdx]->info.rank) {
                maxIdx = i;
            }
        }
        scoringCards[count++] = cards[maxIdx];
    }

    return count;
}

// Menampilkan nama, level, base chips, dan base mult dari tipe Poker Hand tertentu
void showPokerHandInfo(Game G, HandType type) {
    PokerHand ph = G.handTypes[type];
    cout << "Poker Hand: " << ph.name << " (Lv." << ph.level << ")"
         << " | Base Chips: " << ph.baseChips
         << " | Base Mult: " << ph.baseMult << endl;
}

// Mengembalikan nilai chips dari satu kartu (2-10 sesuai angka, J/Q/K = 10, Ace = 11)
int getCardChips(Card C) {
    if (C.rank >= 2 && C.rank <= 10) {
        return C.rank;
    }
    if (C.rank >= 11 && C.rank <= 13) {
        return 10;
    }
    if (C.rank == 14) {
        return 11;
    }
}

// Menghitung skor awal (base chips dan base mult) berdasarkan tipe Poker Hand
Score calculateBaseScore(Game G, HandType type) {
    Score S;
    S.chips = G.handTypes[type].baseChips;
    S.mult = G.handTypes[type].baseMult;
    S.total = S.chips * S.mult;
    return S;
}

// Menambahkan nilai chips dari setiap scoring card ke dalam struktur Score
void applyCardScore(Deck D, HandType type, Score &S) {
    adrCard cards[MAX_PLAY];
    int n = getSelectedCards(D, cards);

    adrCard scoring[MAX_PLAY];
    int m = getScoringCards(cards, n, type, scoring);

    cout << "Scoring Cards: ";
    for (int i = 0; i < m; i++) {
        int cChips = getCardChips(scoring[i]->info);
        S.chips += cChips;
        cout << rankToString(scoring[i]->info.rank) << " "
             << suitToString(scoring[i]->info.suit) << " (+" << cChips << " Chips)";
        if (i < m - 1) cout << ", ";
    }
    cout << endl;
    S.total = S.chips * S.mult;
}

// Menerapkan efek semua Joker aktif secara berurutan dari kiri ke kanan pada Score
void applyJokerEffects(JokerList L, Deck D, HandType type, Score &S) {
    adrCard cards[MAX_PLAY];
    int n = getSelectedCards(D, cards);
    adrCard scoring[MAX_PLAY];
    int m = getScoringCards(cards, n, type, scoring);

    // Traversal DLL dari kiri ke kanan (L.first -> L.last)
    adrJoker P = L.first;
    while (P != NULL) {
        if (isJokerActive(P->info, type)) {
            int triggerCount = 1;

            // Khusus Joker bersyarat suit (misal Greedy Joker: +3 Mult per scoring card Diamond)
            if (P->info.requireSuit) {
                triggerCount = 0;
                for (int i = 0; i < m; i++) {
                    if (scoring[i]->info.suit == P->info.requiredSuit) {
                        triggerCount++;
                    }
                }
            }

            for (int t = 0; t < triggerCount; t++) {
                if (P->info.effect == ADD_CHIPS) {
                    S.chips += P->info.value;
                    cout << "  [Joker: " << P->info.name << "] +" << P->info.value
                         << " Chips -> Chips: " << S.chips << endl;
                } else if (P->info.effect == ADD_MULT) {
                    S.mult += P->info.value;
                    cout << "  [Joker: " << P->info.name << "] +" << P->info.value
                         << " Mult -> Mult: " << S.mult << endl;
                } else if (P->info.effect == MULTIPLY_MULT) {
                    S.mult *= P->info.value;
                    cout << "  [Joker: " << P->info.name << "] x" << P->info.value
                         << " Mult -> Mult: " << S.mult << endl;
                }
            }
        }
        P = P->next;
    }
    S.total = S.chips * S.mult;
}

// Menghitung skor akhir dengan menggabungkan base score, skor kartu, dan efek Joker
Score calculateFinalScore(Game G, HandType type) {
    Score S = calculateBaseScore(G, type);
    applyCardScore(G.deck, type, S);
    applyJokerEffects(G.jokers, G.deck, type, S);
    S.total = S.chips * S.mult;
    return S;
}

// Menampilkan rincian akhir Chips, Mult, dan total Hand Score ke layar
void showScoreBreakdown(Score S) {
    cout << "Final -> Chips: " << S.chips
         << " | Mult: " << S.mult
         << " | Hand Score: " << S.total << endl;
}