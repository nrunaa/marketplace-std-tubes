#include "Toko.h"

bool isEmptyToko(listToko L) {
    return L.first == nullptr && L.last == nullptr;
}

void createListToko(listToko &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrToko createElmToko(infotypeToko X) {
    adrToko T = new elmToko;
    T->info = X;
    T->next = nullptr;
    T->prev = nullptr;
    T->lProduk.first = nullptr;
    T->lProduk.last = nullptr;
    return T;
}

void insertFirstToko(listToko &L, adrToko T) {
    if (isEmptyToko(L)) {
        L.first = T;
        L.last = T;
    } else {
        T->next = L.first;
        L.first->prev = T;
        L.first = T;
    }
}

void insertLastToko(listToko &L, adrToko T) {
    if (isEmptyToko(L)) {
        L.first = T;
        L.last = T;
    } else {
        T->prev = L.last;
        L.last->next = T;
        L.last = T;
    }
}

void tambahToko(listToko &L, infotypeToko X) {
    if (findToko(L, X.idToko) != nullptr) {
        cout << "ID toko " << X.idToko << " sudah dipakai" << endl;
    } else if (X.rating < 0 || X.rating > 5) {
        cout << "Rating harus di antara 0 - 5" << endl;
    } else {
        adrToko T = createElmToko(X);
        insertLastToko(L, T);
        cout << "Toko " << X.nama << " berhasil ditambahkan" << endl;
    }
}

void deleteFirstToko(listToko &L, adrToko &T) {
    if (isEmptyToko(L)) {
        T = nullptr;
    } else if (L.first == L.last) {
        T = L.first;
        L.first = nullptr;
        L.last = nullptr;
    } else {
        T = L.first;
        L.first = T->next;
        T->next = nullptr;
        L.first->prev = nullptr;
    }
}

void deleteLastToko(listToko &L, adrToko &T) {
    if (isEmptyToko(L)) {
        T = nullptr;
    } else if (L.first == L.last) {
        T = L.first;
        L.first = nullptr;
        L.last = nullptr;
    } else {
        T = L.last;
        L.last = T->prev;
        T->prev = nullptr;
        L.last->next = nullptr;
    }
}

void deleteAfterToko(listToko &L, adrToko Prec, adrToko &T) {
    T = Prec->next;
    Prec->next = T->next;
    if (T->next != nullptr) {
        T->next->prev = Prec;
    } else {
        L.last = Prec;
    }
    T->next = nullptr;
    T->prev = nullptr;
}

void lepasToko(listToko &L, adrToko T) {
    adrToko Q;
    if (T == L.first) {
        deleteFirstToko(L, Q);
    } else if (T == L.last) {
        deleteLastToko(L, Q);
    } else {
        deleteAfterToko(L, T->prev, Q);
    }
}

adrToko findToko(listToko L, string idToko) {
    adrToko T = L.first;
    while (T != nullptr && T->info.idToko != idToko) {
        T = T->next;
    }
    return T;
}

adrProduk findProdukMarketplace(listToko L, string kode, adrToko &T) {
    adrProduk P = nullptr;
    T = L.first;
    while (T != nullptr && P == nullptr) {
        P = findProduk(T->lProduk, kode);
        if (P == nullptr) {
            T = T->next;
        }
    }
    return P;
}

void printToko(adrToko T) {
    cout << "[" << T->info.idToko << "] " << T->info.nama << " | kota: " << T->info.kota << " | rating: " << T->info.rating << endl;
}

int nbToko(listToko L) {
    adrToko T = L.first;
    int n = 0;
    while (T != nullptr) {
        n = n + 1;
        T = T->next;
    }
    return n;
}

void ubahToko(listToko &L, string idToko, infotypeToko X) {
    adrToko T = findToko(L, idToko);
    if (T == nullptr) {
        cout << "Toko " << idToko << " tidak ditemukan" << endl;
    } else if (X.rating < 0 || X.rating > 5) {
        cout << "Rating harus di antara 0 - 5" << endl;
    } else {
        T->info.nama = X.nama;
        T->info.kota = X.kota;
        T->info.rating = X.rating;
        cout << "Data toko " << idToko << " berhasil diubah" << endl;
    }
}

adrToko findTokoStokTertinggi(listToko L, int &maxNilai) {
    adrToko T = L.first;
    adrToko best = nullptr;
    maxNilai = 0;
    while (T != nullptr) {
        int nilai = totalNilaiStok(T->lProduk);
        if (best == nullptr || nilai > maxNilai) {
            best = T;
            maxNilai = nilai;
        }
        T = T->next;
    }
    return best;
}

void tampilTokoNilaiStokTertinggi(listToko L) {
    if (isEmptyToko(L)) {
        cout << "Belum ada toko" << endl;
    } else {
        int maxNilai;
        cout << "Total nilai stok (harga x stok) tiap toko:" << endl;
        adrToko T = L.first;
        while (T != nullptr) {
            cout << "   " << T->info.nama << ": Rp" << totalNilaiStok(T->lProduk) << endl;
            T = T->next;
        }
        T = findTokoStokTertinggi(L, maxNilai);
        cout << "Toko dengan nilai stok tertinggi:" << endl;
        printToko(T);
        cout << "Total nilai stok: Rp" << maxNilai << endl;
    }
}

void rekomendasiProduk(listToko L, string kategori, int harga) {
    adrToko tokoRek = nullptr;
    adrProduk rek = nullptr;
    int selisihMin = 0;
    adrToko T = L.first;
    while (T != nullptr) {
        adrProduk P = T->lProduk.first;
        while (P != nullptr) {
            if (P->info.kategori == kategori) {
                int selisih = P->info.harga - harga;
                if (selisih < 0) {
                    selisih = -selisih;
                }
                if (rek == nullptr || selisih < selisihMin) {
                    rek = P;
                    tokoRek = T;
                    selisihMin = selisih;
                }
            }
            P = P->next;
        }
        T = T->next;
    }
    if (rek == nullptr) {
        cout << "Tidak ada produk dengan kategori " << kategori << endl;
    } else {
        cout << "REKOMENDASI (kategori " << kategori << ", harga terdekat ke Rp" << harga << ", selisih Rp" << selisihMin << ")" << endl;
        cout << "ID Toko | Nama Toko | Kode Produk | Nama Produk | Kategori | Stok | Harga" << endl;
        cout << "-------------------------------------------------------------------------" << endl;
        cout << tokoRek->info.idToko << " | " << tokoRek->info.nama << " | " << rek->info.kode << " | " << rek->info.nama << " | " << rek->info.kategori << " | " << rek->info.stok << " | " << rek->info.harga << endl;
        cout << "-------------------------------------------------------------------------" << endl;
    }
}

void statistikKategori(listToko L) {
    int nKat = 0;
    adrToko T = L.first;
    while (T != nullptr) {
        adrProduk P = T->lProduk.first;
        while (P != nullptr) {
            bool sudahAda = kategoriSudahAda(T->lProduk, P);
            adrToko S = L.first;
            while (S != T) {
                if (jumlahKategori(S->lProduk, P->info.kategori) > 0) {
                    sudahAda = true;
                }
                S = S->next;
            }
            if (!sudahAda) {
                int jumlah = 0;
                int total = 0;
                adrToko R = L.first;
                while (R != nullptr) {
                    jumlah = jumlah + jumlahKategori(R->lProduk, P->info.kategori);
                    total = total + totalHargaKategori(R->lProduk, P->info.kategori);
                    R = R->next;
                }
                if (nKat == 0) {
                    cout << "STATISTIK HARGA PER KATEGORI" << endl;
                    cout << "Kategori | Jumlah Produk | Rata-rata Harga" << endl;
                    cout << "------------------------------------------" << endl;
                }
                cout << P->info.kategori << " | " << jumlah << " | " << total / jumlah << endl;
                nKat = nKat + 1;
            }
            P = P->next;
        }
        T = T->next;
    }
    if (nKat == 0) {
        cout << "Belum ada produk" << endl;
    } else {
        cout << "------------------------------------------" << endl;
    }
}
