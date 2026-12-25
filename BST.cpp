#include <iostream>
#include <string>
#include "BST.h"
#include "relasi.h"

using namespace std;

void createTree(adrNode &root) {
    // I.S. root sembarang
    // F.S. root tree kosong
    root = NULL;
}

adrNode createNode(string noRM, string nama, int usia) {
    // I.S. data pasien terdefinisi
    // F.S. mengembalikan alamat node baru
    adrNode p = new Node;
    p->info.noRM = noRM;
    p->info.nama = nama;
    p->info.usia = usia;
    p->left = NULL;
    p->right = NULL;
    return p;
}

void insertNode(adrNode &root, adrNode p) {
    // I.S. root mungkin kosong, p node baru
    // F.S. p masuk ke tree terurut berdasarkan noRM
    //      jika noRM sudah ada, tree tidak berubah
    if (root == NULL) {
        root = p;
    } else if (p->info.noRM < root->info.noRM) {
        insertNode(root->left, p);
    } else if (p->info.noRM > root->info.noRM) {
        insertNode(root->right, p);
    }
}

adrNode searchNode(adrNode root, string noRM) {
    // I.S. root mungkin kosong
    // F.S. mengembalikan alamat node dengan noRM yang dicari, atau NULL
    if (root == NULL || root->info.noRM == noRM) {
        return root;
    } else if (noRM < root->info.noRM) {
        return searchNode(root->left, noRM);
    } else {
        return searchNode(root->right, noRM);
    }
}

void deleteNode(adrNode &root, string noRM) {
    // I.S. root mungkin kosong
    // F.S. node dengan noRM terhapus dan tree tetap terurut
    //      jika noRM tidak ada, tree tidak berubah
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
    // I.S. root mungkin kosong
    // F.S. data pasien tampil dengan urutan kiri, akar, kanan (noRM menaik)
    if (root != NULL) {
        printInOrder(root->left);
        printNode(root);
        printInOrder(root->right);
    }
}

void printPreOrder(adrNode root) {
    // I.S. root mungkin kosong
    // F.S. data pasien tampil dengan urutan akar, kiri, kanan
    if (root != NULL) {
        printNode(root);
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(adrNode root) {
    // I.S. root mungkin kosong
    // F.S. data pasien tampil dengan urutan kiri, kanan, akar
    if (root != NULL) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        printNode(root);
    }
}

Pasien getMinValue(adrNode root) {
    // I.S. root mungkin kosong
    // F.S. mengembalikan pasien dengan noRM terkecil
    //      jika tree kosong, noRM dan nama berisi "" dan usia 0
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
    // I.S. root mungkin kosong
    // F.S. mengembalikan pasien dengan noRM terbesar
    //      jika tree kosong, noRM dan nama berisi "" dan usia 0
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
    // I.S. root mungkin kosong
    // F.S. mengembalikan jumlah level tree (tree kosong = 0, hanya akar = 1)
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
    // I.S. root mungkin kosong
    // F.S. mengembalikan jumlah node pada tree
    if (root == NULL) {
        return 0;
    } else {
        return 1 + countNode(root->left) + countNode(root->right);
    }
}

void printRiwayatPasien(adrNode root, ListKonsultasi LK, string noRM) {
    // I.S. root dan LK mungkin kosong
    // F.S. data pasien noRM beserta seluruh riwayat konsultasinya tampil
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
