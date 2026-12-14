#include "coffee.h"

// PRIMITIF MASTER BAHAN
void createListBahan(ListBahan &LB) {
    LB.first = nullptr;
}

adrBahan alokasiBahan(string namaBahan, int stok, string satuan, int jumlahRestock, int hargaRestock) {
    adrBahan P = new ElmBahan;
    P->info.namaBahan = namaBahan;
    P->info.stok = stok;
    P->info.satuan = satuan;
    P->info.jumlahRestock = jumlahRestock;
    P->info.hargaRestock = hargaRestock;
    P->next = nullptr;
    return P;
}

void insertBahanLast(ListBahan &LB, adrBahan P) {
    if (LB.first == nullptr) {
        LB.first = P;
    } else {
        adrBahan Q = LB.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrBahan searchBahan(ListBahan LB, string namaBahan) {
    adrBahan P = LB.first;
    while (P != nullptr) {
        if (P->info.namaBahan == namaBahan) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

// PRIMITIF MULTI LINKED LIST RESEP
void createListKopi(ListMenuKopi &LK) {
    LK.first = nullptr;
}

adrKopi alokasiKopi(string idMenu, string namaKopi, int hargaJual, int requiredLevel) {
    adrKopi P = new ElmKopi;
    P->info.idMenu = idMenu;
    P->info.namaKopi = namaKopi;
    P->info.hargaJual = hargaJual;
    P->info.requiredLevel = requiredLevel;
    P->next = nullptr;
    P->firstRacikan = nullptr;
    return P;
}

adrRacikan alokasiRacikan(string aksiBarista, int jumlahTakaran, adrBahan ptrBahan) {
    adrRacikan R = new ElmRacikan;
    R->info.aksiBarista = aksiBarista;
    R->info.jumlahTakaran = jumlahTakaran;
    R->ptrBahan = ptrBahan;
    R->next = nullptr;
    return R;
}

void insertKopiLast(ListMenuKopi &LK, adrKopi P) {
    if (LK.first == nullptr) {
        LK.first = P;
    } else {
        adrKopi Q = LK.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertRacikanLast(adrKopi &K, adrRacikan R) {
    if (K != nullptr) {
        if (K->firstRacikan == nullptr) {
            K->firstRacikan = R;
        } else {
            adrRacikan Q = K->firstRacikan;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = R;
        }
    }
}

adrKopi searchKopi(ListMenuKopi LK, string namaKopi) {
    adrKopi P = LK.first;
    while (P != nullptr) {
        if (P->info.namaKopi == namaKopi) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

// PRIMITIF QUEUE ORDER
void createQueue(QueueOrder &Q) {
    Q.head = nullptr;
    Q.tail = nullptr;
}

bool isEmptyQueue(QueueOrder Q) {
    return Q.head == nullptr;
}

adrOrder alokasiOrder(int nomorAntrean, string namaPelanggan, string namaKopiDipesan) {
    adrOrder P = new ElmOrder;
    P->info.nomorAntrean = nomorAntrean;
    P->info.namaPelanggan = namaPelanggan;
    P->info.namaKopiDipesan = namaKopiDipesan;
    P->next = nullptr;
    return P;
}

void enqueueOrder(QueueOrder &Q, adrOrder P) {
    if (isEmptyQueue(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
}

void dequeueOrder(QueueOrder &Q, adrOrder &P) {
    if (isEmptyQueue(Q)) {
        P = nullptr;
    } else {
        P = Q.head;
        Q.head = Q.head->next;
        if (Q.head == nullptr) {
            Q.tail = nullptr;
        }
        P->next = nullptr;
    }
}

int hitungJumlahAntrean(QueueOrder Q) {
    int count = 0;
    adrOrder P = Q.head;
    while (P != nullptr) {
        count++;
        P = P->next;
    }
    return count;
}

// SUBPROGRAM GAME
void inisialisasiDataKedai(ListBahan &LB, ListMenuKopi &LK, QueueOrder &Q, int &nomorAntreanBerikutnya) {
    // 1. Inisialisasi Master Bahan Baku (nama, stokAwal, satuan, isiPerPaketRestock, hargaRestock)
    adrBahan bKopi   = alokasiBahan("Biji_Kopi", 150, "gr", 250, 15);
    adrBahan bSusu   = alokasiBahan("Fresh_Milk", 300, "ml", 500, 12);
    adrBahan bEs     = alokasiBahan("Es_Batu", 500, "gr", 500, 5);
    adrBahan bCaramel= alokasiBahan("Caramel_Syrup", 100, "ml", 200, 18);
    adrBahan bCoklat = alokasiBahan("Cokelat_Bubuk", 100, "gr", 200, 16);

    insertBahanLast(LB, bKopi);
    insertBahanLast(LB, bSusu);
    insertBahanLast(LB, bEs);
    insertBahanLast(LB, bCaramel);
    insertBahanLast(LB, bCoklat);

    // 2. Inisialisasi Buku Resep (MLL 1-N)
    // Menu 1: Iced_Americano (Butuh 100gr Es + 30gr Kopi)
    adrKopi k1 = alokasiKopi("M01", "Iced_Americano", 20, 1);
    insertRacikanLast(k1, alokasiRacikan("Add", 100, bEs));
    insertRacikanLast(k1, alokasiRacikan("Brew", 30, bKopi));
    insertKopiLast(LK, k1);

    // Menu 2: Caffe_Latte (Butuh 20gr Kopi + 150ml Susu)
    adrKopi k2 = alokasiKopi("M02", "Caffe_Latte", 25, 1);
    insertRacikanLast(k2, alokasiRacikan("Brew", 20, bKopi));
    insertRacikanLast(k2, alokasiRacikan("Steam", 150, bSusu));
    insertKopiLast(LK, k2);

    // Menu 3: Caramel_Macchiato (Level 2)
    adrKopi k3 = alokasiKopi("M03", "Caramel_Macchiato", 35, 2);
    insertRacikanLast(k3, alokasiRacikan("Steam", 150, bSusu));
    insertRacikanLast(k3, alokasiRacikan("Brew", 20, bKopi));
    insertRacikanLast(k3, alokasiRacikan("Pour", 25, bCaramel));
    insertKopiLast(LK, k3);

    // Menu 4: Caffe_Mocha (Level 3)
    adrKopi k4 = alokasiKopi("M04", "Caffe_Mocha", 40, 3);
    insertRacikanLast(k4, alokasiRacikan("Brew", 20, bKopi));
    insertRacikanLast(k4, alokasiRacikan("Add", 25, bCoklat));
    insertRacikanLast(k4, alokasiRacikan("Steam", 150, bSusu));
    insertKopiLast(LK, k4);

    // 3. Inisialisasi 2 Pelanggan Awal di Queue
    enqueueOrder(Q, alokasiOrder(1, "Budi", "Iced_Americano"));
    enqueueOrder(Q, alokasiOrder(2, "Siti", "Caffe_Latte"));
    nomorAntreanBerikutnya = 3;
}

void tampilkanBukuResep(ListMenuKopi LK, int levelBarista) {
    cout << "\n==================== BUKU RESEP KOPI ====================\n";
    adrKopi K = LK.first;
    while (K != nullptr) {
        cout << "[" << K->info.idMenu << "] " << K->info.namaKopi
             << " | Harga: $" << K->info.hargaJual;

        if (levelBarista >= K->info.requiredLevel) {
            cout << " | Status: [UNLOCKED]\n";
            adrRacikan R = K->firstRacikan;
            int step = 1;
            while (R != nullptr) {
                cout << "    Step " << step << ": " << R->info.aksiBarista
                     << " " << R->ptrBahan->info.namaBahan
                     << " (" << R->info.jumlahTakaran << " " << R->ptrBahan->info.satuan << ")"
                     << " [Sisa Stok: " << R->ptrBahan->info.stok << " " << R->ptrBahan->info.satuan << "]\n";
                R = R->next;
                step++;
            }
        } else {
            cout << " | Status: [LOCKED - Butuh Level " << K->info.requiredLevel << "]\n";
        }
        cout << "---------------------------------------------------------\n";
        K = K->next;
    }
}

void tampilkanStokBahan(ListBahan LB) {
    cout << "\n================= STOK BAHAN BAKU KEDAI =================\n";
    adrBahan B = LB.first;
    int no = 1;
    while (B != nullptr) {
        cout << no << ". " << B->info.namaBahan
             << " | Sisa: " << B->info.stok << " " << B->info.satuan
             << " | Restock (+" << B->info.jumlahRestock << " " << B->info.satuan
             << "): $" << B->info.hargaRestock << endl;
        B = B->next;
        no++;
    }
    cout << "=========================================================\n";
}

void restockBahanBaku(ListBahan &LB, string namaBahan, int jumlahPaket, int &kasKedai) {
    adrBahan B = searchBahan(LB, namaBahan);
    if (B == nullptr) {
        cout << ">> Bahan '" << namaBahan << "' tidak ditemukan!\n";
        return;
    }
    if (jumlahPaket <= 0) {
        cout << ">> Jumlah paket restock minimal 1.\n";
        return;
    }

    int totalBiaya = B->info.hargaRestock * jumlahPaket;
    if (kasKedai < totalBiaya) {
        cout << ">> Kas kedai tidak mencukupi! Butuh $" << totalBiaya
             << ", kas saat ini $" << kasKedai << ".\n";
    } else {
        int totalTambah = B->info.jumlahRestock * jumlahPaket;
        kasKedai -= totalBiaya;
        B->info.stok += totalTambah;
        cout << ">> Berhasil restock " << namaBahan << " sebanyak +" << totalTambah
             << " " << B->info.satuan << "! (Sisa Kas: $" << kasKedai << ")\n";
    }
}

bool cekKetersediaanBahanResep(adrKopi K) {
    if (K == nullptr) return false;
    adrRacikan R = K->firstRacikan;
    while (R != nullptr) {
        if (R->ptrBahan == nullptr || R->ptrBahan->info.stok < R->info.jumlahTakaran) {
            return false;
        }
        R = R->next;
    }
    return true;
}

void tampilkanAntreanOrder(QueueOrder Q) {
    cout << "\n=============== ANTREAN PELANGGAN KASIR =================\n";
    if (isEmptyQueue(Q)) {
        cout << "Belum ada pelanggan yang mengantre.\n";
    } else {
        adrOrder P = Q.head;
        int posisi = 1;
        while (P != nullptr) {
            cout << posisi << ". [Antrean #" << P->info.nomorAntrean << "] "
                 << P->info.namaPelanggan << " -> Pesan: " << P->info.namaKopiDipesan;
            if (posisi == 1) {
                cout << "  <-- (TERDEPAN)";
            }
            cout << endl;
            P = P->next;
            posisi++;
        }
    }
    cout << "=========================================================\n";
}

void seduhPesananTerdepan(QueueOrder &Q, ListMenuKopi LK, int &levelBarista, int &exp, int &kasKedai) {
    if (isEmptyQueue(Q)) {
        cout << "\n>> Tidak ada pesanan di dalam antrean!\n";
        return;
    }

    adrOrder pesananDepan = Q.head;
    adrKopi resep = searchKopi(LK, pesananDepan->info.namaKopiDipesan);

    if (resep == nullptr) {
        cout << "\n>> Resep '" << pesananDepan->info.namaKopiDipesan << "' tidak ada di buku menu!\n";
        return;
    }

    // Cek ketersediaan stok bahan baku sebelum mengeluarkan pesanan dari antrean
    if (!cekKetersediaanBahanResep(resep)) {
        cout << "\n>> GAGAL MENYEDUH! Salah satu bahan untuk " << resep->info.namaKopi
             << " habis. Silakan restock bahan terlebih dahulu!\n";
        return;
    }

    // Keluarkan pesanan terdepan dari Queue (Dequeue)
    dequeueOrder(Q, pesananDepan);

    cout << "\n=========================================================\n";
    cout << "MEMPROSES PESANAN #" << pesananDepan->info.nomorAntrean
         << " - Pelanggan: " << pesananDepan->info.namaPelanggan << endl;
    cout << "Menu: " << resep->info.namaKopi << endl;
    cout << "=========================================================\n";

    // Traversal langkah racikan pada child MLL secara interaktif
    adrRacikan R = resep->firstRacikan;
    int step = 1;
    int kesalahan = 0;
    string inputAksi;

    while (R != nullptr) {
        cout << "Langkah " << step << ": " << R->ptrBahan->info.namaBahan
             << " (" << R->info.jumlahTakaran << ") -> Instruksi: [" << R->info.aksiBarista << "]\n";
        cout << "Ketik aksi barista sesuai instruksi: ";
        cin >> inputAksi;

        if (inputAksi == R->info.aksiBarista) {
            cout << "   -> Tepat sekali!\n";
        } else {
            cout << "   -> Kurang tepat (seharusnya '" << R->info.aksiBarista << "'), tips berkurang!\n";
            kesalahan++;
        }

        // Kurangi stok bahan baku pada node master bahan
        R->ptrBahan->info.stok -= R->info.jumlahTakaran;
        R = R->next;
        step++;
    }

    // Hitung pendapatan dan tips
    int tips = (kesalahan == 0) ? 5 : 0;
    int totalDapat = resep->info.hargaJual + tips;
    kasKedai += totalDapat;
    exp += 10;

    cout << "\n*** PESANAN SELESAI DISAJIKAN! ***\n";
    cout << "Pendapatan: $" << resep->info.hargaJual << " + Tips: $" << tips
         << " (Total Kas: $" << kasKedai << ")\n";
    cout << "EXP Barista +10 (Total EXP: " << exp << ")\n";

    // Cek kenaikan level barista (setiap kelipatan 20 EXP naik 1 level)
    int levelBaru = (exp / 20) + 1;
    if (levelBaru > levelBarista) {
        levelBarista = levelBaru;
        cout << ">>> SELAMAT! LEVEL BARISTA NAIK KE LEVEL " << levelBarista << "! <<<\n";
        cout << ">>> Cek Buku Resep untuk melihat menu baru yang terbuka! <<<\n";
    }

    delete pesananDepan;
}
