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
adrNode createNode(string noRM, string nama, int usia);
void insertNode(adrNode &root, adrNode p);
adrNode searchNode(adrNode root, string noRM);
void deleteNode(adrNode &root, string noRM);
void printInOrder(adrNode root);
void printPreOrder(adrNode root);
void printPostOrder(adrNode root);
Pasien getMinValue(adrNode root);
Pasien getMaxValue(adrNode root);
int getHeight(adrNode root);
int countNode(adrNode root);
void printRiwayatPasien(adrNode root, ListKonsultasi LK, string noRM);

#endif // BST_H_INCLUDED
