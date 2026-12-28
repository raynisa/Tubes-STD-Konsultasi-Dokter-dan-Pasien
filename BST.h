#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED
#include <iostream>
#include "child.h"

using namespace std;

typedef struct Node *adrNode;
struct ListKonsultasi;

struct Node {
    Pasien info;
    adrNode left;
    adrNode right;
};

void createTree(adrNode &root);
/*  I.S. root sembarang
    F.S. root tree kosong */

adrNode createNode(string noRM, string nama, int usia);
/*  I.S. data pasien terdefinisi
    F.S. mengembalikan alamat node baru */

void insertNode(adrNode &root, adrNode p);
/*  I.S. root mungkin kosong, p node baru
    F.S. p masuk ke tree terurut berdasarkan noRM
         jika noRM sudah ada, tree tidak berubah */

adrNode searchNode(adrNode root, string noRM);
/*  I.S. root mungkin kosong
    F.S. mengembalikan alamat node dengan noRM yang dicari, atau NULL */

void deleteNode(adrNode &root, string noRM);
/*  I.S. root mungkin kosong
    F.S. node dengan noRM terhapus dan tree tetap terurut
         jika noRM tidak ada, tree tidak berubah */

void printInOrder(adrNode root);
/*  I.S. root mungkin kosong
    F.S. data pasien tampil dengan urutan kiri, akar, kanan (noRM menaik) */

void printPreOrder(adrNode root);
/*  I.S. root mungkin kosong
    F.S. data pasien tampil dengan urutan akar, kiri, kanan */

void printPostOrder(adrNode root);
/*  I.S. root mungkin kosong
    F.S. data pasien tampil dengan urutan kiri, kanan, akar */

Pasien getMinValue(adrNode root);
/*  I.S. root mungkin kosong
    F.S. mengembalikan pasien dengan noRM terkecil
         jika tree kosong, noRM dan nama berisi "" dan usia 0 */

Pasien getMaxValue(adrNode root);
/*  I.S. root mungkin kosong
    F.S. mengembalikan pasien dengan noRM terbesar
         jika tree kosong, noRM dan nama berisi "" dan usia 0 */

int getHeight(adrNode root);
/*  I.S. root mungkin kosong
    F.S. mengembalikan jumlah level tree (tree kosong = 0, hanya akar = 1) */

int countNode(adrNode root);
/*  I.S. root mungkin kosong
    F.S. mengembalikan jumlah node pada tree */

void printRiwayatPasien(adrNode root, ListKonsultasi LK, string noRM);
/*  I.S. root dan LK mungkin kosong
    F.S. data pasien noRM beserta seluruh riwayat konsultasinya tampil */

#endif // BST_H_INCLUDED
