#ifndef DUMMY_H
#define DUMMY_H

#include "Toko.h"
#include "produk.h"
#include "bst.h"

void tambahTokoDummy(listToko &L, string id, string nama, string kota, float rating);
void tambahProdukDummy(listToko &L, BinTree &root, string idToko, string kode, string nama,
                       string kategori, int harga, int stok);
void isiDataDummy(listToko &L, BinTree &root);

#endif
