#ifndef BST_H
#define BST_H

#include <iostream>
#include "produk.h"
using namespace std;

struct IndeksProduk {
    int harga;
    string kode;
    string idToko;
    string namaToko;
    adrProduk produk;
};

typedef IndeksProduk infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

typedef address BinTree;

void createTree(BinTree &root);
bool isEmpty(BinTree root);
address createNode(infotype x);
void deallocate(address &P);
void insertNode(BinTree &root, address P);
void deleteNode(BinTree &root, int harga, string kode);
address searchNode(BinTree root, int harga, string kode);
address searchMin(BinTree root);
address searchMax(BinTree root);
void printInfo(infotype x);
void showAllInOrder(BinTree root);
int countNodes(BinTree root);
int countRentangHarga(BinTree root, int hMin, int hMax);
void showRentangHarga(BinTree root, int hMin, int hMax);
void tampilProdukRentangHarga(BinTree root, int hMin, int hMax);
void tampilProdukMinMax(BinTree root);

#endif
