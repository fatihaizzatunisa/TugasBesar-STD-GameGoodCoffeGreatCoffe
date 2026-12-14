# TugasBesar-STD-GameGoodCoffeGreatCoffe
Simulasi mekanik _game_ kedai kopi berbasis console C++ (adaptasi dari _game Good Coffee, Great Coffee_) menggunakan Multi Linked List 1-N dan Queue untuk Tugas Besar Struktur Data.

# Good Coffee, Great Coffee - Console Simulation (C++)
Aplikasi simulasi pengelolaan kedai kopi berbasis _console_ dalam bahasa C++ yang mengadaptasi mekanik permainan ***Good Coffee, Great Coffee*** (TapBlaze). Proyek ini disusun untuk memenuhi **Tugas Besar Mata Kuliah Struktur Data** (Fakultas Informatika, Universitas Telkom).

## Identitas Mahasiswa
* **Nama:** Fatiha Izza Tunisa
* **NIM:** 103042400020
* **Kelompok:** Kelompok 10
* **Program Studi:** S1 Informatika PJJ – Universitas Telkom

---

## Mekanik & Fitur Utama
1. **Buku Resep & Level Unlocking:** Menampilkan daftar menu minuman kopi beserta tahapan penyeduhannya. Menu dengan syarat level tertentu akan terkunci (`[LOCKED]`) dan otomatis terbuka (`[UNLOCKED]`) seiring naiknya level barista.
2. **Manajemen Stok Bahan Baku (Gram/Mililiter):** Menyimpan stok bahan secara terpusat (`gr` dan `ml`) yang berkurang otomatis sesuai takaran resep saat kopi diseduh, serta mendukung fitur pembelian ulang (*restock*) menggunakan kas kedai.
3. **Antrean Pesanan Pelanggan (FIFO):** Menerima pesanan pelanggan baru ke antrean kasir dan memproses pesanan mulai dari urutan terdepan.
4. **Simulasi Penyeduhan Interaktif (*Step-by-Step Brewing*):** Memandu barista mengeksekusi tahapan racikan secara berurutan dengan sistem penilaian ketepatan aksi, pemberian tips, penambahan kas kedai, dan akumulasi EXP.

---

## Struktur Data yang Digunakan
Program dibangun secara modular menggunakan konsep *Abstract Data Type* (ADT) dan manajemen memori dinamis (pointer manual tanpa pustaka container standar):

* **Multi Linked List Relasi 1-N (*Top-Down*) + Referensi Master Bahan:**
  * **Parent (`ElmKopi`):** Menyimpan daftar menu minuman kopi beserta syarat level dan harga jual.
  * **Child (`ElmRacikan`):** Menyimpan urutan tahapan racikan dan jumlah takaran (`int`) yang terhubung melalui pointer (`ptrBahan`) ke **List Master Bahan (`ElmBahan`)** agar stok selalu sinkron antar-resep.
* **Queue berbasis Linked List (FIFO):**
  * **`QueueOrder`:** Mengelola antrean pesanan pelanggan menggunakan pointer `head` dan `tail`.

---

## Struktur Berkas
* `coffee.h` — Deklarasi tipe data bentukan (`struct`), pointer, serta prototipe primitif dan subprogram utama.
* `coffee.cpp` — Implementasi seluruh operasi struktur data, alokasi/dealokasi memori, dataset awal, dan logika permainan.
* `main.cpp` — Antarmuka menu interaktif berbasis _console_ dan pengaturan variabel sesi kedai.

---

## Cara Menjalankan Program (Code::Blocks)
1. Buka aplikasi **Code::Blocks**.
2. Buat *project* baru dengan memilih **File > New > Project...**, lalu pilih **Console application** > **Go** > pilih bahasa **C++** > beri nama *project* (misalnya `Tubes_GoodCoffee`) > klik **Finish**.
3. Masukkan ketiga berkas program (`coffee.h`, `coffee.cpp`, dan `main.cpp`) ke dalam satu folder *project* tersebut, lalu tambahkan ke *project* melalui menu **Project > Add files...** (pastikan opsi *Debug* dan *Release* tercentang).
4. Simpan seluruh berkas dengan menekan **`Ctrl + Shift + S`**.
5. Lakukan *compile* dan jalankan program dengan menekan tombol **`F9`** (**Build and Run**).
6. Saat memasukkan nama menu kopi, bahan baku, atau pelanggan pada *console*, gunakan garis bawah (*underscore*) sebagai pengganti spasi (contoh: `Iced_Americano`, `Fresh_Milk`).
