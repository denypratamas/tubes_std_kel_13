# Balatro: Poker Hand & Joker Scoring Simulator

**Tugas Besar Mata Kuliah Struktur Data — Semester Ganjil 2026/2027**

**Kelompok 13 (DS-49-01):**

* Deny Pratama Sukardi (`103052500018`)
* Satria Hamizan Yodhani (`103052530006`)
* Fayyaz Mufiz Nabeel (`103052500049`)

## Tentang Program

**Balatro: Poker Hand & Joker Scoring Simulator** adalah aplikasi berbasis *console* (CLI) dalam bahasa C++ yang mereplikasi mekanik inti permainan *roguelike deck-builder* **Balatro**.

Pemain ditantang untuk mencapai target skor pada setiap ronde (**Blind**) menggunakan kombinasi kartu poker standar dan kartu efek pasif (**Joker**). Program ini dirancang khusus untuk mengimplementasikan struktur data linier dan nonlinier secara manual tanpa *container* STL.

## Konsep Struktur Data

1. **Multi Linked List (Nonlinier) — Manajemen Deck Kartu**
   * **Parent (`ElmSuit`):** Merepresentasikan empat jenis *suit* (`Heart`, `Diamond`, `Club`, `Spade`).
   * **Child (`ElmCard`):** Menyimpan 13 kartu (`2`–`A`) di bawah masing-masing *suit*.
   * Kartu tidak dipindahkan antar-*node* saat permainan berlangsung; perpindahan kondisi cukup dikelola melalui perubahan atribut status (`IN_DECK`, `IN_HAND`, `PLAYED`, `DISCARDED`).
2. **Doubly Linked List (Linier) — Manajemen Urutan Joker**
   * Setiap *node* (`ElmJoker`) memiliki pointer `prev` dan `next` yang dikelola oleh `JokerList` (`first` dan `last`).
   * Efek Joker dievaluasi secara berurutan dari kiri ke kanan (`first` $\rightarrow$ `last`). Mengubah posisi Joker ke kiri atau kanan akan memengaruhi urutan operasi matematika antara penambahan (`+Chips`, `+Mult`) dan perkalian (`xMult`), sehingga langsung berdampak pada skor akhir.

## Aturan Simulator

| Parameter                       | Nilai                                                                   |
| ------------------------------- | ----------------------------------------------------------------------- |
| Ukuran hand / kartu dimainkan   | 8 kartu / maksimal 5 kartu                                              |
| Hand / discard per Blind        | 4 / 3 kesempatan                                                        |
| Slot Joker / uang awal          | 5 slot / `$4`                                                         |
| Target dasar Ante 1, 2, 3       | 300, 800, 2000                                                          |
| Pengali target Small, Big, Boss | x1, x1,5, x2                                                            |
| Hadiah menyelesaikan Blind      | Small `$3`, Big `$4`, Boss `$5`, ditambah `$1` per hand tersisa |
| Harga jual Joker                | Setengah harga beli                                                     |

## Cara Kerja & Alur Permainan

1. **Inisialisasi Run:** Pemain memilih menu **Mulai Run** untuk memulai di **Ante 1 — Small Blind** dengan modal awal `$4`, deck standar berisi 52 kartu, dan menarik 8 kartu secara acak ke tangan (*hand*).
2. **Aksi Pemain:** Pada setiap giliran, pemain dapat memilih 1 hingga 5 kartu untuk:
   * **Play Hand:** Mengevaluasi kombinasi poker (9 kombinasi dari *High Card* hingga *Straight Flush*), menghitung nilai dasar dan kartu yang berkontribusi pada skor (*scoring cards*), lalu menerapkan efek seluruh Joker aktif secara berurutan dengan rumus:
     $$
     \text{Skor Hand} = \text{Chips} \times \text{Mult}
     $$
   * **Discard:** Membuang kartu terpilih dan menarik kartu pengganti dari deck (maksimal 3 kali per Blind).
3. **Progresi Blind & Shop:**
   * Jika total skor mencapai target Blind sebelum jatah *hand* habis, program otomatis memberi hadiah uang dan melanjutkan ke Blind berikutnya (*Small* $\rightarrow$ *Big* $\rightarrow$ *Boss Blind*) hingga menyelesaikan **Ante 3**.
   * Selama run berjalan, pemain dapat membeli, menjual, atau mengatur urutan posisi Joker lewat menu. Waktu yang disarankan adalah di awal Blind baru, setelah hadiah uang diterima.
   * Jika jatah *hand* habis sebelum target tercapai, permainan berakhir (*Game Over*). Pemain bisa memulai run baru lewat menu 1.

## Menu Program

| Menu | Fitur                                         |
| ---- | --------------------------------------------- |
| 1    | Mulai Run (atau mulai ulang run)              |
| 2    | Lihat deck per suit                           |
| 3    | Draw kartu sampai hand penuh                  |
| 4    | Pilih / batalkan kartu (berdasarkan ID kartu) |
| 5    | Mainkan kartu terpilih                        |
| 6    | Discard kartu terpilih                        |
| 7    | Beli Joker (shop)                             |
| 8    | Jual Joker                                    |
| 9    | Ubah urutan Joker (geser kiri / kanan)        |
| 10   | Lihat target dan skor                         |
| 0    | Keluar                                        |

Menu 3 sampai 9 hanya dapat digunakan saat run sedang berjalan. Status Blind (target, skor, sisa hand, sisa discard, uang) dan isi hand ditampilkan otomatis di setiap putaran menu.

## Katalog Joker

| ID | Joker         | Efek                     | Syarat                       | Harga  |
| -- | ------------- | ------------------------ | ---------------------------- | ------ |
| 1  | Joker         | +4 Mult                  | Tanpa syarat                 | `$4` |
| 2  | Jolly Joker   | +8 Mult                  | Hand berisi Pair             | `$4` |
| 3  | Sly Joker     | +50 Chips                | Hand berisi Pair             | `$3` |
| 4  | Droll Joker   | +10 Mult                 | Hand Flush                   | `$5` |
| 5  | Greedy Joker  | +3 Mult per scoring card | Scoring card bersuit Diamond | `$5` |
| 6  | Joker Pengali | x2 Mult                  | Tanpa syarat                 | `$6` |
| 7  | Joker Chips   | +20 Chips                | Tanpa syarat                 | `$3` |

Karena efek dihitung dari kiri ke kanan, Joker dengan efek `x2 Mult` sebaiknya diletakkan setelah Joker `+Mult` agar hasilnya lebih besar. Contoh: Mult 2 dengan Joker +4 lalu x2 menghasilkan (2 + 4) x 2 = 12, sedangkan urutan sebaliknya menghasilkan (2 x 2) + 4 = 8.

## Struktur File & Kompilasi

* `balatro.h` — Definisi tipe data bentukan (ADT), konstanta, dan deklarasi seluruh subprogram.
* `deck_mll.cpp` — Operasi primitif Multi Linked List dan manajemen kartu (*draw*, *select*, *discard*).
* `poker_scoring.cpp` — Algoritma deteksi kombinasi poker, penentuan *scoring cards*, dan kalkulasi skor.
* `joker_dll.cpp` — Operasi primitif Doubly Linked List dan manipulasi posisi/transaksi Joker.
* `game_blind.cpp` — Logika progresi Blind, aturan menang/kalah, dan status permainan.
* `main.cpp` — Antarmuka menu console dan katalog Joker.

### Cara Compile & Menjalankan

```
g++ main.cpp deck_mll.cpp poker_scoring.cpp joker_dll.cpp game_blind.cpp -o balatro
./balatro
```

Di Windows, jalankan dengan `balatro.exe`.
