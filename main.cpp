#include "Toko.h"
#include "produk.h"
#include "bst.h"
#include "dummy.h"

int main() {
    listToko L;
    BinTree root;
    createListToko(L);
    createTree(root);

    isiDataDummy(L, root);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << endl;
        cout << "===== MENU MARKETPLACE =====" << endl;
        cout << "1. Tambah toko" << endl;
        cout << "2. Ubah data toko" << endl;
        cout << "3. Hapus toko beserta produknya" << endl;
        cout << "4. Tampilkan semua toko" << endl;
        cout << "5. Tampilkan satu toko dan jumlah produknya" << endl;
        cout << "6. Tambah produk ke toko" << endl;
        cout << "7. Ubah data produk" << endl;
        cout << "8. Hapus produk dari toko" << endl;
        cout << "9. Cari produk berdasarkan nama" << endl;
        cout << "10. Tampilkan semua produk (urut harga)" << endl;
        cout << "11. Cari produk dalam rentang harga" << endl;
        cout << "12. Produk termurah dan termahal" << endl;
        cout << "13. Toko dengan total nilai stok tertinggi" << endl;
        cout << "14. Hapus produk stok 0 dari toko" << endl;
        cout << "15. Rekomendasi produk sekategori harga terdekat" << endl;
        cout << "16. Statistik rata-rata harga per kategori" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            infotypeToko t;
            cout << "ID toko : ";
            cin >> t.idToko;
            if (findToko(L, t.idToko) != nullptr) {
                cout << "ID toko sudah terdaftar, data ditolak" << endl;
            } else {
                cout << "Nama : ";
                cin >> t.nama;
                cout << "Kota : ";
                cin >> t.kota;
                cout << "Rating (0-5) : ";
                cin >> t.rating;
                tambahToko(L, t);
            }
        } else if (pilihan == 2) {
            infotypeToko t;
            string id;
            cout << "ID toko : ";
            cin >> id;
            if (findToko(L, id) == nullptr) {
                cout << "Toko tidak ditemukan" << endl;
            } else {
                cout << "Nama baru : ";
                cin >> t.nama;
                cout << "Kota baru : ";
                cin >> t.kota;
                cout << "Rating baru (0-5) : ";
                cin >> t.rating;
                ubahToko(L, id, t);

                adrToko T = findToko(L, id);
                adrProduk P = T->lProduk.first;
                while (P != nullptr) {
                    infotype x;
                    deleteNode(root, P->info.harga, P->info.kode);
                    x.harga = P->info.harga;
                    x.kode = P->info.kode;
                    x.idToko = T->info.idToko;
                    x.namaToko = T->info.nama;
                    x.produk = P;
                    insertNode(root, createNode(x));
                    P = P->next;
                }
            }
        } else if (pilihan == 3) {
            string id;
            cout << "ID toko : ";
            cin >> id;
            adrToko T = findToko(L, id);
            if (T == nullptr) {
                cout << "Toko tidak ditemukan" << endl;
            } else {
                int n = 0;
                while (!isEmptyProduk(T->lProduk)) {
                    adrProduk P;
                    deleteNode(root, T->lProduk.first->info.harga, T->lProduk.first->info.kode);
                    deleteFirstProduk(T->lProduk, P);
                    P = nullptr;
                    n = n + 1;
                }
                lepasToko(L, T);
                cout << "Toko " << T->info.nama << " dan " << n << " produknya berhasil dihapus" << endl;
                T = nullptr;
            }
        } else if (pilihan == 4) {
            tampilSemuaToko(L);
        } else if (pilihan == 5) {
            string id;
            cout << "ID toko : ";
            cin >> id;
            adrToko T = findToko(L, id);
            if (T == nullptr) {
                cout << "Toko tidak ditemukan" << endl;
            } else {
                cout << "DATA PRODUK TOKO (" << T->info.idToko << ")" << endl;
                cout << "Nama: " << T->info.nama << " | Kota: " << T->info.kota << " | Rating: " << T->info.rating << endl;
                cout << "ID Toko | Nama Toko | Kode Produk | Nama Produk | Kategori | Stok | Harga" << endl;
                cout << "-------------------------------------------------------------------------" << endl;
                adrProduk P = T->lProduk.first;
                while (P != nullptr) {
                    printInfo(searchNode(root, P->info.harga, P->info.kode)->info);
                    P = P->next;
                }
                cout << "-------------------------------------------------------------------------" << endl;
                cout << "Jumlah produk: " << nbProduk(T->lProduk) << endl;
            }
        } else if (pilihan == 6) {
            string id;
            cout << "ID toko : ";
            cin >> id;
            adrToko T = findToko(L, id);
            if (T == nullptr) {
                cout << "Toko tidak ditemukan" << endl;
            } else {
                infotypeProduk p;
                adrToko pemilik;
                cout << "Kode produk : ";
                cin >> p.kode;
                if (findProdukMarketplace(L, p.kode, pemilik) != nullptr) {
                    cout << "Kode produk sudah terdaftar, data ditolak" << endl;
                } else {
                    cout << "Nama : ";
                    cin >> p.nama;
                    cout << "Kategori : ";
                    cin >> p.kategori;
                    cout << "Stok : ";
                    cin >> p.stok;
                    cout << "Harga : ";
                    cin >> p.harga;
                    tambahProdukKeToko(T->lProduk, T->info.idToko, T->info.nama, p, root);
                }
            }
        } else if (pilihan == 7) {
            string kode;
            adrToko T;
            cout << "Kode produk : ";
            cin >> kode;
            adrProduk P = findProdukMarketplace(L, kode, T);
            if (P == nullptr) {
                cout << "Produk tidak ditemukan" << endl;
            } else {
                infotypeProduk p;
                cout << "Nama baru : ";
                cin >> p.nama;
                cout << "Kategori baru : ";
                cin >> p.kategori;
                cout << "Stok baru : ";
                cin >> p.stok;
                cout << "Harga baru : ";
                cin >> p.harga;
                if (p.harga <= 0 || p.stok < 0) {
                    cout << "Harga harus lebih dari 0 dan stok tidak boleh negatif" << endl;
                } else {
                    infotype x;

                    deleteNode(root, P->info.harga, P->info.kode);  // 1. node harga lama dicabut
                    ubahProduk(P, p);                                // 2. data produk diubah
                    x.harga = P->info.harga;
                    x.kode = P->info.kode;
                    x.idToko = T->info.idToko;
                    x.namaToko = T->info.nama;
                    x.produk = P;
                    insertNode(root, createNode(x));                 // 3. node harga baru dipasang
                    cout << "Data produk berhasil diubah" << endl;
                }
            }
        } else if (pilihan == 8) {
            string id;
            cout << "ID toko : ";
            cin >> id;
            adrToko T = findToko(L, id);
            if (T == nullptr) {
                cout << "Toko tidak ditemukan" << endl;
            } else {
                string kode;
                cout << "Kode produk : ";
                cin >> kode;
                adrProduk P = findProduk(T->lProduk, kode);
                if (P == nullptr) {
                    cout << "Produk tidak ditemukan di toko " << T->info.nama << endl;
                } else {
                    deleteNode(root, P->info.harga, P->info.kode);      // 1. hapus dari BST
                    lepasProduk(T->lProduk, P);                          // 2. hapus dari list produk toko
                    cout << "Produk " << P->info.nama << " berhasil dihapus dari toko " << T->info.nama << endl;
                    P = nullptr;
                }
            }
        } else if (pilihan == 9) {
            string nama;
            cout << "Nama produk : ";
            cin >> nama;
            int n = 0;
            adrToko T = L.first;
            while (T != nullptr) {
                adrProduk P = T->lProduk.first;
                while (P != nullptr) {
                    if (P->info.nama == nama) {
                        if (n == 0) {
                            cout << "ID Toko | Nama Toko | Kode Produk | Nama Produk | Kategori | Stok | Harga" << endl;
                            cout << "-------------------------------------------------------------------------" << endl;
                        }
                        printInfo(searchNode(root, P->info.harga, P->info.kode)->info);
                        n = n + 1;
                    }
                    P = P->next;
                }
                T = T->next;
            }
            if (n == 0) {
                cout << "Produk dengan nama " << nama << " tidak ditemukan" << endl;
            } else {
                cout << "-------------------------------------------------------------------------" << endl;
                cout << "Ditemukan " << n << " produk" << endl;
            }
        } else if (pilihan == 10) {
            if (isEmpty(root)) {
                cout << "Tree masih kosong" << endl;
            } else {
                cout << "SEMUA PRODUK (urut harga, inorder BST)" << endl;
                cout << "ID Toko | Nama Toko | Kode Produk | Nama Produk | Kategori | Stok | Harga" << endl;
                cout << "-------------------------------------------------------------------------" << endl;
                showAllInOrder(root);
                cout << "-------------------------------------------------------------------------" << endl;
                cout << "Banyak toko: " << nbToko(L) << " | Banyak produk: " << countNodes(root) << endl;
            }
        } else if (pilihan == 11) {
            int hMin;
            int hMax;
            cout << "Harga minimum : ";
            cin >> hMin;
            cout << "Harga maksimum : ";
            cin >> hMax;
            tampilProdukRentangHarga(root, hMin, hMax);
        } else if (pilihan == 12) {
            tampilProdukMinMax(root);
        } else if (pilihan == 13) {
            tampilTokoNilaiStokTertinggi(L);
        } else if (pilihan == 14) {
            string id;
            cout << "ID toko : ";
            cin >> id;
            adrToko T = findToko(L, id);
            if (T == nullptr) {
                cout << "Toko tidak ditemukan" << endl;
            } else {
                hapusProdukStokNol(T->lProduk, T->info.nama, root);
            }
        } else if (pilihan == 15) {
            string kategori;
            int harga;
            cout << "Kategori : ";
            cin >> kategori;
            cout << "Harga yang diinginkan : ";
            cin >> harga;
            rekomendasiProduk(L, kategori, harga);
        } else if (pilihan == 16) {
            statistikKategori(L);
        } else if (pilihan == 0) {
            cout << "Program selesai" << endl;
        } else {
            cout << "Menu tidak tersedia" << endl;
        }
    }

    return 0;
}
