#include "Toko.h"

/*
I.S. : List L terdefinisi (boleh kosong maupun berisi)
F.S. : Mengembalikan true jika list L kosong (first dan last = nullptr), selain itu false
*/
bool isEmptyToko(listToko L) {
    return L.first == nullptr && L.last == nullptr;
}

/*
I.S. : List L terdefinisi (belum diinisialisasi)
F.S. : List L kosong, first dan last bernilai nullptr
*/
void createListToko(listToko &L) {
    L.first = nullptr;
    L.last = nullptr;
}

/*
I.S. : X terdefinisi berisi data toko
F.S. : Mengembalikan alamat elemen toko baru yang berisi info X,
       next dan prev = nullptr, serta list produk (lProduk) kosong
*/
adrToko createElmToko(infotypeToko X) {
    adrToko T = new elmToko;
    T->info = X;
    T->next = nullptr;
    T->prev = nullptr;
    T->lProduk.first = nullptr;
    T->lProduk.last = nullptr;
    return T;
}

/*
I.S. : List L terdefinisi (boleh kosong), T adalah elemen toko hasil alokasi
F.S. : Elemen T menjadi elemen pertama pada list L
*/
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

/*
I.S. : List L terdefinisi (boleh kosong), T adalah elemen toko hasil alokasi
F.S. : Elemen T menjadi elemen terakhir pada list L
*/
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

/*
I.S. : List L terdefinisi, X berisi data toko yang akan ditambahkan
F.S. : Jika ID toko belum dipakai dan rating valid (0 - 5), toko baru ditambahkan
       di akhir list L dan ditampilkan pesan berhasil. Jika ID sudah dipakai atau
       rating tidak valid, list L tidak berubah dan ditampilkan pesan kesalahan
*/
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

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Jika L tidak kosong, elemen pertama dilepas dari list dan alamatnya disimpan
       di T. Jika L kosong, T = nullptr
*/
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

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Jika L tidak kosong, elemen terakhir dilepas dari list dan alamatnya disimpan
       di T. Jika L kosong, T = nullptr
*/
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

/*
I.S. : List L tidak kosong, Prec adalah elemen di dalam L yang memiliki elemen setelahnya
F.S. : Elemen setelah Prec dilepas dari list dan alamatnya disimpan di T,
       next dan prev dari T = nullptr
*/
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

/*
I.S. : List L tidak kosong, T adalah elemen toko yang ada di dalam list L
F.S. : Elemen T dilepas dari list L (di awal, di akhir, atau di tengah list)
       tanpa di-dealokasi
*/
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

/*
I.S. : List L terdefinisi (boleh kosong), idToko terdefinisi
F.S. : Mengembalikan alamat toko dengan ID sama dengan idToko,
       atau nullptr jika tidak ditemukan
*/
adrToko findToko(listToko L, string idToko) {
    adrToko T = L.first;
    while (T != nullptr && T->info.idToko != idToko) {
        T = T->next;
    }
    return T;
}

/*
I.S. : List L terdefinisi (boleh kosong), kode produk terdefinisi
F.S. : Mengembalikan alamat produk dengan kode yang dicari dari seluruh toko,
       dan T berisi alamat toko pemilik produk tersebut.
       Jika tidak ditemukan, mengembalikan nullptr dan T = nullptr
*/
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

/*
I.S. : T adalah alamat elemen toko yang valid (tidak nullptr)
F.S. : Data toko (ID, nama, kota, rating) ditampilkan ke layar
*/
void printToko(adrToko T) {
    cout << "[" << T->info.idToko << "] " << T->info.nama << " | kota: " << T->info.kota << " | rating: " << T->info.rating << endl;
}

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Jika L tidak kosong, seluruh toko ditampilkan (ID, nama, kota, rating,
       dan jumlah produk) beserta jumlah toko. Jika L kosong, ditampilkan
       pesan "Belum ada toko"
*/
void tampilSemuaToko(listToko L) {
    if (isEmptyToko(L)) {
        cout << "Belum ada toko" << endl;
    } else {
        cout << "DAFTAR TOKO" << endl;
        cout << "ID Toko | Nama Toko | Kota | Rating | Jumlah Produk" << endl;
        cout << "-----------------------------------------------------" << endl;
        adrToko T = L.first;
        while (T != nullptr) {
            cout << T->info.idToko << " | " << T->info.nama << " | " << T->info.kota << " | " << T->info.rating << " | " << nbProduk(T->lProduk) << endl;
            T = T->next;
        }
        cout << "-----------------------------------------------------" << endl;
        cout << "Jumlah toko: " << nbToko(L) << endl;
    }
}

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Mengembalikan jumlah toko yang ada di dalam list L
*/
int nbToko(listToko L) {
    adrToko T = L.first;
    int n = 0;
    while (T != nullptr) {
        n = n + 1;
        T = T->next;
    }
    return n;
}

/*
I.S. : List L terdefinisi, idToko adalah ID toko yang akan diubah, X berisi data baru
F.S. : Jika toko ditemukan dan rating valid (0 - 5), nama, kota, dan rating toko
       diubah sesuai X. Jika toko tidak ditemukan atau rating tidak valid,
       data tidak berubah dan ditampilkan pesan kesalahan
*/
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

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Mengembalikan alamat toko dengan total nilai stok (harga x stok) tertinggi,
       dan maxNilai berisi nilai tersebut. Jika list kosong, mengembalikan nullptr
       dan maxNilai = 0
*/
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

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Jika L tidak kosong, ditampilkan total nilai stok tiap toko beserta toko
       dengan nilai stok tertinggi. Jika L kosong, ditampilkan pesan "Belum ada toko"
*/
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

/*
I.S. : List L terdefinisi (boleh kosong), kategori dan harga acuan terdefinisi
F.S. : Ditampilkan produk dengan kategori yang sama dan harga paling mendekati
       harga acuan dari seluruh toko. Jika tidak ada produk dengan kategori
       tersebut, ditampilkan pesan bahwa kategori tidak ditemukan
*/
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

/*
I.S. : List L terdefinisi (boleh kosong)
F.S. : Ditampilkan tabel jumlah produk dan rata-rata harga untuk setiap kategori
       (tiap kategori hanya sekali) dari seluruh toko.
       Jika belum ada produk, ditampilkan pesan "Belum ada produk"
*/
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
