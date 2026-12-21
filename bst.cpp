#include "bst.h"

void createTree(BinTree &root) {
    root = nullptr;
}

bool isEmpty(BinTree root) {
    return root == nullptr;
}

address createNode(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void deallocate(address &P) {
    P = nullptr;
}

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

address searchMin(BinTree root) {
    address P = root;
    if (P != nullptr) {
        while (P->left != nullptr) {
            P = P->left;
        }
    }
    return P;
}

address searchMax(BinTree root) {
    address P = root;
    if (P != nullptr) {
        while (P->right != nullptr) {
            P = P->right;
        }
    }
    return P;
}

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

void printInfo(infotype x) {
    cout << x.idToko << " | " << x.namaToko << " | " << x.kode << " | " << x.produk->info.nama << " | " << x.produk->info.kategori << " | " << x.produk->info.stok << " | " << x.harga << endl;
}

void showAllInOrder(BinTree root) {
    if (root != nullptr) {
        showAllInOrder(root->left);
        printInfo(root->info);
        showAllInOrder(root->right);
    }
}

int countNodes(BinTree root) {
    int hasil = 0;
    if (root != nullptr) {
        hasil = 1 + countNodes(root->left) + countNodes(root->right);
    }
    return hasil;
}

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
