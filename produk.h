#ifndef PRODUK_H_INCLUDED
#define PRODUK_H_INCLUDED

#include <iostream>
using namespace std;

// ================= CHILD : PRODUK =================
struct infotypeProduk {
    string kode;
    string nama;
    string kategori;
    int harga;
    int stok;
};

typedef struct elmProduk *adrProduk;

struct elmProduk {
    infotypeProduk info;
    adrProduk next;
    adrProduk prev;
};

struct listProduk {
    adrProduk first;
    adrProduk last;
};

// tipe pohon BST (isi lengkapnya ada di bst.h)
typedef struct Node *address;
typedef address BinTree;

// ---------- primitif ----------
bool isEmptyProduk(listProduk LP);
void createListProduk(listProduk &LP);
adrProduk createElmProduk(infotypeProduk X);

// ---------- CREATE ----------
void insertFirstProduk(listProduk &LP, adrProduk P);
void insertLastProduk(listProduk &LP, adrProduk P);

// ---------- DELETE ----------
void deleteFirstProduk(listProduk &LP, adrProduk &P);
void deleteLastProduk(listProduk &LP, adrProduk &P);
void deleteAfterProduk(listProduk &LP, adrProduk Prec, adrProduk &P);
void lepasProduk(listProduk &LP, adrProduk P);

// ---------- READ ----------
adrProduk findProduk(listProduk LP, string kode);
int nbProduk(listProduk LP);

// ---------- UPDATE ----------
void ubahProduk(adrProduk P, infotypeProduk X);

// ---------- fungsi produk lainnya ----------
int totalNilaiStok(listProduk LP);
int jumlahKategori(listProduk LP, string kategori);
int totalHargaKategori(listProduk LP, string kategori);
bool kategoriSudahAda(listProduk LP, adrProduk P);
void tambahProdukKeToko(listProduk &LP, string idToko, string namaToko, infotypeProduk X, BinTree &root);
void hapusProdukStokNol(listProduk &LP, string namaToko, BinTree &root);

#endif // PRODUK_H_INCLUDED
