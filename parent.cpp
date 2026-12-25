#include <iostream>
#include <string>
#include "parent.h"
#include "relasi.h"

using namespace std;

void createListDokter(ListDokter &LD) {
    // I.S. LD sembarang
    // F.S. LD list dokter kosong
    LD.first = NULL;
    LD.last = NULL;
}

adrDokter createElemenDokter(int id, string nama, string spesialisasi, string hari_praktik) {
    // I.S. data dokter terdefinisi
    // F.S. mengembalikan alamat elemen dokter baru
    adrDokter p = new elemenDokter;
    p->info.id = id;
    p->info.nama = nama;
    p->info.spesialisasi = spesialisasi;
    p->info.hari_praktik = hari_praktik;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

void insertFirstDokter(ListDokter &LD, adrDokter p) {
    // I.S. LD mungkin kosong, p elemen baru
    // F.S. p menjadi elemen pertama LD
    if (LD.first == NULL) {
        LD.first = p;
        LD.last = p;
    } else {
        p->next = LD.first;
        LD.first->prev = p;
        LD.first = p;
    }
}

adrDokter searchDokter(ListDokter LD, int idDokter) {
    // I.S. LD mungkin kosong
    // F.S. mengembalikan alamat dokter dengan id = idDokter, atau NULL
    adrDokter p = LD.first;
    while (p != NULL && p->info.id != idDokter) {
        p = p->next;
    }
    return p;
}

void deleteDokter(ListDokter &LD, ListKonsultasi &LK, int idDokter) {
    // I.S. LD dan LK mungkin kosong
    // F.S. dokter idDokter beserta seluruh konsultasinya terhapus
    adrDokter p = searchDokter(LD, idDokter);
    if (p == NULL) {
        cout << "Dokter tidak ditemukan" << endl;
    } else {
        deleteKonsultasiByDokter(LK, idDokter);
        if (LD.first == LD.last) {
            LD.first = NULL;
            LD.last = NULL;
        } else if (p == LD.first) {
            LD.first = p->next;
            LD.first->prev = NULL;
        } else if (p == LD.last) {
            LD.last = p->prev;
            LD.last->next = NULL;
        } else {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }
        delete p;
        cout << "Dokter berhasil dihapus" << endl;
    }
}

void displayListDokter(ListDokter LD) {
    // I.S. LD mungkin kosong
    // F.S. seluruh data dokter tampil di layar
    adrDokter p = LD.first;
    if (p == NULL) {
        cout << "Data dokter kosong" << endl;
    }
    while (p != NULL) {
        cout << "ID: " << p->info.id
             << " | Nama: " << p->info.nama
             << " | Spesialisasi: " << p->info.spesialisasi
             << " | Hari praktik: " << p->info.hari_praktik << endl;
        p = p->next;
    }
}

void displayDokterWithPasien(ListDokter LD, ListKonsultasi LK) {
    // I.S. LD dan LK mungkin kosong
    // F.S. setiap dokter tampil beserta konsultasi pasiennya
    adrDokter p = LD.first;
    if (p == NULL) {
        cout << "Data dokter kosong" << endl;
    }
    while (p != NULL) {
        cout << "Dokter: " << p->info.nama << " (" << p->info.spesialisasi << ")" << endl;
        bool ada = false;
        adrKonsultasi r = LK.first;
        while (r != NULL) {
            if (r->dokter == p) {
                cout << "  - " << r->pasien->info.noRM << " " << r->pasien->info.nama
                     << " | " << r->info.tanggal
                     << " | " << r->info.keluhan
                     << " | Rp" << r->info.biaya << endl;
                ada = true;
            }
            r = r->next;
        }
        if (!ada) {
            cout << "  (belum ada pasien)" << endl;
        }
        p = p->next;
    }
}

int countDokter(ListDokter LD) {
    // I.S. LD mungkin kosong
    // F.S. mengembalikan jumlah dokter
    int n = 0;
    adrDokter p = LD.first;
    while (p != NULL) {
        n++;
        p = p->next;
    }
    return n;
}

int countPasienDokter(ListKonsultasi LK, int idDokter) {
    // I.S. LK mungkin kosong
    // F.S. mengembalikan jumlah pasien berbeda yang ditangani dokter idDokter
    int n = 0;
    adrKonsultasi r = LK.first;
    while (r != NULL) {
        if (r->dokter->info.id == idDokter) {
            // cek apakah pasien ini sudah dihitung sebelumnya
            bool sudah = false;
            adrKonsultasi s = LK.first;
            while (s != r && !sudah) {
                sudah = s->dokter->info.id == idDokter && s->pasien == r->pasien;
                s = s->next;
            }
            if (!sudah) {
                n++;
            }
        }
        r = r->next;
    }
    return n;
}

int countKonsultasiDokter(ListKonsultasi LK, int idDokter) {
    // I.S. LK mungkin kosong
    // F.S. mengembalikan jumlah konsultasi dokter idDokter
    int n = 0;
    adrKonsultasi r = LK.first;
    while (r != NULL) {
        if (r->dokter->info.id == idDokter) {
            n++;
        }
        r = r->next;
    }
    return n;
}

void displayTopDokterPerSpesialisasi(ListDokter LD, ListKonsultasi LK) {
    // I.S. LD dan LK mungkin kosong
    // F.S. tampil dokter dengan konsultasi terbanyak pada tiap spesialisasi
    adrDokter p = LD.first;
    if (p == NULL) {
        cout << "Data dokter kosong" << endl;
    }
    while (p != NULL) {
        // lewati spesialisasi yang sudah ditampilkan
        bool sudah = false;
        adrDokter q = LD.first;
        while (q != p && !sudah) {
            sudah = q->info.spesialisasi == p->info.spesialisasi;
            q = q->next;
        }
        if (!sudah) {
            adrDokter top = p;
            int maks = countKonsultasiDokter(LK, p->info.id);
            q = p->next;
            while (q != NULL) {
                if (q->info.spesialisasi == p->info.spesialisasi) {
                    int jml = countKonsultasiDokter(LK, q->info.id);
                    if (jml > maks) {
                        maks = jml;
                        top = q;
                    }
                }
                q = q->next;
            }
            if (maks > 0) {
                cout << p->info.spesialisasi << ": " << top->info.nama
                     << " (" << maks << " konsultasi)" << endl;
            } else {
                cout << p->info.spesialisasi << ": belum ada konsultasi" << endl;
            }
        }
        p = p->next;
    }
}

void displayPendapatanPerDokter(ListDokter LD, ListKonsultasi LK) {
    // I.S. LD dan LK mungkin kosong
    // F.S. tampil total pendapatan klinik dari tiap dokter
    adrDokter p = LD.first;
    if (p == NULL) {
        cout << "Data dokter kosong" << endl;
    }
    while (p != NULL) {
        int total = 0;
        adrKonsultasi r = LK.first;
        while (r != NULL) {
            if (r->dokter == p) {
                total = total + r->info.biaya;
            }
            r = r->next;
        }
        cout << p->info.nama << ": Rp" << total << endl;
        p = p->next;
    }
}
