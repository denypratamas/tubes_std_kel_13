#include "balatro.h"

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

void countSuits(adrCard cards[], int n, int suitCount[]) {
    for (int s = 0; s < 4; s++) {
        suitCount[s] = 0;
    }
    for (int i = 0; i < n; i++) {
        suitCount[cards[i]->info.suit]++;
    }
}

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

void showPokerHandInfo(Game G, HandType type) {
    PokerHand ph = G.handTypes[type];
    cout << "Poker Hand: " << ph.name << " (Lv." << ph.level << ")"
         << " | Base Chips: " << ph.baseChips
         << " | Base Mult: " << ph.baseMult << endl;
}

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

Score calculateBaseScore(Game G, HandType type) {
    Score S;
    S.chips = G.handTypes[type].baseChips;
    S.mult = G.handTypes[type].baseMult;
    S.total = S.chips * S.mult;
    return S;
}