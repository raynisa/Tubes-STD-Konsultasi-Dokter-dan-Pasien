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
/*  I.S. -
    F.S. Terbentuk tree kosong dengan root bernilai nullptr. */

adrNode createNode(string noRM, string nama, int usia);
/*  I.S. Terdefinisi string noRM dan nama, serta int usia.
    F.S. Mengembalikan node baru dengan info noRM, nama, dan usia dimasukkan, serta left dan right bernilai nullptr. */

void insertNode(adrNode &root, adrNode p);
/*  I.S. Terdefinisi root BST yang mungkin kosong dan node p.
    F.S. Node p ditambahkan ke dalam tree terurut berdasarkan noRM. Jika noRM sudah ada, tree tidak berubah. */

adrNode searchNode(adrNode root, string noRM);
/*  I.S. Terdefinisi root BST yang mungkin kosong dan string noRM.
    F.S. Mengembalikan alamat node dengan noRM yang sesuai, atau nullptr apabila tidak ditemukan. */

void deleteNode(adrNode &root, string noRM);
/*  I.S. Terdefinisi root BST yang mungkin kosong dan string noRM.
    F.S. Jika node dengan noRM ditemukan, node tersebut dihapus dan tree tetap terurut. Jika tidak, tree tidak berubah. */

void printInOrder(adrNode root);
/*  I.S. Terdefinisi root BST yang mungkin kosong.
    F.S. Menampilkan data pasien dengan urutan kiri, akar, kanan (noRM menaik). */

void printPreOrder(adrNode root);
/*  I.S. Terdefinisi root BST yang mungkin kosong.
    F.S. Menampilkan data pasien dengan urutan akar, kiri, kanan. */

void printPostOrder(adrNode root);
/*  I.S. Terdefinisi root BST yang mungkin kosong.
    F.S. Menampilkan data pasien dengan urutan kiri, kanan, akar. */

Pasien getMinValue(adrNode root);
/*  I.S. Terdefinisi root BST yang mungkin kosong.
    F.S. Mengembalikan data pasien dengan noRM terkecil. Jika tree kosong, noRM dan nama berisi "" serta usia bernilai 0. */

Pasien getMaxValue(adrNode root);
/*  I.S. Terdefinisi root BST yang mungkin kosong.
    F.S. Mengembalikan data pasien dengan noRM terbesar. Jika tree kosong, noRM dan nama berisi "" serta usia bernilai 0. */

int getHeight(adrNode root);
/*  I.S. Terdefinisi root BST yang mungkin kosong.
    F.S. Mengembalikan jumlah level tree (tree kosong bernilai 0, hanya akar bernilai 1). */

int countNode(adrNode root);
/*  I.S. Terdefinisi root BST yang mungkin kosong.
    F.S. Mengembalikan total node pada tree. */

void printRiwayatPasien(adrNode root, ListKonsultasi LK, string noRM);
/*  I.S. Terdefinisi root BST dan list konsultasi LK yang mungkin kosong, serta string noRM.
    F.S. Menampilkan data pasien noRM beserta seluruh riwayat konsultasinya. */

#endif // BST_H_INCLUDED
