#include "produk.h"
#include "bst.h"

bool isEmptyProduk(listProduk LP) {
    return LP.first == nullptr && LP.last == nullptr;
}

void createListProduk(listProduk &LP) {
    LP.first = nullptr;
    LP.last = nullptr;
}

adrProduk createElmProduk(infotypeProduk X) {
    adrProduk P = new elmProduk;
    P->info = X;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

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

adrProduk findProduk(listProduk LP, string kode) {
    adrProduk P = LP.first;
    while (P != nullptr && P->info.kode != kode) {
        P = P->next;
    }
    return P;
}

int nbProduk(listProduk LP) {
    adrProduk P = LP.first;
    int n = 0;
    while (P != nullptr) {
        n = n + 1;
        P = P->next;
    }
    return n;
}

void ubahProduk(adrProduk P, infotypeProduk X) {
    P->info.nama = X.nama;
    P->info.kategori = X.kategori;
    P->info.harga = X.harga;
    P->info.stok = X.stok;
}

int totalNilaiStok(listProduk LP) {
    adrProduk P = LP.first;
    int total = 0;
    while (P != nullptr) {
        total = total + P->info.harga * P->info.stok;
        P = P->next;
    }
    return total;
}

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
