#ifndef BALATRO_H
#define BALATRO_H

#include <iostream>
#include <string>

using namespace std;

// CONSTANT
const int MAX_HAND = 8;
const int MAX_PLAY = 5;
const int MAX_JOKER = 5;
const int MAX_HANDS = 4;
const int MAX_DISCARDS = 3;

// TYPE DEFINITION
enum Suit {
    HEART,
    DIAMOND,
    CLUB,
    SPADE
};

enum CardStatus {
    IN_DECK,
    IN_HAND,
    PLAYED,
    DISCARDED
};

enum HandType {
    HIGH_CARD,
    PAIR,
    TWO_PAIR,
    THREE_OF_A_KIND,
    STRAIGHT,
    FLUSH,
    FULL_HOUSE,
    FOUR_OF_A_KIND,
    STRAIGHT_FLUSH
};

enum JokerEffect {
    ADD_CHIPS,
    ADD_MULT,
    MULTIPLY_MULT
};

enum BlindType {
    SMALL_BLIND,
    BIG_BLIND,
    BOSS_BLIND
};


// MULTI LINKED LIST
// Parent : Suit
// Child  : Playing Card

// Menyimpan data satu kartu remi (ID, rank, suit, status, dan apakah sedang dipilih)
struct Card {
    int id;
    int rank;
    Suit suit;
    CardStatus status;
    bool selected;
};

typedef Card infotypeCard;

typedef struct ElmCard *adrCard;
typedef struct ElmSuit *adrSuit;

// Node child pada Multi Linked List yang menyimpan data kartu
struct ElmCard {
    infotypeCard info;
    adrCard next;
};

// Node parent pada Multi Linked List yang merepresentasikan satu suit dan pointer ke daftar kartunya
struct ElmSuit {
    Suit info;
    adrSuit next;
    adrCard firstChild;
};

// Struktur utama deck kartu berbasis Multi Linked List (berisi pointer ke suit pertama)
struct Deck {
    adrSuit first;
};

// DOUBLY LINKED LIST
// Joker Management

// Menyimpan data dan atribut sebuah kartu Joker (efek, syarat, dan harga)
struct Joker {
    int id;
    string name;
    string description;

    JokerEffect effect;
    double value;

    bool conditional;
    HandType requiredHand;

    bool requireSuit;     
    Suit requiredSuit;

    int price;
};

typedef Joker infotypeJoker;
typedef struct ElmJoker *adrJoker;

// Node pada Doubly Linked List yang menyimpan satu Joker
struct ElmJoker {
    infotypeJoker info;
    adrJoker next;
    adrJoker prev;
};

// Struktur Doubly Linked List untuk menyimpan daftar Joker yang dimiliki pemain
struct JokerList {
    adrJoker first;
    adrJoker last;
};

// SCORING SYSTEM

// Menyimpan komponen perhitungan skor (chips, mult, dan total skor)
struct Score {
    double chips;
    double mult;
    double total;
};

// Menyimpan informasi tipe kombinasi poker beserta base chips, base mult, dan levelnya
struct PokerHand {
    HandType type;
    string name;
    int baseChips;
    int baseMult;
    int level;
};

// GAME STATE

// Menyimpan status Blind saat ini (tipe, ante, target skor, skor saat ini, sisa hand & discard)
struct Blind {
    BlindType type;
    int ante;
    long long targetScore;
    double currentScore;
    int handsRemaining;
    int discardsRemaining;
};

// Menyimpan seluruh state permainan (deck, joker, tabel hand, blind, uang, dan status menang/kalah)
struct Game {
    Deck deck;
    JokerList jokers;

    PokerHand handTypes[9];

    Blind blind;
    int money;
    bool gameOver;
    bool runWon;
};

// PRIMITIVES: MULTI LINKED LIST

void createDeck(Deck &D);

adrSuit createSuit(Suit suit);
adrCard createCard(infotypeCard data);

void insertSuit(Deck &D, adrSuit P);
void insertCard(adrSuit P, adrCard C);

adrSuit searchSuit(Deck D, Suit suit);
adrCard searchCard(Deck D, int id);

void deleteCard(Deck &D, int id);

void showDeck(Deck D);
void showCardsBySuit(Deck D, Suit suit);

int countCardsByStatus(Deck D, CardStatus status);

void clearDeck(Deck &D);

// PRIMITIVES: DOUBLY LINKED LIST

void createJokerList(JokerList &L);

adrJoker createJoker(infotypeJoker data);

void insertFirstJoker(JokerList &L, adrJoker P);
void insertLastJoker(JokerList &L, adrJoker P);
void insertAfterJoker(JokerList &L,
                      adrJoker Prec, adrJoker P);

void deleteFirstJoker(JokerList &L, adrJoker &P);
void deleteLastJoker(JokerList &L, adrJoker &P);
void deleteAfterJoker(JokerList &L,
                      adrJoker Prec, adrJoker &P);

adrJoker searchJoker(JokerList L, int id);

void showJokers(JokerList L);
void showJokersReverse(JokerList L);

int countJokers(JokerList L);

void clearJokerList(JokerList &L);

// MECHANIC 1: CARD MANAGEMENT

void initializeStandardDeck(Deck &D);

void drawCards(Deck &D, int amount);

void showHand(Deck D);

bool selectCard(Deck &D, int id);
bool deselectCard(Deck &D, int id);

void clearSelection(Deck &D);

int countSelectedCards(Deck D);

void discardSelectedCards(Game &G);

void resetDeck(Deck &D);

// MECHANIC 2: POKER HAND EVALUATION

void initializeHandTypes(Game &G);

int getSelectedCards(Deck D, adrCard cards[]);

void countRanks(adrCard cards[], int n,
                int rankCount[]);

void countSuits(adrCard cards[], int n,
                int suitCount[]);

bool isFlush(adrCard cards[], int n);
bool isStraight(adrCard cards[], int n);

HandType evaluatePokerHand(Deck D);

int getScoringCards(adrCard cards[], int n,
                    HandType type,
                    adrCard scoringCards[]);

void showPokerHandInfo(Game G, HandType type);

// MECHANIC 3: JOKER AND SCORING

bool isJokerActive(Joker J, HandType type);

bool moveJokerLeft(JokerList &L, int id);
bool moveJokerRight(JokerList &L, int id);

bool buyJoker(Game &G, Joker data);
bool sellJoker(Game &G, int id);

int getCardChips(Card C);

Score calculateBaseScore(Game G, HandType type);

void applyCardScore(Deck D, HandType type,
                    Score &S);

void applyJokerEffects(JokerList L, Deck D, HandType type,
                       Score &S);

Score calculateFinalScore(Game G, HandType type);

void showScoreBreakdown(Score S);

// MECHANIC 4: BLIND PROGRESSION

void initializeBlind(Blind &B, int ante,
                     BlindType type);

void playHand(Game &G);

bool isBlindCleared(Blind B);
bool isBlindFailed(Blind B);

void nextBlind(Game &G);

void showBlindStatus(Blind B);

void upgradePokerHand(Game &G, HandType type);

// GENERAL GAME FUNCTIONS

void initializeGame(Game &G);

void startNewRun(Game &G);

void showGameStatus(Game G);

void clearGame(Game &G);

string suitToString(Suit suit);
string rankToString(int rank);
string handTypeToString(HandType type);
string blindTypeToString(BlindType type);

#endif
