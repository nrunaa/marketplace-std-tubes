#ifndef BST_H
#define BST_H

#include <iostream>
#include "produk.h"
using namespace std;

struct IndeksProduk {
    int harga;
    string kode;
    string idToko;
    string namaToko;
    adrProduk produk;
};

typedef IndeksProduk infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

typedef address BinTree;

/*
I.S. : root terdefinisi (belum diinisialisasi)
F.S. : Tree kosong, root bernilai nullptr
*/
void createTree(BinTree &root);

/*
I.S. : root terdefinisi (boleh kosong maupun berisi)
F.S. : Mengembalikan true jika tree kosong (root = nullptr), selain itu false
*/
bool isEmpty(BinTree root);

/*
I.S. : x terdefinisi berisi data produk
F.S. : Mengembalikan alamat node baru yang berisi info x,
       left dan right = nullptr
*/
address createNode(infotype x);

/*
I.S. : P terdefinisi (alamat node)
F.S. : P bernilai nullptr
*/
void deallocate(address &P);

/*
I.S. : root terdefinisi (boleh kosong), P adalah node hasil alokasi
F.S. : Node P dimasukkan ke tree sesuai urutan BST (berdasarkan harga, jika harga
       sama dibandingkan berdasarkan kode). Jika harga dan kode sudah ada di tree,
       tree tidak berubah
*/
void insertNode(BinTree &root, address P);

/*
I.S. : root terdefinisi (boleh kosong), harga dan kode adalah kunci node yang akan dihapus
F.S. : Jika node dengan harga dan kode tersebut ditemukan, node dihapus dari tree
       dan struktur BST tetap terjaga (kasus tanpa anak, satu anak, atau dua anak
       dengan pengganti node terkecil di subtree kanan). Jika tidak ditemukan,
       tree tidak berubah
*/
void deleteNode(BinTree &root, int harga, string kode);

/*
I.S. : root terdefinisi (boleh kosong), harga dan kode adalah kunci yang dicari
F.S. : Mengembalikan alamat node dengan harga dan kode yang sama,
       atau nullptr jika tidak ditemukan
*/
address searchNode(BinTree root, int harga, string kode);

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Mengembalikan alamat node dengan harga terkecil (paling kiri),
       atau nullptr jika tree kosong
*/
address searchMin(BinTree root);

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Mengembalikan alamat node dengan harga terbesar (paling kanan),
       atau nullptr jika tree kosong
*/
address searchMax(BinTree root);

/*
I.S. : x terdefinisi berisi data produk
F.S. : Data x (ID toko, nama toko, kode, nama produk, kategori, stok, harga)
       ditampilkan ke layar dalam satu baris
*/
void printInfo(infotype x);

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Seluruh node ditampilkan secara in-order (harga dari terkecil ke terbesar).
       Jika tree kosong, tidak ada yang ditampilkan
*/
void showAllInOrder(BinTree root);

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Mengembalikan jumlah node yang ada di dalam tree
*/
int countNodes(BinTree root);

/*
I.S. : root terdefinisi (boleh kosong), hMin dan hMax adalah batas rentang harga
F.S. : Mengembalikan jumlah node dengan harga antara hMin dan hMax (inklusif)
*/
int countRentangHarga(BinTree root, int hMin, int hMax);

/*
I.S. : root terdefinisi (boleh kosong), hMin dan hMax adalah batas rentang harga
F.S. : Node dengan harga antara hMin dan hMax (inklusif) ditampilkan secara
       in-order (terurut dari harga terkecil)
*/
void showRentangHarga(BinTree root, int hMin, int hMax);

/*
I.S. : root terdefinisi (boleh kosong), hMin dan hMax adalah batas rentang harga
F.S. : Jika hMin > hMax, ditampilkan pesan kesalahan. Jika tidak ada produk pada
       rentang tersebut, ditampilkan pesan tidak ada produk. Jika ada, ditampilkan
       tabel produk pada rentang harga beserta jumlah yang ditemukan dari total produk
*/
void tampilProdukRentangHarga(BinTree root, int hMin, int hMax);

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Jika tree kosong, ditampilkan pesan "Tree masih kosong". Jika tidak,
       ditampilkan semua produk dengan harga termurah dan semua produk
       dengan harga termahal
*/
void tampilProdukMinMax(BinTree root);

#endif
