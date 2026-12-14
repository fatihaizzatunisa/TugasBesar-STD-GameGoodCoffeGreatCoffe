#ifndef COFFEE_H_INCLUDED
#define COFFEE_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

// List Bahan Baku
struct Bahan {
    string namaBahan;
    int stok;
    string satuan;
    int jumlahRestock;
    int hargaRestock;
};

typedef struct ElmBahan *adrBahan;
struct ElmBahan {
    Bahan info;
    adrBahan next;
};

struct ListBahan {
    adrBahan first;
};

// Buku Resep Kopi
struct Racikan {
    string aksiBarista;
    int jumlahTakaran;
};

typedef struct ElmRacikan *adrRacikan;
struct ElmRacikan {
    Racikan info;
    adrBahan ptrBahan;  // Pointer relasi ke node bahan pada ListBahan
    adrRacikan next;
};

struct MenuKopi {
    string idMenu;
    string namaKopi;
    int hargaJual;
    int requiredLevel;
};

typedef struct ElmKopi *adrKopi;
struct ElmKopi {
    MenuKopi info;
    adrKopi next;
    adrRacikan firstRacikan;
};

struct ListMenuKopi {
    adrKopi first;
};

// Queue (Antrian Pelanggan)
struct Order {
    int nomorAntrean;
    string namaPelanggan;
    string namaKopiDipesan;
};

typedef struct ElmOrder *adrOrder;
struct ElmOrder {
    Order info;
    adrOrder next;
};

struct QueueOrder {
    adrOrder head;
    adrOrder tail;
};

// PRIMITIF MASTER BAHAN
void createListBahan(ListBahan &LB);
adrBahan alokasiBahan(string namaBahan, int stok, string satuan, int jumlahRestock, int hargaRestock);
void insertBahanLast(ListBahan &LB, adrBahan P);
adrBahan searchBahan(ListBahan LB, string namaBahan);

// PRIMITIF MULTI LINKED LIST RESEP
void createListKopi(ListMenuKopi &LK);
adrKopi alokasiKopi(string idMenu, string namaKopi, int hargaJual, int requiredLevel);
adrRacikan alokasiRacikan(string aksiBarista, int jumlahTakaran, adrBahan ptrBahan);void insertKopiLast(ListMenuKopi &LK, adrKopi P);
void insertRacikanLast(adrKopi &K, adrRacikan R);
adrKopi searchKopi(ListMenuKopi LK, string namaKopi);

// PRIMITIF QUEUE ORDER
void createQueue(QueueOrder &Q);
bool isEmptyQueue(QueueOrder Q);
adrOrder alokasiOrder(int nomorAntrean, string namaPelanggan, string namaKopiDipesan);
void enqueueOrder(QueueOrder &Q, adrOrder P);
void dequeueOrder(QueueOrder &Q, adrOrder &P);
int hitungJumlahAntrean(QueueOrder Q);

// SUBPROGRAM GAME
void inisialisasiDataKedai(ListBahan &LB, ListMenuKopi &LK, QueueOrder &Q, int &nomorAntreanBerikutnya);
void tampilkanBukuResep(ListMenuKopi LK, int levelBarista);
void tampilkanStokBahan(ListBahan LB);
void restockBahanBaku(ListBahan &LB, string namaBahan, int jumlahPaket, int &kasKedai);
void tampilkanAntreanOrder(QueueOrder Q);
bool cekKetersediaanBahanResep(adrKopi K);
void seduhPesananTerdepan(QueueOrder &Q, ListMenuKopi LK, int &levelBarista, int &exp, int &kasKedai);

#endif
