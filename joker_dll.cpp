#include "balatro.h"

namespace {
    
    // Mengecek apakah pointer node target sudah berada di dalam JokerList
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

    // Mengonversi enum JokerEffect menjadi nama string efek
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

// Mengonversi enum HandType menjadi nama kombinasi hand untuk tampilan Joker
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

// Mengonversi enum Suit menjadi nama suit untuk tampilan syarat Joker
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

// DOUBLY LINKED LIST JOKER

// Menginisialisasi Doubly Linked List Joker kosong (first dan last = nullptr)
void createJokerList(JokerList &L) {
    L.first = nullptr;
    L.last = nullptr;
}

// Mengalokasikan dan mengembalikan node ElmJoker baru dengan data yang diberikan
adrJoker createJoker(infotypeJoker data) {
    adrJoker P = new ElmJoker;

    P->info = data;
    P->next = nullptr;
    P->prev = nullptr;

    return P;
}

// Menambahkan node Joker P di awal Doubly Linked List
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

// Menambahkan node Joker P di akhir Doubly Linked List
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

// Menyisipkan node Joker P tepat setelah node Prec di dalam Doubly Linked List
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

// Menghapus node pertama dari JokerList dan menyimpannya ke parameter P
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

// Menghapus node terakhir dari JokerList dan menyimpannya ke parameter P
void deleteLastJoker(JokerList &L, adrJoker &P) {
    P = nullptr;

    if (L.last == nullptr) {
        L.first = nullptr;
        return;
    }

    P = L.last;

    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.last = P->prev;
        L.last->next = nullptr;
    }

    P->next = nullptr;
    P->prev = nullptr;
}

// Menghapus node tepat setelah Prec dari JokerList dan menyimpannya ke parameter P
void deleteAfterJoker(JokerList &L, adrJoker Prec, adrJoker &P) {
    P = nullptr;

    if (Prec == nullptr || !isNodeInJokerList(L, Prec) || Prec->next == nullptr) {
        return;
    }

    P = Prec->next;
    adrJoker afterP = P->next;

    Prec->next = afterP;

    if (afterP != nullptr) {
        afterP->prev = Prec;
    } else {
        L.last = Prec;
    }

    P->next = nullptr;
    P->prev = nullptr;
}

// Mencari dan mengembalikan pointer node Joker berdasarkan ID-nya
adrJoker searchJoker(JokerList L, int id) {
    adrJoker P = L.first;

    while (P != nullptr) {
        if (P->info.id == id) {
            return P;
        }
        P = P->next;
    }

    return nullptr;
}

// Menampilkan seluruh Joker dari depan ke belakang (first -> last)
void showJokers(JokerList L) {
    if (L.first == nullptr) {
        cout << "Joker list kosong." << endl;
        return;
    }

    cout << "========== JOKER LIST (FIRST -> LAST) ==========" << endl;

    adrJoker P = L.first;
    int position = 1;

    while (P != nullptr) {
        cout << "Joker ke-" << position << endl;
        cout << "  ID          : " << P->info.id << endl;
        cout << "  Nama        : " << P->info.name << endl;
        cout << "  Deskripsi   : " << P->info.description << endl;
        cout << "  Effect      : " << jokerEffectName(P->info.effect) << endl;
        cout << "  Value       : " << P->info.value << endl;
        cout << "  Harga       : $" << P->info.price << endl;

        cout << "  Kondisi     : ";
        if (P->info.conditional) {
            cout << jokerHandName(P->info.requiredHand);
        } else {
            cout << "Tidak ada syarat hand";
        }

        if (P->info.requireSuit) {
            cout << ", Suit " << jokerSuitName(P->info.requiredSuit);
        }
        cout << endl << endl;

        P = P->next;
        position++;
    }

    cout << "=================================================" << endl;
}

// Menampilkan seluruh Joker secara terbalik dari belakang ke depan (last -> first)
void showJokersReverse(JokerList L) {
    if (L.last == nullptr) {
        cout << "Joker list kosong." << endl;
        return;
    }

    cout << "========== JOKER LIST (LAST -> FIRST) ==========" << endl;

    adrJoker P = L.last;
    int position = countJokers(L);

    while (P != nullptr) {
        cout << "Joker ke-" << position << endl;
        cout << "  ID          : " << P->info.id << endl;
        cout << "  Nama        : " << P->info.name << endl;
        cout << "  Deskripsi   : " << P->info.description << endl;
        cout << "  Effect      : " << jokerEffectName(P->info.effect) << endl;
        cout << "  Value       : " << P->info.value << endl;
        cout << "  Harga       : $" << P->info.price << endl;

        cout << "  Kondisi     : ";
        if (P->info.conditional) {
            cout << jokerHandName(P->info.requiredHand);
        } else {
            cout << "Tidak ada syarat hand";
        }

        if (P->info.requireSuit) {
            cout << ", Suit " << jokerSuitName(P->info.requiredSuit);
        }
        cout << endl << endl;

        P = P->prev;
        position--;
    }

    cout << "=================================================" << endl;
}

// Menghitung total jumlah Joker yang tersimpan di dalam JokerList
int countJokers(JokerList L) {
    int count = 0;
    adrJoker P = L.first;

    while (P != nullptr) {
        count++;
        P = P->next;
    }

    return count;
}

// Menghapus seluruh node Joker dari memori dan mengosongkan JokerList
void clearJokerList(JokerList &L) {
    adrJoker P = L.first;

    while (P != nullptr) {
        adrJoker nextP = P->next;
        delete P;
        P = nextP;
    }

    L.first = nullptr;
    L.last = nullptr;
}

// Joker Mechanic

// Mengecek apakah efek Joker aktif untuk kombinasi HandType yang dimainkan
bool isJokerActive(Joker J, HandType type) {
    if (J.conditional) {
        return J.requiredHand == type;
    }

    return true;
}

// Menggeser posisi Joker dengan ID tertentu satu langkah ke kiri dalam JokerList
bool moveJokerLeft(JokerList &L, int id) {
    adrJoker P = searchJoker(L, id);

    if (P == nullptr || P == L.first) {
        return false;
    }

    adrJoker Q = P->prev;
    adrJoker beforeQ = Q->prev;
    adrJoker afterP = P->next;

    if (beforeQ != nullptr) {
        beforeQ->next = P;
    } else {
        L.first = P;
    }

    P->prev = beforeQ;
    P->next = Q;

    Q->prev = P;
    Q->next = afterP;

    if (afterP != nullptr) {
        afterP->prev = Q;
    } else {
        L.last = Q;
    }

    return true;
}

// Menggeser posisi Joker dengan ID tertentu satu langkah ke kanan dalam JokerList
bool moveJokerRight(JokerList &L, int id) {
    adrJoker P = searchJoker(L, id);

    if (P == nullptr || P == L.last) {
        return false;
    }

    adrJoker Q = P->next;
    adrJoker beforeP = P->prev;
    adrJoker afterQ = Q->next;

    if (beforeP != nullptr) {
        beforeP->next = Q;
    } else {
        L.first = Q;
    }

    Q->prev = beforeP;
    Q->next = P;

    P->prev = Q;
    P->next = afterQ;

    if (afterQ != nullptr) {
        afterQ->prev = P;
    } else {
        L.last = P;
    }

    return true;
}

// Membeli Joker baru jika slot tersedia, uang cukup, dan belum dimiliki, lalu menambahkannya ke list
bool buyJoker(Game &G, Joker data) {
    if (data.price < 0) {
        return false;
    }

    if (countJokers(G.jokers) >= MAX_JOKER) {
        return false;
    }

    if (G.money < data.price) {
        return false;
    }

    if (searchJoker(G.jokers, data.id) != nullptr) {
        return false;
    }

    adrJoker P = createJoker(data);
    if (P == nullptr) {
        return false;
    }

    insertLastJoker(G.jokers, P);
    G.money -= data.price;

    return true;
}

// Menjual Joker berdasarkan ID, menghapusnya dari list, dan menambahkan setengah harganya ke uang pemain
bool sellJoker(Game &G, int id) {
    adrJoker target = searchJoker(G.jokers, id);

    if (target == nullptr || target->info.price < 0) {
        return false;
    }

    adrJoker deleted = nullptr;

    if (target == G.jokers.first) {
        deleteFirstJoker(G.jokers, deleted);
    } else if (target == G.jokers.last) {
        deleteLastJoker(G.jokers, deleted);
    } else {
        deleteAfterJoker(G.jokers, target->prev, deleted);
    }

    if (deleted == nullptr) {
        return false;
    }

    G.money += deleted->info.price / 2;

    delete deleted;

    return true;
}