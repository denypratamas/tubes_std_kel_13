#include "balatro.h"

#include <cstdlib>
#include <ctime>

// Mengembalikan target skor dasar berdasarkan tingkat Ante
static long long getAnteBaseTarget(int ante) {
    switch (ante) {
        case 1: return 300;
        case 2: return 800;
        case 3: return 2000;
        default: return 2000;
    }
}

// Mengembalikan pengali target skor berdasarkan tipe Blind (Small, Big, Boss)
static double getBlindMultiplier(BlindType type) {
    switch (type) {
        case SMALL_BLIND: return 1.0;
        case BIG_BLIND:   return 1.5;
        case BOSS_BLIND:  return 2.0;
        default:          return 1.0;
    }
}

// Mengembalikan hadiah uang dasar saat menyelesaikan tipe Blind tertentu
static int getBlindReward(BlindType type) {
    switch (type) {
        case SMALL_BLIND: return 3;
        case BIG_BLIND:   return 4;
        case BOSS_BLIND:  return 5;
        default:          return 0;
    }
}

// Mengonversi enum Suit menjadi string yang mudah dibaca
string suitToString(Suit suit) {
    switch (suit) {
        case HEART:   return "Heart";
        case DIAMOND: return "Diamond";
        case CLUB:    return "Club";
        case SPADE:   return "Spade";
        default:      return "Unknown Suit";
    }
}

// Mengonversi nilai rank kartu (2-14) menjadi string (2-10, J, Q, K, A)
string rankToString(int rank) {
    if (rank >= 2 && rank <= 10) {
        return to_string(rank);
    }

    switch (rank) {
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        case 14: return "A";
        default: return "?";
    }
}

// Mengonversi enum HandType menjadi nama kombinasi poker dalam bentuk string
string handTypeToString(HandType type) {
    switch (type) {
        case HIGH_CARD:       return "High Card";
        case PAIR:            return "Pair";
        case TWO_PAIR:        return "Two Pair";
        case THREE_OF_A_KIND: return "Three of a Kind";
        case STRAIGHT:        return "Straight";
        case FLUSH:           return "Flush";
        case FULL_HOUSE:      return "Full House";
        case FOUR_OF_A_KIND:  return "Four of a Kind";
        case STRAIGHT_FLUSH:  return "Straight Flush";
        default:              return "Unknown Hand";
    }
}

// Mengonversi enum BlindType menjadi nama Blind dalam bentuk string
string blindTypeToString(BlindType type) {
    switch (type) {
        case SMALL_BLIND: return "Small Blind";
        case BIG_BLIND:   return "Big Blind";
        case BOSS_BLIND:  return "Boss Blind";
        default:          return "Unknown Blind";
    }
}

// Menginisialisasi data Blind (ante, tipe, target skor, sisa hand, dan sisa discard)
void initializeBlind(Blind &B, int ante, BlindType type) {

    if (ante < 1) ante = 1;
    if (ante > 3) ante = 3;

    B.type = type;
    B.ante = ante;
    B.targetScore = static_cast<long long>(
        getAnteBaseTarget(ante) * getBlindMultiplier(type)
    );
    B.currentScore = 0;
    B.handsRemaining = MAX_HANDS;
    B.discardsRemaining = MAX_DISCARDS;
}

// Memainkan kartu yang dipilih, menghitung skor, memperbarui status kartu, lalu menarik kartu baru
void playHand(Game &G) {
    if (G.gameOver || G.runWon) {
        cout << "Run sudah selesai. Mulai run baru untuk bermain lagi." << endl;
        return;
    }

    if (G.blind.handsRemaining <= 0) {
        cout << "Jatah hand sudah habis!" << endl;
        return;
    }

    int selectedCount = countSelectedCards(G.deck);
    if (selectedCount == 0) {
        cout << "Pilih minimal 1 kartu sebelum memainkan hand." << endl;
        return;
    }
    if (selectedCount > MAX_PLAY) {
        cout << "Maksimal kartu yang dapat dimainkan adalah " << MAX_PLAY << "." << endl;
        return;
    }

    HandType type = evaluatePokerHand(G.deck);
    Score result = calculateFinalScore(G, type);

    cout << "\n--- HASIL PLAY HAND ---" << endl;
    cout << "Kombinasi: " << handTypeToString(type) << endl;
    showPokerHandInfo(G, type);
    showScoreBreakdown(result);

    G.blind.currentScore += result.total;
    G.blind.handsRemaining--;

    adrSuit P = G.deck.first;
    while (P != NULL) {
        adrCard C = P->firstChild;
        while (C != NULL) {
            if (C->info.status == IN_HAND && C->info.selected) {
                C->info.status = PLAYED;
                C->info.selected = false;
            }
            C = C->next;
        }
        P = P->next;
    }

    drawCards(G.deck, selectedCount);

    cout << "Skor Blind: " << G.blind.currentScore
         << " / " << G.blind.targetScore << endl;
    cout << "Sisa hand: " << G.blind.handsRemaining << endl;

    if (isBlindCleared(G.blind)) {
        cout << "Blind berhasil dilewati! Lanjutkan ke proses nextBlind()." << endl;
    } else if (isBlindFailed(G.blind)) {
        G.gameOver = true;
        cout << "Hand habis sebelum target tercapai. Game Over!" << endl;
    }
}

// Mengecek apakah skor saat ini sudah mencapai atau melampaui target skor Blind
bool isBlindCleared(Blind B) {
    return B.currentScore >= B.targetScore;
}

// Mengecek apakah Blind gagal (jatah hand habis sebelum target skor tercapai)
bool isBlindFailed(Blind B) {
    return (B.handsRemaining <= 0 && !isBlindCleared(B));
}

// Memproses hadiah uang dan memajukan permainan ke Blind atau Ante berikutnya
void nextBlind(Game &G) {
    if (G.gameOver || G.runWon) {
        cout << "Tidak ada Blind berikutnya karena run sudah selesai." << endl;
        return;
    }

    if (isBlindFailed(G.blind)) {
        G.gameOver = true;
        cout << "GAME OVER! Target " << G.blind.targetScore
             << " tidak tercapai." << endl;
        return;
    }

    if (!isBlindCleared(G.blind)) {
        cout << "Blind belum selesai. Kumpulkan skor sampai mencapai target." << endl;
        return;
    }

    int reward = getBlindReward(G.blind.type) + G.blind.handsRemaining;
    G.money += reward;

    cout << blindTypeToString(G.blind.type) << " berhasil diselesaikan!" << endl;
    cout << "Hadiah: $" << reward << " (saldo sekarang: $" << G.money << ")." << endl;

    int nextAnte = G.blind.ante;
    BlindType nextType;

    if (G.blind.type == SMALL_BLIND) {
        nextType = BIG_BLIND;
    } else if (G.blind.type == BIG_BLIND) {
        nextType = BOSS_BLIND;
    } else {

        if (G.blind.ante >= 3) {
            G.runWon = true;
            G.gameOver = true;
            cout << "SELAMAT! Kamu menyelesaikan seluruh Ante." << endl;
            return;
        }
        nextAnte++;
        nextType = SMALL_BLIND;
    }

    resetDeck(G.deck);
    initializeBlind(G.blind, nextAnte, nextType);
    drawCards(G.deck, MAX_HAND);

    cout << "\nBlind berikutnya: Ante " << G.blind.ante
         << " - " << blindTypeToString(G.blind.type) << endl;
    showBlindStatus(G.blind);
}

// Menampilkan informasi status Blind saat ini ke layar
void showBlindStatus(Blind B) {
    cout << "\n========== BLIND STATUS ==========" << endl;
    cout << "Ante             : " << B.ante << endl;
    cout << "Blind            : " << blindTypeToString(B.type) << endl;
    cout << "Target Score     : " << B.targetScore << endl;
    cout << "Current Score    : " << B.currentScore << endl;
    cout << "Hands Remaining  : " << B.handsRemaining << endl;
    cout << "Discards Remaining: " << B.discardsRemaining << endl;
    cout << "==================================" << endl;
}

// Menaikkan level suatu tipe Poker Hand beserta penambahan base chips dan base mult
void upgradePokerHand(Game &G, HandType type) {
    if (type < HIGH_CARD || type > STRAIGHT_FLUSH) {
        cout << "Tipe Poker Hand tidak valid." << endl;
        return;
    }

    G.handTypes[type].level++;
    G.handTypes[type].baseChips += 10;
    G.handTypes[type].baseMult += 1;

    cout << handTypeToString(type) << " naik ke Level "
         << G.handTypes[type].level << "! Base Chips +10 dan Base Mult +1." << endl;
}

// Menginisialisasi seluruh komponen awal Game (seed random, deck, joker list, hand types, dan blind)
void initializeGame(Game &G) {

    srand(static_cast<unsigned int>(time(NULL)));

    createDeck(G.deck);
    createJokerList(G.jokers);
    initializeStandardDeck(G.deck);
    initializeHandTypes(G);
    initializeBlind(G.blind, 1, SMALL_BLIND);

    G.money = 4;
    G.gameOver = false;
    G.runWon = false;
}

// Memulai run baru dari Ante 1 Small Blind dengan uang awal dan menarik kartu awal ke hand
void startNewRun(Game &G) {

    clearJokerList(G.jokers);
    resetDeck(G.deck);
    initializeHandTypes(G);
    initializeBlind(G.blind, 1, SMALL_BLIND);

    G.money = 4;
    G.gameOver = false;
    G.runWon = false;

    drawCards(G.deck, MAX_HAND);

    cout << "Run baru dimulai! Ante 1 - Small Blind." << endl;
    cout << "Uang awal: $" << G.money << endl;
    showBlindStatus(G.blind);
    showHand(G.deck);
}

// Menampilkan ringkasan status permainan saat ini (uang, ante, blind, skor, jumlah joker, status run)
void showGameStatus(Game G) {
    cout << "\n============= GAME STATUS =============" << endl;
    cout << "Uang             : $" << G.money << endl;
    cout << "Ante             : " << G.blind.ante << endl;
    cout << "Blind            : " << blindTypeToString(G.blind.type) << endl;
    cout << "Skor             : " << G.blind.currentScore
         << " / " << G.blind.targetScore << endl;
    cout << "Sisa hand        : " << G.blind.handsRemaining << endl;
    cout << "Sisa discard     : " << G.blind.discardsRemaining << endl;
    cout << "Jumlah Joker     : " << countJokers(G.jokers) << endl;

    if (G.runWon) {
        cout << "Status           : RUN WON" << endl;
    } else if (G.gameOver) {
        cout << "Status           : GAME OVER" << endl;
    } else {
        cout << "Status           : RUNNING" << endl;
    }
    cout << "=======================================" << endl;
}

// Membersihkan memori Deck dan JokerList serta mereset state Game saat program berakhir
void clearGame(Game &G) {
    clearDeck(G.deck);
    clearJokerList(G.jokers);

    G.money = 0;
    G.gameOver = true;
    G.runWon = false;
    initializeBlind(G.blind, 1, SMALL_BLIND);
}
