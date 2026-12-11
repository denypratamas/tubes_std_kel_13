#include "balatro.h"
#include <cstdlib>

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

void initializeStandardDeck(Deck &D) {
    clearDeck(D);
    Suit suits[4] = {HEART, DIAMOND, CLUB, SPADE};
    int idCounter = 1;

    for (int s = 0; s < 4; s++) {
        adrSuit suitNode = createSuit(suits[s]);
        insertSuit(D, suitNode);

        for (int r = 2; r <= 14; r++) {
            infotypeCard c;
            c.id = idCounter++;
            c.rank = r;
            c.suit = suits[s];
            c.status = IN_DECK;
            c.selected = false;
            insertCard(suitNode, createCard(c));
        }
    }
}

void drawCards(Deck &D, int amount) {
    int currentHand = countCardsByStatus(D, IN_HAND);
    if (currentHand >= MAX_HAND || amount <= 0) return;

    if (currentHand + amount > MAX_HAND) {
        amount = MAX_HAND - currentHand;
    }

    for (int i = 0; i < amount; i++) {
        int available = countCardsByStatus(D, IN_DECK);
        if (available == 0) break;

        int targetIdx = rand() % available;
        int currentIdx = 0;
        bool drawn = false;

        adrSuit P = D.first;
        while (P != NULL && !drawn) {
            adrCard C = P->firstChild;
            while (C != NULL && !drawn) {
                if (C->info.status == IN_DECK) {
                    if (currentIdx == targetIdx) {
                        C->info.status = IN_HAND;
                        C->info.selected = false;
                        drawn = true;
                    }
                    currentIdx++;
                }
                C = C->next;
            }
            P = P->next;
        }
    }
}

void showHand(Deck D) {
    cout << "Hand saat ini (" << countCardsByStatus(D, IN_HAND) << "/" << MAX_HAND << "):" << endl;
    adrSuit P = D.first;
    bool empty = true;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            if (C->info.status == IN_HAND) {
                empty = false;
                cout << "  [ID:" << C->info.id << "] "
                     << rankToString(C->info.rank) << " " << suitToString(C->info.suit);
                if (C->info.selected) {
                    cout << " <-- SELECTED";
                }
                cout << endl;
            }
            C = C->next;
        }
        P = P->next;
    }
    if (empty) {
        cout << "  (Tidak ada kartu di hand)" << endl;
    }
}

bool selectCard(Deck &D, int id) {
    adrCard C = searchCard(D, id);
    if (C == NULL) {
        return false;
    }
    if (C->info.status != IN_HAND) {
        return false;
    }
    if (C->info.selected) {
        return false;
    }
    if (countSelectedCards(D) >= MAX_PLAY) {
        return false;
    }

    C->info.selected = true;
    return true;
}

bool deselectCard(Deck &D, int id) {
    adrCard C = searchCard(D, id);
    if (C == NULL) {
        return false;
    }
    if (C->info.status != IN_HAND){
        return false;
    }
    if (!C->info.selected){
        return false;
    }

    C->info.selected = false;
    return true;
}

void clearSelection(Deck &D) {
    adrSuit P = D.first;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            if (C->info.status == IN_HAND) {
                C->info.selected = false;
            }
            C = C->next;
        }
        P = P->next;
    }
}

int countSelectedCards(Deck D) {
    int count = 0;
    adrSuit P = D.first;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            if (C->info.status == IN_HAND && C->info.selected) {
                count++;
            }
            C = C->next;
        }
        P = P->next;
    }
    return count;
}

void discardSelectedCards(Game &G) {
    if (G.blind.discardsRemaining <= 0) {
        cout << "Jatah discard habis!" << endl;
        return;
    }
    int selected = countSelectedCards(G.deck);
    if (selected == 0) {
        cout << "Pilih minimal 1 kartu untuk di-discard." << endl;
        return;
    }

    int discardedCount = 0;
    adrSuit P = G.deck.first;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            if (C->info.status == IN_HAND && C->info.selected) {
                C->info.status = DISCARDED;
                C->info.selected = false;
                discardedCount++;
            }
            C = C->next;
        }
        P = P->next;
    }

    G.blind.discardsRemaining--;
    drawCards(G.deck, discardedCount);
    cout << discardedCount << " kartu dibuang dan kartu pengganti telah ditarik." << endl;
}

void resetDeck(Deck &D) {
    adrSuit P = D.first;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            C->info.status = IN_DECK;
            C->info.selected = false;
            C = C->next;
        }
        P = P->next;
    }
}