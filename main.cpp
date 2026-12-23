#include "balatro.h"
#include <iostream>
using namespace std;
// Katalog daftar Joker yang tersedia untuk dibeli di shop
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

// Membaca input bilangan bulat dari pengguna dengan validasi error input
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

// Menampilkan daftar menu utama simulator Balatro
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

// Menangani sub-menu untuk memilih, membatalkan, atau mereset pilihan kartu di hand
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

// Menangani sub-menu shop untuk menampilkan katalog dan membeli Joker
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

// Menangani sub-menu untuk menampilkan Joker yang dimiliki dan menjualnya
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

// Menangani sub-menu untuk menggeser urutan Joker ke kiri atau ke kanan
void menuUbahUrutan(Game &G) {
    if (countJokers(G.jokers) < 2) {
        cout << "Butuh minimal 2 Joker untuk mengubah urutan." << endl;
        return;
    }
    showJokers(G.jokers);
    int id = inputInt("Masukkan ID Joker yang dipindah: ");
    int arah = inputInt("1 = geser ke kiri, 2 = geser ke kanan: ");

    bool berhasil = false;
    if (arah == 1) berhasil = moveJokerLeft(G.jokers, id);
    else if (arah == 2) berhasil = moveJokerRight(G.jokers, id);

    if (berhasil) cout << "Urutan Joker diubah." << endl;
    else          cout << "Gagal (ID salah atau sudah di ujung list)." << endl;
}

// Fungsi utama program: menginisialisasi game dan menjalankan loop menu interaktif
int main() {
    Game G;
    initializeGame(G);      // Inisialisasi awal seluruh state game
    bool sudahMulai = false; // Penanda apakah pemain sudah memulai run
    int pilih = -1;

    // Loop utama selama pengguna belum memilih menu keluar (0)
    while (pilih != 0) {
        bool aktif = sudahMulai && !G.gameOver;

        // Header singkat: status blind dan hand
        if (aktif) {
            cout << "\nAnte " << G.blind.ante << " | " << blindTypeToString(G.blind.type)
                 << " | Target: " << G.blind.targetScore << endl;
            cout << "Score: " << G.blind.currentScore << "/" << G.blind.targetScore
                 << " | Hands: " << G.blind.handsRemaining
                 << " | Discards: " << G.blind.discardsRemaining
                 << " | Uang: $" << G.money << endl;
            showHand(G.deck);
        }

        tampilMenu();
        pilih = inputInt("Pilih menu: ");

        // Menu 2-9 hanya bisa dipakai saat run sedang berjalan
        if (pilih >= 3 && pilih <= 9 && !aktif) {
            cout << "Mulai run dulu (menu 1)." << endl;
            continue;
        }

        // Eksekusi aksi sesuai pilihan menu pengguna
        switch (pilih) {
            case 1:
                startNewRun(G);
                sudahMulai = true;
                break;
            case 2:
                showDeck(G.deck);
                break;
            case 3:
                drawCards(G.deck, MAX_HAND);
                break;
            case 4:
                menuPilihKartu(G);
                break;
            case 5:
                playHand(G);
                // Kalau target tercapai, langsung lanjut ke blind berikutnya
                if (isBlindCleared(G.blind) && !G.gameOver) {
                    nextBlind(G);
                    cout << "Kamu bisa belanja Joker di menu 7." << endl;
                }
                if (G.runWon) cout << "\nRUN SELESAI - KAMU MENANG!" << endl;
                else if (G.gameOver) cout << "\nGAME OVER. Pilih menu 1 untuk run baru." << endl;
                break;
            case 6:
                discardSelectedCards(G);
                break;
            case 7:
                menuBeliJoker(G);
                break;
            case 8:
                menuJualJoker(G);
                break;
            case 9:
                menuUbahUrutan(G);
                break;
            case 10:
                if (sudahMulai) showGameStatus(G);
                else cout << "Mulai run dulu (menu 1)." << endl;
                break;
            case 0:
                cout << "Terima kasih sudah bermain!" << endl;
                break;
            default:
                cout << "Menu tidak valid." << endl;
        }
    }

    // Bersihkan seluruh alokasi memori sebelum program selesai
    clearGame(G);
    return 0;
}
