#include "balatro.h"


void createDeck(Deck &D) {
    D.first = NULL;
}

adrSuit createSuit(Suit suit) {
    adrSuit P = new ElmSuit;
    P->info = suit;
    P->next = NULL;
    P->firstChild = NULL;
    return P;
}

adrCard createCard(infotypeCard data) {
    adrCard C = new ElmCard;
    C->info = data;
    C->next = NULL;
    return C;
}

void insertSuit(Deck &D, adrSuit P) {
    if (P == NULL) return;
    if (D.first == NULL) {
        D.first = P;
    } else {
        adrSuit Q = D.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertCard(adrSuit P, adrCard C) {
    if (P == NULL || C == NULL) return;
    if (P->firstChild == NULL) {
        P->firstChild = C;
    } else {
        adrCard Q = P->firstChild;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

adrSuit searchSuit(Deck D, Suit suit) {
    adrSuit P = D.first;
    while (P != NULL) {
        if (P->info == suit) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrCard searchCard(Deck D, int id) {
    adrSuit P = D.first;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            if (C->info.id == id) {
                return C;
            }
            C = C->next;
        }
        P = P->next;
    }
    return NULL;
}

void deleteCard(Deck &D, int id) {
    adrSuit P = D.first;
    while (P != NULL) {
        adrCard prev = NULL;
        adrCard curr = P->firstChild;
        while (curr != NULL) {
            if (curr->info.id == id) {
                if (prev == NULL) {
                    P->firstChild = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        P = P->next;
    }
}

void showDeck(Deck D) {
    adrSuit P = D.first;
    if (P == NULL) {
        cout << "Deck kosong." << endl;
        return;
    }
    while (P != NULL) {
        showCardsBySuit(D, P->info);
        P = P->next;
    }
}

void showCardsBySuit(Deck D, Suit suit) {
    adrSuit P = searchSuit(D, suit);
    if (P == NULL) {
        cout << "Suit tidak ditemukan." << endl;
        return;
    }
    cout << "[" << suitToString(P->info) << "]: ";
    adrCard C = P->firstChild;
    if (C == NULL) {
        cout << "(kosong)";
    }
    while (C != NULL) {
        string statusStr;
        if (C->info.status == IN_DECK) statusStr = "DECK";
        else if (C->info.status == IN_HAND) statusStr = "HAND";
        else if (C->info.status == PLAYED) statusStr = "PLAYED";
        else statusStr = "DISCARD";

        cout << "#" << C->info.id << "(" << rankToString(C->info.rank)
             << " " << suitToString(C->info.suit) << " - " << statusStr << ") ";
        C = C->next;
    }
    cout << endl;
}

int countCardsByStatus(Deck D, CardStatus status) {
    int count = 0;
    adrSuit P = D.first;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            if (C->info.status == status) {
                count++;
            }
            C = C->next;
        }
        P = P->next;
    }
    return count;
}

void clearDeck(Deck &D) {
    adrSuit P = D.first;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            adrCard tempCard = C;
            C = C->next;
            delete tempCard;
        }
        adrSuit tempSuit = P;
        P = P->next;
        delete tempSuit;
    }
    D.first = NULL;
}