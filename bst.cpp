#include "bst.h"

/*
I.S. : root terdefinisi (belum diinisialisasi)
F.S. : Tree kosong, root bernilai nullptr
*/
void createTree(BinTree &root) {
    root = nullptr;
}

/*
I.S. : root terdefinisi (boleh kosong maupun berisi)
F.S. : Mengembalikan true jika tree kosong (root = nullptr), selain itu false
*/
bool isEmpty(BinTree root) {
    return root == nullptr;
}

/*
I.S. : x terdefinisi berisi data produk
F.S. : Mengembalikan alamat node baru yang berisi info x,
       left dan right = nullptr
*/
address createNode(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

/*
I.S. : P terdefinisi (alamat node)
F.S. : P bernilai nullptr
*/
void deallocate(address &P) {
    P = nullptr;
}

/*
I.S. : root terdefinisi (boleh kosong), P adalah node hasil alokasi
F.S. : Node P dimasukkan ke tree sesuai urutan BST (berdasarkan harga, jika harga
       sama dibandingkan berdasarkan kode). Jika harga dan kode sudah ada di tree,
       tree tidak berubah
*/
void insertNode(BinTree &root, address P) {
    if (root == nullptr) {
        root = P;
    } else if (P->info.harga < root->info.harga ||
               (P->info.harga == root->info.harga && P->info.kode < root->info.kode)) {
        insertNode(root->left, P);
    } else if (P->info.harga > root->info.harga ||
               (P->info.harga == root->info.harga && P->info.kode > root->info.kode)) {
        insertNode(root->right, P);
    }
}

/*
I.S. : root terdefinisi (boleh kosong), harga dan kode adalah kunci node yang akan dihapus
F.S. : Jika node dengan harga dan kode tersebut ditemukan, node dihapus dari tree
       dan struktur BST tetap terjaga (kasus tanpa anak, satu anak, atau dua anak
       dengan pengganti node terkecil di subtree kanan). Jika tidak ditemukan,
       tree tidak berubah
*/
void deleteNode(BinTree &root, int harga, string kode) {
    if (root != nullptr) {
        if (harga < root->info.harga ||
            (harga == root->info.harga && kode < root->info.kode)) {
            deleteNode(root->left, harga, kode);
        } else if (harga > root->info.harga ||
                   (harga == root->info.harga && kode > root->info.kode)) {
            deleteNode(root->right, harga, kode);
        } else if (root->left == nullptr && root->right == nullptr) {
            deallocate(root);
        } else if (root->left == nullptr) {
            address temp = root;
            root = root->right;
            deallocate(temp);
        } else if (root->right == nullptr) {
            address temp = root;
            root = root->left;
            deallocate(temp);
        } else {
            address temp = searchMin(root->right);
            root->info = temp->info;
            deleteNode(root->right, temp->info.harga, temp->info.kode);
        }
    }
}

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Mengembalikan alamat node dengan harga terkecil (paling kiri),
       atau nullptr jika tree kosong
*/
address searchMin(BinTree root) {
    address P = root;
    if (P != nullptr) {
        while (P->left != nullptr) {
            P = P->left;
        }
    }
    return P;
}

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Mengembalikan alamat node dengan harga terbesar (paling kanan),
       atau nullptr jika tree kosong
*/
address searchMax(BinTree root) {
    address P = root;
    if (P != nullptr) {
        while (P->right != nullptr) {
            P = P->right;
        }
    }
    return P;
}

/*
I.S. : root terdefinisi (boleh kosong), harga dan kode adalah kunci yang dicari
F.S. : Mengembalikan alamat node dengan harga dan kode yang sama,
       atau nullptr jika tidak ditemukan
*/
address searchNode(BinTree root, int harga, string kode) {
    address hasil = nullptr;
    if (root != nullptr) {
        if (harga == root->info.harga && kode == root->info.kode) {
            hasil = root;
        } else if (harga < root->info.harga ||
                   (harga == root->info.harga && kode < root->info.kode)) {
            hasil = searchNode(root->left, harga, kode);
        } else {
            hasil = searchNode(root->right, harga, kode);
        }
    }
    return hasil;
}

/*
I.S. : x terdefinisi berisi data produk
F.S. : Data x (ID toko, nama toko, kode, nama produk, kategori, stok, harga)
       ditampilkan ke layar dalam satu baris
*/
void printInfo(infotype x) {
    cout << x.idToko << " | " << x.namaToko << " | " << x.kode << " | " << x.produk->info.nama << " | " << x.produk->info.kategori << " | " << x.produk->info.stok << " | " << x.harga << endl;
}

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Seluruh node ditampilkan secara in-order (harga dari terkecil ke terbesar).
       Jika tree kosong, tidak ada yang ditampilkan
*/
void showAllInOrder(BinTree root) {
    if (root != nullptr) {
        showAllInOrder(root->left);
        printInfo(root->info);
        showAllInOrder(root->right);
    }
}

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Mengembalikan jumlah node yang ada di dalam tree
*/
int countNodes(BinTree root) {
    int hasil = 0;
    if (root != nullptr) {
        hasil = 1 + countNodes(root->left) + countNodes(root->right);
    }
    return hasil;
}

/*
I.S. : root terdefinisi (boleh kosong), hMin dan hMax adalah batas rentang harga
F.S. : Mengembalikan jumlah node dengan harga antara hMin dan hMax (inklusif)
*/
int countRentangHarga(BinTree root, int hMin, int hMax) {
    int hasil = 0;
    if (root != nullptr) {
        if (root->info.harga >= hMin) {
            hasil = hasil + countRentangHarga(root->left, hMin, hMax);
        }
        if (root->info.harga >= hMin && root->info.harga <= hMax) {
            hasil = hasil + 1;
        }
        if (root->info.harga <= hMax) {
            hasil = hasil + countRentangHarga(root->right, hMin, hMax);
        }
    }
    return hasil;
}

/*
I.S. : root terdefinisi (boleh kosong), hMin dan hMax adalah batas rentang harga
F.S. : Node dengan harga antara hMin dan hMax (inklusif) ditampilkan secara
       in-order (terurut dari harga terkecil)
*/
void showRentangHarga(BinTree root, int hMin, int hMax) {
    if (root != nullptr) {
        if (root->info.harga >= hMin) {
            showRentangHarga(root->left, hMin, hMax);
        }
        if (root->info.harga >= hMin && root->info.harga <= hMax) {
            printInfo(root->info);
        }
        if (root->info.harga <= hMax) {
            showRentangHarga(root->right, hMin, hMax);
        }
    }
}

/*
I.S. : root terdefinisi (boleh kosong), hMin dan hMax adalah batas rentang harga
F.S. : Jika hMin > hMax, ditampilkan pesan kesalahan. Jika tidak ada produk pada
       rentang tersebut, ditampilkan pesan tidak ada produk. Jika ada, ditampilkan
       tabel produk pada rentang harga beserta jumlah yang ditemukan dari total produk
*/
void tampilProdukRentangHarga(BinTree root, int hMin, int hMax) {
    if (hMin > hMax) {
        cout << "Harga minimum lebih besar dari harga maksimum" << endl;
    } else if (countRentangHarga(root, hMin, hMax) == 0) {
        cout << "Tidak ada produk pada rentang harga ini" << endl;
    } else {
        cout << "PRODUK HARGA Rp" << hMin << " - Rp" << hMax << endl;
        cout << "ID Toko | Nama Toko | Kode Produk | Nama Produk | Kategori | Stok | Harga" << endl;
        cout << "-------------------------------------------------------------------------" << endl;
        showRentangHarga(root, hMin, hMax);
        cout << "-------------------------------------------------------------------------" << endl;
        cout << "Ditemukan " << countRentangHarga(root, hMin, hMax) << " dari " << countNodes(root) << " produk" << endl;
    }
}

/*
I.S. : root terdefinisi (boleh kosong)
F.S. : Jika tree kosong, ditampilkan pesan "Tree masih kosong". Jika tidak,
       ditampilkan semua produk dengan harga termurah dan semua produk
       dengan harga termahal
*/
void tampilProdukMinMax(BinTree root) {
    if (isEmpty(root)) {
        cout << "Tree masih kosong" << endl;
    } else {
        int hargaMin = searchMin(root)->info.harga;
        int hargaMax = searchMax(root)->info.harga;
        cout << "PRODUK TERMURAH (Rp" << hargaMin << ")" << endl;
        cout << "ID Toko | Nama Toko | Kode Produk | Nama Produk | Kategori | Stok | Harga" << endl;
        cout << "-------------------------------------------------------------------------" << endl;
        showRentangHarga(root, hargaMin, hargaMin);
        cout << "-------------------------------------------------------------------------" << endl;
        cout << endl;
        cout << "PRODUK TERMAHAL (Rp" << hargaMax << ")" << endl;
        cout << "ID Toko | Nama Toko | Kode Produk | Nama Produk | Kategori | Stok | Harga" << endl;
        cout << "-------------------------------------------------------------------------" << endl;
        showRentangHarga(root, hargaMax, hargaMax);
        cout << "-------------------------------------------------------------------------" << endl;
    }
}
