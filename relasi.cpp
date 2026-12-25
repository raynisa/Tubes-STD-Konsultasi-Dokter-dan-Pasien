#include "relasi.h"
#include "parent.h"
#include "child.h"
#include "BST.h"

void createListKonsultasi(ListKonsultasi &LK){
    LK.first = nullptr;
    LK.last = nullptr;
}

adrKonsultasi createElemenKonsultasi(adrDokter p, adrPasien q, Konsultasi data){
    adrKonsultasi r = new elemenKonsultasi;
    r->info = data;
    r->dokter = p;
    r->pasien = q;
    r->prev = nullptr;
    r->next = nullptr;
    return r;
}

void insertLastKonsultasi(ListKonsultasi &LK, adrKonsultasi p){
     if (LK.first == nullptr && LK.last == nullptr){
        LK.first = p;
        LK.last = p;
    } else {
        LK.last->next = p;
        p->prev = LK.last;
        LK.last = p;
    }
}

bool isRelasiExist(ListKonsultasi LK, int id, string noRM) {
    // I.S. LK mungkin kosong
    // F.S. true jika ada konsultasi antara dokter id dan pasien noRM
    bool ada = false;
    adrKonsultasi r = LK.first;
    while (r != NULL && !ada) {
        ada = r->dokter->info.id == id && r->pasien->info.noRM == noRM;
        r = r->next;
    }
    return ada;
}

void deleteKonsultasiTertentu(ListKonsultasi &LK, int id, string noRM, string tanggal) {
    // I.S. LK mungkin kosong
    // F.S. konsultasi dokter id dengan pasien noRM pada tanggal tersebut terhapus
    //      jika ada lebih dari satu yang cocok, hanya yang pertama yang dihapus
    adrKonsultasi r = LK.first;
    while (r != NULL && !(r->dokter->info.id == id && r->pasien->info.noRM == noRM
                          && r->info.tanggal == tanggal)) {
        r = r->next;
    }
    if (r == NULL) {
        cout << "Konsultasi tidak ditemukan" << endl;
    } else {
        if (LK.first == LK.last) {
            LK.first = NULL;
            LK.last = NULL;
        } else if (r == LK.first) {
            LK.first = r->next;
            LK.first->prev = NULL;
        } else if (r == LK.last) {
            LK.last = r->prev;
            LK.last->next = NULL;
        } else {
            r->prev->next = r->next;
            r->next->prev = r->prev;
        }
        delete r;
        cout << "Konsultasi berhasil dihapus" << endl;
    }
}

void deleteKonsultasiByDokter(ListKonsultasi &LK, int id) {
    // I.S. LK mungkin kosong
    // F.S. seluruh konsultasi milik dokter dengan ID id terhapus
    adrKonsultasi r = LK.first;
    while (r != NULL) {
        adrKonsultasi berikut = r->next;   // simpan dulu sebelum r dihapus
        if (r->dokter->info.id == id) {
            if (LK.first == LK.last) {
                LK.first = NULL;
                LK.last = NULL;
            } else if (r == LK.first) {
                LK.first = r->next;
                LK.first->prev = NULL;
            } else if (r == LK.last) {
                LK.last = r->prev;
                LK.last->next = NULL;
            } else {
                r->prev->next = r->next;
                r->next->prev = r->prev;
            }
            delete r;
        }
        r = berikut;
    }
}

void deleteKonsultasiByPasien(ListKonsultasi &LK, string noRM){
    adrKonsultasi p = LK.first;
    int total = 0;
    while (p != nullptr) {
        if (p->pasien != nullptr && p->pasien->info.noRM == noRM) {
            if (LK.first == p && LK.last == p) {
                LK.first = nullptr;
                LK.last = nullptr;
            } else if (p == LK.first) {
                LK.first = p->next;
                LK.first->prev = nullptr;
            } else if (p == LK.last) {
                LK.last = p->prev;
                LK.last->next = nullptr;
            } else {
                p->prev->next = p->next;
                p->next->prev = p->prev;
            }
            total = total + 1;
        }
        p = p->next;
    }
    cout << total << " data konsultasi pasien " << noRM << " berhasil dihapus." << endl;
}

bool cekHariPraktik(adrDokter p, string hari) {
    // I.S. p mungkin NULL, hari terdefinisi
    // F.S. true jika hari termasuk hari praktik dokter p
    bool praktik = false;
    if (p != NULL && hari != "") {
        praktik = p->info.hari_praktik.find(hari) != string::npos;
    }
    return praktik;
}

void daftarKonsultasi(ListKonsultasi &LK, ListDokter LD, ListPasien LP, adrNode root, int id, string noRM, string hari, Konsultasi data){
    adrDokter d = searchDokter(LD, id);
    adrPasien p = searchPasien(LP, noRM);
    if (d == nullptr) {
        cout << "Dokter dengan ID " << id << " tidak ditemukan." << endl;
    } else if (p == nullptr) {
        cout << "Pasien dengan No RM " << noRM << " tidak ditemukan." << endl;
    } else if (!cekHariPraktik(d, hari)) {
        cout << d->info.nama << " tidak praktik pada hari " << hari << "." << endl;
        cout << "Jadwal praktik: " << d->info.hari_praktik << endl;
    } else if (isRelasiExist(LK, id, noRM)) {
        cout << p->info.nama << " (" << noRM << ") sudah terdaftar konsultasi dengan " << d->info.nama << "." << endl;
    } else {
        adrKonsultasi baru = createElemenKonsultasi(d, p, data);
        insertLastKonsultasi(LK, baru);
        cout << "Konsultasi berhasil didaftarkan untuk " << p->info.nama <<  " (" << p->info.noRM << ") dengan " << d->info.nama << "." << endl;
    }
}
