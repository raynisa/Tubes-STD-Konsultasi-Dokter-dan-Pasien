#ifndef RELASI_H_INCLUDED
#define RELASI_H_INCLUDED
#include <iostream>
#include "parent.h"
#include "child.h"
#include "BST.h"

using namespace std;

typedef struct elemenKonsultasi *adrKonsultasi;

struct Konsultasi {
    string tanggal;
    string keluhan;
    int biaya;
};

struct elemenKonsultasi {
    Konsultasi info;
    adrDokter dokter;
    adrPasien pasien;
    adrKonsultasi next;
    adrKonsultasi prev;
};

struct ListKonsultasi {
    adrKonsultasi first;
    adrKonsultasi last;
};

void createListKonsultasi(ListKonsultasi &LK);
/*  I.S. -
    F.S. Terbentuk list konsultasi LK dengan first dan last dari LK bernilai nullptr. */

adrKonsultasi createElemenKonsultasi(adrDokter p, adrPasien q, Konsultasi data);
/*  I.S. Terdefinisi elemen dokter p dan elemen pasien q, serta data konsultasi.
    F.S. Mengembalikan elemen Konsultasi baru dengan info data, dokter, dan pasien dimasukkan, serta prev dan next bernilai nullptr. */


void insertLastKonsultasi(ListKonsultasi &LK, adrKonsultasi p);
/*  I.S. Terdefinisi list konsultasi LK yang mungkin kosong dan elemen konsultasi p.
    F.S. Elemen p ditambahkan ke dalam list sebagai elemen terakhir. */

bool isRelasiExist(ListKonsultasi LK, int id, string noRM);
/*  I.S. LK mungkin kosong
    F.S. true jika ada konsultasi antara dokter id dan pasien noRM */

void deleteKonsultasiTertentu(ListKonsultasi &LK, int id, string noRM, string tanggal);
/*  I.S. LK mungkin kosong
    F.S. konsultasi dokter id dengan pasien noRM pada tanggal tersebut terhapus
         jika ada lebih dari satu yang cocok, hanya yang pertama yang dihapus */

void deleteKonsultasiByDokter(ListKonsultasi &LK, int id);
void deleteKonsultasiByPasien(ListKonsultasi &LK, string noRM);
/*  I.S. Terdefinisi list konsultasi LK dan string noRM.
    F.S. Seluruh elemen konsultasi pada LK yang berelasi dengan pasien noRM dihapus dari list. */

bool cekHariPraktik(adrDokter p, string hari);
void daftarKonsultasi(ListKonsultasi &LK, ListDokter LD, ListPasien LP, adrNode root, int id, string noRM, string hari, Konsultasi data);
/*  I.S. Terdefinisi list konsultasi LK, list dokter LD, list pasien LP, root BST, int id, string noRM dan hari, serta data konsultasi.
    F.S. Jika valid dan belum ada relasi yang sama, elemen konsultasi baru masuk ke LK, jika tidak valid, menampilkan pesan gagal. */

#endif // RELASI_H_INCLUDED
