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

int inputInt(string pesan) {
    int x;
    cout << pesan;
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return x;
}

void tampilMenu() {
    cout << "\n=== BALATRO SIMULATOR ===" << endl;
    cout << "1. Mulai Run" << endl;
    cout << "2. Lihat deck per suit" << endl;
    cout << "3. Draw kartu (isi hand sampai penuh)" << endl;
    cout << "4. Pilih / batalkan kartu" << endl;
    cout << "5. Mainkan kartu" << endl;
    cout << "6. Discard kartu" << endl;
    cout << "7. Beli Joker (shop)" << endl;
    cout << "8. Jual Joker" << endl;
    cout << "9. Ubah urutan Joker" << endl;
    cout << "10. Lihat target dan skor" << endl;
    cout << "0. Keluar" << endl;
}

void menuPilihKartu(Game &G) {
    showHand(G.deck);
    cout << "1. Pilih kartu | 2. Batalkan kartu | 3. Batalkan semua" << endl;
    int aksi = inputInt("Pilihan: ");

    if (aksi == 3) {
        clearSelection(G.deck);
        cout << "Semua pilihan dibatalkan." << endl;
    } else if (aksi == 1 || aksi == 2) {
        int id = inputInt("Masukkan ID kartu: ");
        bool berhasil;
        if (aksi == 1) berhasil = selectCard(G.deck, id);
        else           berhasil = deselectCard(G.deck, id);

        if (berhasil) cout << "Berhasil." << endl;
        else          cout << "Gagal (ID salah, bukan di hand, sudah/belum dipilih, atau sudah 5 kartu)." << endl;
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuBeliJoker(Game &G) {
    cout << "\n=== SHOP === (Uang: $" << G.money << ", Slot: "
         << countJokers(G.jokers) << "/" << MAX_JOKER << ")" << endl;
    for (int i = 0; i < JUMLAH_KATALOG; i++) {
        cout << i + 1 << ". " << katalog[i].name << " - " << katalog[i].description
             << " ($" << katalog[i].price << ")" << endl;
    }

    int pilih = inputInt("Pilih Joker (0 = batal): ");
    if (pilih == 0) return;
    if (pilih < 1 || pilih > JUMLAH_KATALOG) {
        cout << "Pilihan tidak valid." << endl;
        return;
    }

    Joker j = katalog[pilih - 1];
    if (buyJoker(G, j)) {
        cout << j.name << " berhasil dibeli. Sisa uang: $" << G.money << endl;
    } else if (countJokers(G.jokers) >= MAX_JOKER) {
        cout << "Slot Joker penuh." << endl;
    } else if (G.money < j.price) {
        cout << "Uang tidak cukup." << endl;
    } else {
        cout << "Joker ini sudah kamu punya." << endl;
    }
}

void menuJualJoker(Game &G) {
    if (countJokers(G.jokers) == 0) {
        cout << "Kamu belum punya Joker." << endl;
        return;
    }
    showJokers(G.jokers);
    int id = inputInt("Masukkan ID Joker yang dijual: ");
    if (sellJoker(G, id)) cout << "Joker terjual. Uang sekarang: $" << G.money << endl;
    else                  cout << "Joker tidak ditemukan." << endl;
}
