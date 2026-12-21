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
/*
I.S. : List LP terdefinisi (boleh kosong maupun berisi)
F.S. : Mengembalikan true jika list LP kosong (first dan last = nullptr), selain itu false
*/
bool isEmptyProduk(listProduk LP);

/*
I.S. : List LP terdefinisi (belum diinisialisasi)
F.S. : List LP kosong, first dan last bernilai nullptr
*/
void createListProduk(listProduk &LP);

/*
I.S. : X terdefinisi berisi data produk
F.S. : Mengembalikan alamat elemen produk baru yang berisi info X,
       next dan prev = nullptr
*/
adrProduk createElmProduk(infotypeProduk X);

// ---------- CREATE ----------
/*
I.S. : List LP terdefinisi (boleh kosong), P adalah elemen produk hasil alokasi
F.S. : Elemen P menjadi elemen pertama pada list LP
*/
void insertFirstProduk(listProduk &LP, adrProduk P);

/*
I.S. : List LP terdefinisi (boleh kosong), P adalah elemen produk hasil alokasi
F.S. : Elemen P menjadi elemen terakhir pada list LP
*/
void insertLastProduk(listProduk &LP, adrProduk P);

// ---------- DELETE ----------
/*
I.S. : List LP terdefinisi (boleh kosong)
F.S. : Jika LP tidak kosong, elemen pertama dilepas dari list dan alamatnya disimpan
       di P. Jika LP kosong, P = nullptr
*/
void deleteFirstProduk(listProduk &LP, adrProduk &P);

/*
I.S. : List LP terdefinisi (boleh kosong)
F.S. : Jika LP tidak kosong, elemen terakhir dilepas dari list dan alamatnya disimpan
       di P. Jika LP kosong, P = nullptr
*/
void deleteLastProduk(listProduk &LP, adrProduk &P);

/*
I.S. : List LP tidak kosong, Prec adalah elemen di dalam LP yang memiliki elemen setelahnya
F.S. : Elemen setelah Prec dilepas dari list dan alamatnya disimpan di P,
       next dan prev dari P = nullptr
*/
void deleteAfterProduk(listProduk &LP, adrProduk Prec, adrProduk &P);

/*
I.S. : List LP tidak kosong, P adalah elemen produk yang ada di dalam list LP
F.S. : Elemen P dilepas dari list LP (di awal, di akhir, atau di tengah list)
       tanpa di-dealokasi
*/
void lepasProduk(listProduk &LP, adrProduk P);

// ---------- READ ----------
/*
I.S. : List LP terdefinisi (boleh kosong), kode terdefinisi
F.S. : Mengembalikan alamat produk dengan kode yang dicari,
       atau nullptr jika tidak ditemukan
*/
adrProduk findProduk(listProduk LP, string kode);

/*
I.S. : List LP terdefinisi (boleh kosong)
F.S. : Mengembalikan jumlah produk yang ada di dalam list LP
*/
int nbProduk(listProduk LP);

// ---------- UPDATE ----------
/*
I.S. : P adalah elemen produk yang valid, X berisi data baru
F.S. : Data produk pada P diubah sesuai X
*/
void ubahProduk(adrProduk P, infotypeProduk X);

// ---------- fungsi produk lainnya ----------
/*
I.S. : List LP terdefinisi (boleh kosong)
F.S. : Mengembalikan total nilai stok (harga x stok) dari seluruh produk di LP,
       0 jika list kosong
*/
int totalNilaiStok(listProduk LP);

/*
I.S. : List LP terdefinisi (boleh kosong), kategori terdefinisi
F.S. : Mengembalikan jumlah produk di LP yang berkategori sama dengan kategori
*/
int jumlahKategori(listProduk LP, string kategori);

/*
I.S. : List LP terdefinisi (boleh kosong), kategori terdefinisi
F.S. : Mengembalikan total harga seluruh produk di LP yang berkategori sama
       dengan kategori
*/
int totalHargaKategori(listProduk LP, string kategori);

/*
I.S. : List LP terdefinisi (boleh kosong), P adalah elemen produk di dalam LP
F.S. : Mengembalikan true jika kategori P sudah muncul pada elemen sebelum P
       di dalam LP, selain itu false
*/
bool kategoriSudahAda(listProduk LP, adrProduk P);

/*
I.S. : List LP (produk milik satu toko) dan tree root terdefinisi (boleh kosong),
       idToko, namaToko, dan X berisi data produk yang akan ditambahkan
F.S. : Produk X ditambahkan ke list LP, dan data produk tersebut juga
       dimasukkan ke tree BST (root) berdasarkan harga
*/
void tambahProdukKeToko(listProduk &LP, string idToko, string namaToko, infotypeProduk X, BinTree &root);

/*
I.S. : List LP (produk milik toko namaToko) dan tree root terdefinisi (boleh kosong)
F.S. : Seluruh produk di LP yang stoknya 0 dihapus dari list LP,
       dan node produk tersebut juga dihapus dari tree BST (root)
*/
void hapusProdukStokNol(listProduk &LP, string namaToko, BinTree &root);

#endif // PRODUK_H_INCLUDED
