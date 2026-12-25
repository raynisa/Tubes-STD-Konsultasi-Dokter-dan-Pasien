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
adrDokter createElemenDokter(int id, string nama, string spesialisasi, string hari_praktik);
void insertFirstDokter(ListDokter &LD, adrDokter p);
void deleteDokter(ListDokter &LD, ListKonsultasi &LK, int idDokter);
adrDokter searchDokter(ListDokter LD, int idDokter);
void displayListDokter(ListDokter LD);
void displayDokterWithPasien(ListDokter LD, ListKonsultasi LK);
int countDokter(ListDokter LD);
int countPasienDokter(ListKonsultasi LK, int idDokter);
void displayTopDokterPerSpesialisasi(ListDokter LD, ListKonsultasi LK);
void displayPendapatanPerDokter(ListDokter LD, ListKonsultasi LK);



#endif // PARENT_H_INCLUDED
