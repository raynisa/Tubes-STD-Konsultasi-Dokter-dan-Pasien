#ifndef PARENT_H_INCLUDED
#define PARENT_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct elemenDokter *adrDokter;
struct ListKonsultasi;

struct Dokter {
    int id;
    string nama;
    string spesialisasi;
    string hari_praktik;
};

struct elemenDokter {
    Dokter info;
    adrDokter next;
    adrDokter prev;
};

struct ListDokter {
    adrDokter first;
    adrDokter last;
};


void createListDokter(ListDokter &LD);
/*  I.S. -
    F.S. Terbentuk list dokter LD dengan first dan last dari LD bernilai nullptr. */

adrDokter createElemenDokter(int id, string nama, string spesialisasi, string hari_praktik);
/*  I.S. Terdefinisi int id, serta string nama, spesialisasi, dan hari_praktik.
    F.S. Mengembalikan elemen Dokter baru dengan info id, nama, spesialisasi, dan hari_praktik dimasukkan, serta prev dan next bernilai nullptr. */

void insertFirstDokter(ListDokter &LD, adrDokter p);
/*  I.S. Terdefinisi list dokter LD yang mungkin kosong dan elemen dokter p.
    F.S. Elemen p ditambahkan ke dalam list sebagai elemen pertama. */

adrDokter searchDokter(ListDokter LD, int idDokter);
/*  I.S. Terdefinisi list dokter LD yang mungkin kosong dan int idDokter.
    F.S. Mengembalikan alamat elemenDokter dengan id yang sesuai, atau nullptr apabila tidak ditemukan. */

void deleteDokter(ListDokter &LD, ListKonsultasi &LK, int idDokter);
/*  I.S. Terdefinisi list dokter LD, list konsultasi LK, dan int idDokter.
    F.S. Jika dokter ditemukan, elemen dokter beserta relasinya di LK dihapus. Jika tidak, menampilkan pesan dokter tidak ditemukan. */

void displayListDokter(ListDokter LD);
/*  I.S. Terdefinisi list dokter LD yang mungkin kosong.
    F.S. Menampilkan seluruh data dokter dalam list. */

void displayDokterWithPasien(ListDokter LD, ListKonsultasi LK);
/*  I.S. Terdefinisi list dokter LD dan list konsultasi LK yang mungkin kosong.
    F.S. Menampilkan seluruh data dokter beserta pasien dan riwayat konsultasinya. */

int countDokter(ListDokter LD);
/*  I.S. Terdefinisi list dokter LD yang mungkin kosong.
    F.S. Mengembalikan total elemen dokter pada list. */

int countPasienDokter(ListKonsultasi LK, int idDokter);
/*  I.S. Terdefinisi list konsultasi LK yang mungkin kosong dan int idDokter.
    F.S. Mengembalikan total pasien berbeda yang berelasi dengan dokter idDokter. */

int countKonsultasiDokter(ListKonsultasi LK, int idDokter);
/*  I.S. Terdefinisi list konsultasi LK yang mungkin kosong dan int idDokter.
    F.S. Mengembalikan total konsultasi pada list yang berelasi dengan dokter idDokter. */

void displayTopDokterPerSpesialisasi(ListDokter LD, ListKonsultasi LK);
/*  I.S. Terdefinisi list dokter LD dan list konsultasi LK yang mungkin kosong.
    F.S. Menampilkan dokter dengan konsultasi terbanyak pada tiap spesialisasi. */

void displayPendapatanPerDokter(ListDokter LD, ListKonsultasi LK);
/*  I.S. Terdefinisi list dokter LD dan list konsultasi LK yang mungkin kosong.
    F.S. Menampilkan total pendapatan klinik dari tiap dokter. */



#endif // PARENT_H_INCLUDED
