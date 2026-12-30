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
/*
I.S. : List L terdefinisi (boleh kosong maupun berisi)
F.S. : Mengembalikan true jika list L kosong (first dan last = nullptr), selain itu false
*/
bool isEmptyToko(listToko L);

/*
I.S. : List L terdefinisi (belum diinisialisasi)
F.S. : List L kosong, first dan last bernilai nullptr
*/
void createListToko(listToko &L);

/*
I.S. : X terdefinisi berisi data toko
F.S. : Mengembalikan alamat elemen toko baru yang berisi info X,
       next dan prev = nullptr, serta list produk (lProduk) kosong
*/
adrToko createElmToko(infotypeToko X);

// ---------- CREATE ----------
/*
I.S. : List L terdefinisi (boleh kosong), T adalah elemen toko hasil alokasi
F.S. : Elemen T menjadi elemen pertama pada list L
*/
void insertFirstToko(listToko &L, adrToko T);

/*
I.S. : List L terdefinisi (boleh kosong), T adalah elemen toko hasil alokasi
F.S. : Elemen T menjadi elemen terakhir pada list L
*/
void insertLastToko(listToko &L, adrToko T);

/*
I.S. : List L terdefinisi, X berisi data toko yang akan ditambahkan
F.S. : Jika ID toko belum dipakai dan rating valid (0 - 5), toko baru ditambahkan
       di akhir list L dan ditampilkan pesan berhasil. Jika ID sudah dipakai atau
       rating tidak valid, list L tidak berubah dan ditampilkan pesan kesalahan
*/
void tambahToko(listToko &L, infotypeToko X);

// ---------- DELETE ----------
/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Jika L tidak kosong, elemen pertama dilepas dari list dan alamatnya disimpan
       di T. Jika L kosong, T = nullptr
*/
void deleteFirstToko(listToko &L, adrToko &T);

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Jika L tidak kosong, elemen terakhir dilepas dari list dan alamatnya disimpan
       di T. Jika L kosong, T = nullptr
*/
void deleteLastToko(listToko &L, adrToko &T);

/*
I.S. : List L tidak kosong, Prec adalah elemen di dalam L yang memiliki elemen setelahnya
F.S. : Elemen setelah Prec dilepas dari list dan alamatnya disimpan di T,
       next dan prev dari T = nullptr
*/
void deleteAfterToko(listToko &L, adrToko Prec, adrToko &T);

/*
I.S. : List L tidak kosong, T adalah elemen toko yang ada di dalam list L
F.S. : Elemen T dilepas dari list L (di awal, di akhir, atau di tengah list)
       tanpa di-dealokasi
*/
void lepasToko(listToko &L, adrToko T);

// ---------- READ ----------
/*
I.S. : List L terdefinisi (boleh kosong), idToko terdefinisi
F.S. : Mengembalikan alamat toko dengan ID sama dengan idToko,
       atau nullptr jika tidak ditemukan
*/
adrToko findToko(listToko L, string idToko);

/*
I.S. : List L terdefinisi (boleh kosong), kode produk terdefinisi
F.S. : Mengembalikan alamat produk dengan kode yang dicari dari seluruh toko,
       dan T berisi alamat toko pemilik produk tersebut.
       Jika tidak ditemukan, mengembalikan nullptr dan T = nullptr
*/
adrProduk findProdukMarketplace(listToko L, string kode, adrToko &T);

/*
I.S. : T adalah alamat elemen toko yang valid (tidak nullptr)
F.S. : Data toko (ID, nama, kota, rating) ditampilkan ke layar
*/
void printToko(adrToko T);

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Jika L tidak kosong, seluruh toko ditampilkan (ID, nama, kota, rating,
       dan jumlah produk) beserta jumlah toko. Jika L kosong, ditampilkan
       pesan "Belum ada toko"
*/
void tampilSemuaToko(listToko L);

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Mengembalikan jumlah toko yang ada di dalam list L
*/
int nbToko(listToko L);

// ---------- UPDATE ----------
/*
I.S. : List L terdefinisi, idToko adalah ID toko yang akan diubah, X berisi data baru
F.S. : Jika toko ditemukan dan rating valid (0 - 5), nama, kota, dan rating toko
       diubah sesuai X. Jika toko tidak ditemukan atau rating tidak valid,
       data tidak berubah dan ditampilkan pesan kesalahan
*/
void ubahToko(listToko &L, string idToko, infotypeToko X);

// ---------- fungsionalitas khusus 3 ----------
/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Mengembalikan alamat toko dengan total nilai stok (harga x stok) tertinggi,
       dan maxNilai berisi nilai tersebut. Jika list kosong, mengembalikan nullptr
       dan maxNilai = 0
*/
adrToko findTokoStokTertinggi(listToko L, int &maxNilai);

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Jika L tidak kosong, ditampilkan total nilai stok tiap toko beserta toko
       dengan nilai stok tertinggi. Jika L kosong, ditampilkan pesan "Belum ada toko"
*/
void tampilTokoNilaiStokTertinggi(listToko L);

// ---------- fungsionalitas opsional ----------
/*
I.S. : List L terdefinisi (boleh kosong), kategori dan harga acuan terdefinisi
F.S. : Ditampilkan produk dengan kategori yang sama dan harga paling mendekati
       harga acuan dari seluruh toko. Jika tidak ada produk dengan kategori
       tersebut, ditampilkan pesan bahwa kategori tidak ditemukan
*/
void rekomendasiProduk(listToko L, string kategori, int harga);

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Ditampilkan tabel jumlah produk dan rata-rata harga untuk setiap kategori
       (tiap kategori hanya sekali) dari seluruh toko.
       Jika belum ada produk, ditampilkan pesan "Belum ada produk"
*/
void statistikKategori(listToko L);

#endif // TOKO_H_INCLUDED
