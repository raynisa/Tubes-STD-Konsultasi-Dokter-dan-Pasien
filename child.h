#ifndef CHILD_H_INCLUDED
#define CHILD_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct elemenPasien *adrPasien;
typedef struct Node *adrNode;
struct ListKonsultasi;

struct Pasien {
    string noRM;
    string nama;
    int usia;
};

struct elemenPasien {
    Pasien info;
    adrPasien next;
    adrPasien prev;
};

struct ListPasien {
    adrPasien first;
    adrPasien last;
};

void createListPasien(ListPasien &LP);
/*  I.s. -
    F.S. Terbentuk list pasien LP dengan first dan last dari LP bernilai nullptr. */

adrPasien createElemenPasien(string noRM, string nama, int usia);
/*  I.S. Terdefinisi string noRM dan nama, serta int usia.
    F.S. Mengembalikan elemen Pasien baru dengan info noRM, nama, dan usia dimasukkan, serta prev dan next bernilai nullptr. */

void insertLastPasien(ListPasien &LP, adrPasien p);
/*  I.S. Terdefinisi list pasien LP yang mungkin kosong dan elemen pasien p.
    F.S. Elemen p ditambahkan ke dalam list sebagai elemen terakhir. */

void deletePasien(ListPasien &LP, ListKonsultasi &LK, adrNode &root, string noRM);
/*  I.S. Terdefinisi list pasien LP, list konsultasi LK, root BST, dan string noRM.
    F.S. Jika pasien ditemukan, elemen pasien beserta relasi di LK dan node di BST dihapus. */

adrPasien searchPasien(ListPasien LP, string noRM);
/*  I.S. Terdefinisi list pasien LP yang mungkin kosong dan string noRM
    F.S. Mengembalikan alamat elemenPasien dengan noRM yang sesuai, atau nullptr apabila tidak ditemukan.*/

void displayListPasien(ListPasien LP);
/*  I.S. Terdefinisi list pasien LP yang mungkin kosong.
    F.S. Menampilkan seluruh data pasien dalam list */

void displayPasienWithDokter(ListPasien LP, ListKonsultasi LK);
/*  I.S. Terdefinisi list pasien LP dan list konsultasi LK yang mungkin kosong.
    F.S. Menampilkan seluruh data pasien beserta jumlah dan riwayat konsultasinya. */

int countPasien(ListPasien LP);
/*  I.S. Terdefinisi list pasien LP yang mungkin kosong.
    F.S. Mengembalikan total elemen pasien pada list. */

int countDokterPasien(ListKonsultasi LK, string noRM);
/*  I.S. Terdefinisi list konsultasi LK yang mungkin kosong dan string noRM.
    F.S. Mengembalikan total konsultasi pada list yang berelasi dengan pasien noRM. */


#endif // CHILD_H_INCLUDED
