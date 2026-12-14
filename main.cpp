#include <iostream>
#include "coffee.h"

using namespace std;

int main() {
    ListBahan LB;
    ListMenuKopi LK;
    QueueOrder Q;

    createListBahan(LB);
    createListKopi(LK);
    createQueue(Q);

    int levelBarista = 1;
    int exp = 0;
    int kasKedai = 50;
    int nomorAntreanBerikutnya = 1;

    // Memuat data awal kedai (bahan, resep, dan 2 pelanggan awal)
    inisialisasiDataKedai(LB, LK, Q, nomorAntreanBerikutnya);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=========================================================\n";
        cout << "         GOOD COFFEE, GREAT COFFEE - SIMULATOR           \n";
        cout << "=========================================================\n";
        cout << "Level Barista : " << levelBarista << " (EXP: " << exp << ")"
             << " | Kas Kedai : $" << kasKedai << endl;
        cout << "Antrean Kasir : " << hitungJumlahAntrean(Q) << " pelanggan menunggu\n";
        cout << "---------------------------------------------------------\n";
        cout << "1. Lihat Buku Resep & Status Unlock (MLL)\n";
        cout << "2. Cek & Restock Bahan Baku\n";
        cout << "3. Terima Pelanggan Baru (Enqueue)\n";
        cout << "4. Lihat Antrean Pelanggan (Queue)\n";
        cout << "5. Seduh & Sajikan Pesanan Terdepan (Dequeue & Brew)\n";
        cout << "0. Tutup Kedai / Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
            tampilkanBukuResep(LK, levelBarista);

        } else if (pilihan == 2) {
            tampilkanStokBahan(LB);
            char mauRestock;
            cout << "Ingin membeli restock bahan? (y/n): ";
            cin >> mauRestock;
            if (mauRestock == 'y' || mauRestock == 'Y') {
                string namaBahan;
                int jumlahPaket;
                cout << "Masukkan nama bahan (gunakan underscore, misal Fresh_Milk): ";
                cin >> namaBahan;
                cout << "Jumlah paket (+3 stok per paket): ";
                cin >> jumlahPaket;
                restockBahanBaku(LB, namaBahan, jumlahPaket, kasKedai);
            } else {
                cout << "Tidak ada pembelian bahan";
            }

        } else if (pilihan == 3) {
            tampilkanBukuResep(LK, levelBarista);
            string namaPelanggan, namaKopi;
            cout << "Nama Pelanggan: ";
            cin >> namaPelanggan;
            cout << "Nama Kopi yang dipesan (gunakan underscore, misal Caffe_Latte): ";
            cin >> namaKopi;

            adrKopi cekMenu = searchKopi(LK, namaKopi);
            if (cekMenu == nullptr) {
                cout << ">> Menu kopi '" << namaKopi << "' tidak tersedia di buku resep!\n";
            } else if (levelBarista < cekMenu->info.requiredLevel) {
                cout << ">> Menu '" << namaKopi << "' masih LOCKED! Butuh Barista mencapai Level "
                     << cekMenu->info.requiredLevel << ".\n" << "Pesanan tidak bisa dibuat.";
            } else {
                adrOrder orderBaru = alokasiOrder(nomorAntreanBerikutnya, namaPelanggan, namaKopi);
                enqueueOrder(Q, orderBaru);
                nomorAntreanBerikutnya++;
                cout << ">> Pesanan " << namaPelanggan << " (" << namaKopi
                     << ") berhasil masuk ke antrean!\n";
            }

        } else if (pilihan == 4) {
            tampilkanAntreanOrder(Q);

        } else if (pilihan == 5) {
            seduhPesananTerdepan(Q, LK, levelBarista, exp, kasKedai);

        } else if (pilihan == 0) {
            cout << "\nKedai kopi ditutup. Terima kasih sudah bermain!\n";

        } else {
            cout << "\n>> Pilihan tidak valid! Silakan masukkan angka 0 - 5.\n";
        }
    }

    return 0;
}
