#include "dummy.h"

void tambahTokoDummy(listToko &L, string id, string nama, string kota, float rating) {
    infotypeToko t;
    t.idToko = id;
    t.nama = nama;
    t.kota = kota;
    t.rating = rating;
    insertLastToko(L, createElmToko(t));
}

void tambahProdukDummy(listToko &L, BinTree &root, string idToko, string kode, string nama,
                       string kategori, int harga, int stok) {
    infotypeProduk p;
    infotype x;
    p.kode = kode;
    p.nama = nama;
    p.kategori = kategori;
    p.harga = harga;
    p.stok = stok;

    adrToko T = findToko(L, idToko);
    adrProduk P = createElmProduk(p);
    insertLastProduk(T->lProduk, P);
    x.harga = P->info.harga;
    x.kode = P->info.kode;
    x.idToko = T->info.idToko;
    x.namaToko = T->info.nama;
    x.produk = P;
    insertNode(root, createNode(x));
}

void isiDataDummy(listToko &L, BinTree &root) {
    tambahTokoDummy(L, "T01", "Toko_Maju", "Bandung", 4.8);
    tambahTokoDummy(L, "T02", "Gadget_Kita", "Jakarta", 4.5);
    tambahTokoDummy(L, "T03", "Rumah_Buku", "Kuningan", 4.9);

    tambahProdukDummy(L, root, "T01", "P01", "Kemeja_Flanel", "Fashion", 150000, 20);
    tambahProdukDummy(L, root, "T01", "P02", "Sepatu_Lari", "Fashion", 450000, 0);
    tambahProdukDummy(L, root, "T01", "P03", "Topi_Baseball", "Fashion", 75000, 35);
    tambahProdukDummy(L, root, "T02", "P04", "Earphone_TWS", "Elektronik", 350000, 15);
    tambahProdukDummy(L, root, "T02", "P05", "Powerbank_10K", "Elektronik", 200000, 0);
    tambahProdukDummy(L, root, "T02", "P06", "Smartwatch", "Elektronik", 1250000, 8);
    tambahProdukDummy(L, root, "T03", "P07", "Novel_Fiksi", "Buku", 95000, 40);
    tambahProdukDummy(L, root, "T03", "P08", "Buku_Algoritma", "Buku", 150000, 12);
    tambahProdukDummy(L, root, "T03", "P09", "Kamus_Inggris", "Buku", 75000, 0);
}
