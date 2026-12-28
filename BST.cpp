#include <iostream>
#include <string>
#include "BST.h"
#include "relasi.h"

using namespace std;

void createTree(adrNode &root) {
    root = NULL;
}

adrNode createNode(string noRM, string nama, int usia) {
    adrNode p = new Node;
    p->info.noRM = noRM;
    p->info.nama = nama;
    p->info.usia = usia;
    p->left = NULL;
    p->right = NULL;
    return p;
}

void insertNode(adrNode &root, adrNode p) {
    if (root == NULL) {
        root = p;
    } else if (p->info.noRM < root->info.noRM) {
        insertNode(root->left, p);
    } else if (p->info.noRM > root->info.noRM) {
        insertNode(root->right, p);
    }
}

adrNode searchNode(adrNode root, string noRM) {
    if (root == NULL || root->info.noRM == noRM) {
        return root;
    } else if (noRM < root->info.noRM) {
        return searchNode(root->left, noRM);
    } else {
        return searchNode(root->right, noRM);
    }
}

void deleteNode(adrNode &root, string noRM) {
    if (root != NULL) {
        if (noRM < root->info.noRM) {
            deleteNode(root->left, noRM);
        } else if (noRM > root->info.noRM) {
            deleteNode(root->right, noRM);
        } else if (root->left != NULL && root->right != NULL) {
            // dua anak: ganti dengan nilai terkecil di subtree kanan
            root->info = getMinValue(root->right);
            deleteNode(root->right, root->info.noRM);
        } else {
            // nol atau satu anak: anaknya naik menggantikan node
            adrNode hapus = root;
            if (root->left != NULL) {
                root = root->left;
            } else {
                root = root->right;
            }
            delete hapus;
        }
    }
}

void printNode(adrNode p) {
    // I.S. p tidak NULL
    // F.S. data pasien pada node p tampil di layar
    cout << "No RM: " << p->info.noRM
         << " | Nama: " << p->info.nama
         << " | Usia: " << p->info.usia << endl;
}

void printInOrder(adrNode root) {
    if (root != NULL) {
        printInOrder(root->left);
        printNode(root);
        printInOrder(root->right);
    }
}

void printPreOrder(adrNode root) {
    if (root != NULL) {
        printNode(root);
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(adrNode root) {
    if (root != NULL) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        printNode(root);
    }
}

Pasien getMinValue(adrNode root) {
    Pasien hasil;
    hasil.noRM = "";
    hasil.nama = "";
    hasil.usia = 0;
    if (root != NULL) {
        while (root->left != NULL) {
            root = root->left;
        }
        hasil = root->info;
    }
    return hasil;
}

Pasien getMaxValue(adrNode root) {
    Pasien hasil;
    hasil.noRM = "";
    hasil.nama = "";
    hasil.usia = 0;
    if (root != NULL) {
        while (root->right != NULL) {
            root = root->right;
        }
        hasil = root->info;
    }
    return hasil;
}

int getHeight(adrNode root) {
    if (root == NULL) {
        return 0;
    } else {
        int kiri = getHeight(root->left);
        int kanan = getHeight(root->right);
        if (kiri > kanan) {
            return kiri + 1;
        } else {
            return kanan + 1;
        }
    }
}

int countNode(adrNode root) {
    if (root == NULL) {
        return 0;
    } else {
        return 1 + countNode(root->left) + countNode(root->right);
    }
}

void printRiwayatPasien(adrNode root, ListKonsultasi LK, string noRM) {
    adrNode p = searchNode(root, noRM);
    if (p == NULL) {
        cout << "Pasien tidak ditemukan" << endl;
    } else {
        printNode(p);
        bool ada = false;
        adrKonsultasi r = LK.first;
        while (r != NULL) {
            if (r->pasien->info.noRM == noRM) {
                cout << "  - " << r->info.tanggal
                     << " | " << r->dokter->info.nama
                     << " (" << r->dokter->info.spesialisasi << ")"
                     << " | " << r->info.keluhan
                     << " | Rp" << r->info.biaya << endl;
                ada = true;
            }
            r = r->next;
        }
        if (!ada) {
            cout << "  (belum ada konsultasi)" << endl;
        }
    }
}
