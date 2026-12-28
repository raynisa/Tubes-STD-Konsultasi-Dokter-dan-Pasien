#include "child.h"
#include "BST.h"
#include "relasi.h"

void createListPasien(ListPasien &LP){
    LP.first = nullptr;
    LP.last = nullptr;
}

adrPasien createElemenPasien(string noRM, string nama, int usia){
    adrPasien p = new elemenPasien;
    p->info.noRM = noRM;
    p->info.nama = nama;
    p->info.usia = usia;
    p->prev = nullptr;
    p->next = nullptr;
    return p;
}

void insertLastPasien(ListPasien &LP, adrPasien p){
    if (LP.first == nullptr && LP.last == nullptr){
        LP.first = p;
        LP.last = p;
    } else {
        LP.last->next = p;
        p->prev = LP.last;
        LP.last = p;
    }
}

void deletePasien(ListPasien &LP, ListKonsultasi &LK, adrNode &root, string noRM){
    adrPasien p = searchPasien(LP, noRM);
    if (p == nullptr) {
        cout << "Data pasien tidak ditemukan." << endl;
    } else {
        deleteKonsultasiByPasien(LK, noRM);
        deleteNode(root, noRM);
        if (LP.first == p && LP.last == p) {
            LP.first = nullptr;
            LP.last = nullptr;
        } else if (p == LP.first) {
            LP.first = p->next;
            LP.first->prev = nullptr;
        } else if (p == LP.last) {
            LP.last = p->prev;
            LP.last->next = nullptr;
        } else {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }
        cout << "Data pasien dengan No RM " << noRM << " berhasil dihapus." << endl;
    }
}

adrPasien searchPasien(ListPasien LP, string noRM){
    adrPasien p = LP.first;
    bool found = false;
    while (p != nullptr && !found) {
        if (p->info.noRM == noRM){
            found = true;
        } else {
            p = p->next;
        }
    }
    return p;
}

void displayListPasien(ListPasien LP){
    if (LP.first == nullptr){
        cout << "Data pasien kosong." << endl;
    } else {
        adrPasien p = LP.first;
        int nomor = 1;
        while (p != nullptr){
            cout << nomor << ". No RM: " << p->info.noRM << " | Nama: " << p->info.nama << " | Usia: " << p->info.usia << endl;
            p = p->next;
            nomor = nomor + 1;
        }
    }
}

void displayPasienWithDokter(ListPasien LP, ListKonsultasi LK){
    if (LP.first == nullptr){
        cout << "Data pasien kosong." << endl;
    } else {
        adrPasien p = LP.first;
        int nomor = 1;
        while (p != nullptr){
            int totalKonsul = countDokterPasien(LK, p->info.noRM);
            cout << "------------------------------------------------------------" << endl;
            cout << nomor << ". No RM: " << p->info.noRM << " | Nama: " << p->info.nama << " | Usia: " << p->info.usia << " | Jumlah Konsultasi: " << totalKonsul << endl;

            adrKonsultasi q = LK.first;
            bool relasi = false;
            int noKonsul = 1;
            while (q != nullptr) {
                if (q->pasien != nullptr && q->pasien->info.noRM == p->info.noRM) {
                    relasi = true;
                    cout << "Riwayat konsultasi:" << endl;
                    cout << noKonsul << ".) Tanggal: " << q->info.tanggal;
                    if (q->dokter != nullptr) {
                        cout << " | Dokter: " << q->dokter->info.nama << "(" << q->dokter->info.spesialisasi << ")";
                    } else {
                        cout << " | Dokter: -";
                    }
                    cout << " | Keluhan: " << q->info.keluhan << " | Biaya: " << q->info.biaya << endl;
                    noKonsul = noKonsul + 1;
                }
                q = q->next;
            }
            if (!relasi) {
                cout << "Belum ada konsultasi." << endl;
            }

            p = p->next;
            nomor = nomor + 1;
        }
        cout << "------------------------------------------------------------" << endl;
    }
}

int countPasien(ListPasien LP){
    int jumlah = 0;
    adrPasien p = LP.first;
    while (p != nullptr){
        jumlah = jumlah + 1;
        p = p->next;
    }
    return jumlah;
}

int countDokterPasien(ListKonsultasi LK, string noRM){
    int jumlah = 0;
    adrKonsultasi p = LK.first;
    while (p != nullptr) {
        if (p->pasien != nullptr && p->pasien->info.noRM == noRM) {
            jumlah = jumlah + 1;
        }
        p = p->next;
    }
    return jumlah;
}
