#include "produk.h"
#include "bst.h"

/*
I.S. : List LP terdefinisi (boleh kosong maupun berisi)
F.S. : Mengembalikan true jika list LP kosong (first dan last = nullptr), selain itu false
*/
bool isEmptyProduk(listProduk LP) {
    return LP.first == nullptr && LP.last == nullptr;
}

/*
I.S. : List LP terdefinisi (belum diinisialisasi)
F.S. : List LP kosong, first dan last bernilai nullptr
*/
void createListProduk(listProduk &LP) {
    LP.first = nullptr;
    LP.last = nullptr;
}

/*
I.S. : X terdefinisi berisi data produk
F.S. : Mengembalikan alamat elemen produk baru yang berisi info X,
       next dan prev = nullptr
*/
adrProduk createElmProduk(infotypeProduk X) {
    adrProduk P = new elmProduk;
    P->info = X;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

/*
I.S. : List LP terdefinisi (boleh kosong), P adalah elemen produk hasil alokasi
F.S. : Elemen P menjadi elemen pertama pada list LP
*/
void insertFirstProduk(listProduk &LP, adrProduk P) {
    if (isEmptyProduk(LP)) {
        LP.first = P;
        LP.last = P;
    } else {
        P->next = LP.first;
        LP.first->prev = P;
        LP.first = P;
    }
}

/*
I.S. : List LP terdefinisi (boleh kosong), P adalah elemen produk hasil alokasi
F.S. : Elemen P menjadi elemen terakhir pada list LP
*/
void insertLastProduk(listProduk &LP, adrProduk P) {
    if (isEmptyProduk(LP)) {
        LP.first = P;
        LP.last = P;
    } else {
        P->prev = LP.last;
        LP.last->next = P;
        LP.last = P;
    }
}

/*
I.S. : List LP terdefinisi (boleh kosong)
F.S. : Jika LP tidak kosong, elemen pertama dilepas dari list dan alamatnya disimpan
       di P. Jika LP kosong, P = nullptr
*/
void deleteFirstProduk(listProduk &LP, adrProduk &P) {
    if (isEmptyProduk(LP)) {
        P = nullptr;
    } else if (LP.first == LP.last) {
        P = LP.first;
        LP.first = nullptr;
        LP.last = nullptr;
    } else {
        P = LP.first;
        LP.first = P->next;
        P->next = nullptr;
        LP.first->prev = nullptr;
    }
}

/*
I.S. : List LP terdefinisi (boleh kosong)
F.S. : Jika LP tidak kosong, elemen terakhir dilepas dari list dan alamatnya disimpan
       di P. Jika LP kosong, P = nullptr
*/
void deleteLastProduk(listProduk &LP, adrProduk &P) {
    if (isEmptyProduk(LP)) {
        P = nullptr;
    } else if (LP.first == LP.last) {
        P = LP.first;
        LP.first = nullptr;
        LP.last = nullptr;
    } else {
        P = LP.last;
        LP.last = P->prev;
        P->prev = nullptr;
        LP.last->next = nullptr;
    }
}

/*
I.S. : List LP tidak kosong, Prec adalah elemen di dalam LP yang memiliki elemen setelahnya
F.S. : Elemen setelah Prec dilepas dari list dan alamatnya disimpan di P,
       next dan prev dari P = nullptr
*/
void deleteAfterProduk(listProduk &LP, adrProduk Prec, adrProduk &P) {
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != nullptr) {
        P->next->prev = Prec;
    } else {
        LP.last = Prec;
    }
    P->next = nullptr;
    P->prev = nullptr;
}

/*
I.S. : List LP tidak kosong, P adalah elemen produk yang ada di dalam list LP
F.S. : Elemen P dilepas dari list LP (di awal, di akhir, atau di tengah list)
       tanpa di-dealokasi
*/
void lepasProduk(listProduk &LP, adrProduk P) {
    adrProduk Q;
    if (P == LP.first) {
        deleteFirstProduk(LP, Q);
    } else if (P == LP.last) {
        deleteLastProduk(LP, Q);
    } else {
        deleteAfterProduk(LP, P->prev, Q);
    }
}

/*
I.S. : List LP terdefinisi (boleh kosong), kode terdefinisi
F.S. : Mengembalikan alamat produk dengan kode yang dicari,
       atau nullptr jika tidak ditemukan
*/
adrProduk findProduk(listProduk LP, string kode) {
    adrProduk P = LP.first;
    while (P != nullptr && P->info.kode != kode) {
        P = P->next;
    }
    return P;
}

/*
I.S. : List LP terdefinisi (boleh kosong)
F.S. : Mengembalikan jumlah produk yang ada di dalam list LP
*/
int nbProduk(listProduk LP) {
    adrProduk P = LP.first;
    int n = 0;
    while (P != nullptr) {
        n = n + 1;
        P = P->next;
    }
    return n;
}

/*
I.S. : P adalah elemen produk yang valid, X berisi data baru
F.S. : Nama, kategori, harga, dan stok produk pada P diubah sesuai X
       (kode produk tidak berubah)
*/
void ubahProduk(adrProduk P, infotypeProduk X) {
    P->info.nama = X.nama;
    P->info.kategori = X.kategori;
    P->info.harga = X.harga;
    P->info.stok = X.stok;
}

/*
I.S. : List LP terdefinisi (boleh kosong)
F.S. : Mengembalikan total nilai stok (harga x stok) dari seluruh produk di LP,
       0 jika list kosong
*/
int totalNilaiStok(listProduk LP) {
    adrProduk P = LP.first;
    int total = 0;
    while (P != nullptr) {
        total = total + P->info.harga * P->info.stok;
        P = P->next;
    }
    return total;
}

/*
I.S. : List LP terdefinisi (boleh kosong), kategori terdefinisi
F.S. : Mengembalikan jumlah produk di LP yang berkategori sama dengan kategori
*/
int jumlahKategori(listProduk LP, string kategori) {
    adrProduk P = LP.first;
    int n = 0;
    while (P != nullptr) {
        if (P->info.kategori == kategori) {
            n = n + 1;
        }
        P = P->next;
    }
    return n;
}

/*
I.S. : List LP terdefinisi (boleh kosong), kategori terdefinisi
F.S. : Mengembalikan total harga seluruh produk di LP yang berkategori sama
       dengan kategori
*/
int totalHargaKategori(listProduk LP, string kategori) {
    adrProduk P = LP.first;
    int total = 0;
    while (P != nullptr) {
        if (P->info.kategori == kategori) {
            total = total + P->info.harga;
        }
        P = P->next;
    }
    return total;
}

/*
I.S. : List LP terdefinisi (boleh kosong), P adalah elemen produk di dalam LP
F.S. : Mengembalikan true jika kategori P sudah muncul pada elemen sebelum P
       di dalam LP, selain itu false
*/
bool kategoriSudahAda(listProduk LP, adrProduk P) {
    adrProduk Q = LP.first;
    bool ada = false;
    while (Q != P) {
        if (Q->info.kategori == P->info.kategori) {
            ada = true;
        }
        Q = Q->next;
    }
    return ada;
}

/*
I.S. : List LP (produk milik satu toko) dan tree root terdefinisi (boleh kosong),
       idToko, namaToko, dan X berisi data produk yang akan ditambahkan
F.S. : Jika harga > 0 dan stok >= 0, produk X ditambahkan di akhir list LP dan
       data produknya (harga, kode, idToko, namaToko, alamat produk) dimasukkan
       ke tree BST (root), lalu ditampilkan pesan berhasil. Jika tidak valid,
       LP dan root tidak berubah dan ditampilkan pesan kesalahan
*/
void tambahProdukKeToko(listProduk &LP, string idToko, string namaToko, infotypeProduk X, BinTree &root) {
    if (X.harga <= 0 || X.stok < 0) {
        cout << "Harga harus lebih dari 0 dan stok tidak boleh negatif" << endl;
    } else {
        adrProduk P = createElmProduk(X);
        infotype x;
        insertLastProduk(LP, P);
        x.harga = P->info.harga;
        x.kode = P->info.kode;
        x.idToko = idToko;
        x.namaToko = namaToko;
        x.produk = P;
        insertNode(root, createNode(x));
        cout << "Produk berhasil ditambahkan" << endl;
    }
}

/*
I.S. : List LP (produk milik toko namaToko) dan tree root terdefinisi (boleh kosong)
F.S. : Seluruh produk di LP yang stoknya 0 dihapus dari tree BST (root) dan
       dilepas dari list LP, dengan menampilkan kode dan nama tiap produk yang
       dihapus. Ditampilkan juga jumlah produk yang dihapus dari toko namaToko
*/
void hapusProdukStokNol(listProduk &LP, string namaToko, BinTree &root) {
    adrProduk P = LP.first;
    int n = 0;
    while (P != nullptr) {
        adrProduk Q = P->next;
        if (P->info.stok == 0) {
            cout << "Menghapus " << P->info.kode << " - " << P->info.nama << endl;
            deleteNode(root, P->info.harga, P->info.kode);
            lepasProduk(LP, P);
            P = nullptr;
            n = n + 1;
        }
        P = Q;
    }
    cout << n << " produk stok 0 dihapus dari toko " << namaToko << ", BST ikut diperbarui" << endl;
}
