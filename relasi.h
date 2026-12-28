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
/*  I.S. Terdefinisi list konsultasi LK yang mungkin kosong, int id, dan string noRM.
    F.S. Mengembalikan true jika ada konsultasi antara dokter id dan pasien noRM, atau false jika tidak ada. */

void deleteKonsultasiTertentu(ListKonsultasi &LK, int id, string noRM, string tanggal);
/*  I.S. Terdefinisi list konsultasi LK yang mungkin kosong, int id, serta string noRM dan tanggal.
    F.S. Konsultasi dokter id dengan pasien noRM pada tanggal tersebut dihapus dari list. Jika ada lebih dari satu yang cocok, hanya yang pertama dihapus. */

void deleteKonsultasiByDokter(ListKonsultasi &LK, int id);
/*  I.S. Terdefinisi list konsultasi LK yang mungkin kosong dan int id.
    F.S. Seluruh elemen konsultasi pada LK yang berelasi dengan dokter id dihapus dari list. */

void deleteKonsultasiByPasien(ListKonsultasi &LK, string noRM);
/*  I.S. Terdefinisi list konsultasi LK yang mungkin kosong dan string noRM.
    F.S. Seluruh elemen konsultasi pada LK yang berelasi dengan pasien noRM dihapus dari list. */

bool cekHariPraktik(adrDokter p, string hari);
/*  I.S. Terdefinisi elemen dokter p dan string hari.
    F.S. Mengembalikan true jika hari termasuk hari praktik dokter p, atau false jika tidak. */

void daftarKonsultasi(ListKonsultasi &LK, ListDokter LD, ListPasien LP, adrNode root, int id, string noRM, string hari, Konsultasi data);
/*  I.S. Terdefinisi list konsultasi LK, list dokter LD, list pasien LP, root BST, int id, string noRM dan hari, serta data konsultasi.
    F.S. Jika data valid dan belum ada relasi yang sama, elemen konsultasi baru masuk ke LK. Jika tidak valid, menampilkan pesan gagal. */

#endif // RELASI_H_INCLUDED
