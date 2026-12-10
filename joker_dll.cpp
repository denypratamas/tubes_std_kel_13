#include "balatro.h"

namespace {
    
    bool isNodeInJokerList(JokerList L, adrJoker target) {
    adrJoker current = L.first;

    while (current != nullptr) {
        if (current == target) {
            return true;
        }
        current = current->next;
    }

    return false;
}

    const char* jokerEffectName(JokerEffect effect) {
    switch (effect) {
        case ADD_CHIPS:
            return "ADD_CHIPS";
        case ADD_MULT:
            return "ADD_MULT";
        case MULTIPLY_MULT:
            return "MULTIPLY_MULT";
        default:
            return "UNKNOWN_EFFECT";
    }
}

const char* jokerHandName(HandType type) {
    switch (type) {
        case HIGH_CARD:
            return "High Card";
        case PAIR:
            return "Pair";
        case TWO_PAIR:
            return "Two Pair";
        case THREE_OF_A_KIND:
            return "Three of a Kind";
        case STRAIGHT:
            return "Straight";
        case FLUSH:
            return "Flush";
        case FULL_HOUSE:
            return "Full House";
        case FOUR_OF_A_KIND:
            return "Four of a Kind";
        case STRAIGHT_FLUSH:
            return "Straight Flush";
        default:
            return "Unknown Hand";
    }
}

const char* jokerSuitName(Suit suit) {
    switch (suit) {
        case HEART:
            return "Heart";
        case DIAMOND:
            return "Diamond";
        case CLUB:
            return "Club";
        case SPADE:
            return "Spade";
        default:
            return "Unknown Suit";
    }
}

}

void createJokerList(JokerList &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrJoker createJoker(infotypeJoker data) {
    adrJoker P = new ElmJoker;

    P->info = data;
    P->next = nullptr;
    P->prev = nullptr;

    return P;
}

void insertFirstJoker(JokerList &L, adrJoker P) {
    if (P == nullptr || isNodeInJokerList(L, P)) {
        return;
    }

    P->prev = nullptr;
    P->next = L.first;

    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        L.first->prev = P;
        L.first = P;
    }
}

void insertLastJoker(JokerList &L, adrJoker P) {
    if (P == nullptr || isNodeInJokerList(L, P)) {
        return;
    }

    P->next = nullptr;
    P->prev = L.last;

    if (L.last == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        L.last->next = P;
        L.last = P;
    }
}

void insertAfterJoker(JokerList &L, adrJoker Prec, adrJoker P) {
    if (Prec == nullptr || P == nullptr || Prec == P) {
        return;
    }

    if (!isNodeInJokerList(L, Prec) || isNodeInJokerList(L, P)) {
        return;
    }

    adrJoker afterPrec = Prec->next;

    P->prev = Prec;
    P->next = afterPrec;
    Prec->next = P;

    if (afterPrec != nullptr) {
        afterPrec->prev = P;
    } else {
        L.last = P;
    }
}

void deleteFirstJoker(JokerList &L, adrJoker &P) {
    P = nullptr;

    if (L.first == nullptr) {
        L.last = nullptr;
        return;
    }

    P = L.first;

    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.first = P->next;
        L.first->prev = nullptr;
    }

    P->next = nullptr;
    P->prev = nullptr;
}

