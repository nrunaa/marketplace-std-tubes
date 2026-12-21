#ifndef TOKO_H_INCLUDED
#define TOKO_H_INCLUDED

#include "produk.h"

// ================= PARENT : TOKO =================
struct infotypeToko {
    string idToko;
    string nama;
    string kota;
    float rating;
};

typedef struct elmToko *adrToko;

struct elmToko {
    infotypeToko info;
    listProduk lProduk;     // setiap toko punya list produknya sendiri
    adrToko next;
    adrToko prev;
};

struct listToko {
    adrToko first;
    adrToko last;
};

// ---------- primitif ----------
bool isEmptyToko(listToko L);
void createListToko(listToko &L);
adrToko createElmToko(infotypeToko X);

// ---------- CREATE ----------
void insertFirstToko(listToko &L, adrToko T);
void insertLastToko(listToko &L, adrToko T);
void tambahToko(listToko &L, infotypeToko X);

// ---------- DELETE ----------
void deleteFirstToko(listToko &L, adrToko &T);
void deleteLastToko(listToko &L, adrToko &T);
void deleteAfterToko(listToko &L, adrToko Prec, adrToko &T);
void lepasToko(listToko &L, adrToko T);

// ---------- READ ----------
adrToko findToko(listToko L, string idToko);
adrProduk findProdukMarketplace(listToko L, string kode, adrToko &T);
void printToko(adrToko T);
int nbToko(listToko L);

// ---------- UPDATE ----------
void ubahToko(listToko &L, string idToko, infotypeToko X);

// ---------- fungsionalitas khusus 3 ----------
adrToko findTokoStokTertinggi(listToko L, int &maxNilai);
void tampilTokoNilaiStokTertinggi(listToko L);

// ---------- fungsionalitas opsional ----------
void rekomendasiProduk(listToko L, string kategori, int harga);
void statistikKategori(listToko L);

#endif // TOKO_H_INCLUDED
