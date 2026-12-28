#include <iostream>
#include "child.h"
#include "parent.h"
#include "relasi.h"
#include "BST.h"

using namespace std;

int main()
{
    ListDokter LD;
    ListPasien LP;
    ListKonsultasi LK;
    int pilihan = -1;
    adrNode root;

    createListDokter(LD);
    createListPasien(LP);
    createListKonsultasi(LK);
    createTree(root);


    while (pilihan != 0) {
        cout << endl << "======== SISTEM MANAJEMEN KONSULTASI KLINIK ========" << endl;
        cout << endl << "--- Dokter ---" << endl;
        cout << "1. Tambah Dokter" << endl;
        cout << "2. Lihat Daftar Dokter" << endl;
        cout << "3. Lihat Daftar Dokter beserta Pasien" << endl;
        cout << "4. Lihat Jumlah Dokter & Jumlah Pasien Dokter" << endl;
        cout << "5. Hapus Dokter" << endl;

        cout << endl << "--- Pasien ---" << endl;
        cout << "6. Tambah Pasien" << endl;
        cout << "7. Daftar Konsultasi" << endl;
        cout << "8. Lihat Daftar Pasien" << endl;
        cout << "9. Lihat Daftar Pasien beserta Riwayat Konsultasi" << endl;
        cout << "10. Lihat Jumlah Pasien & Jumlah Dokter Pasien" << endl;
        cout << "11. Hapus Pasien" << endl;

        cout << endl << "--- Konsultasi & Riwayat BST ---" << endl;
        cout << "12. Lihat Riwayat Konsultasi Pasien" << endl;
        cout << "13. Top Dokter per Spesialisasi" << endl;
        cout << "14. Pendapatan Klinik per Dokter" << endl;
        cout << "15. Hapus Konsultasi Tertentu" << endl;
        cout << "16. Traversal & Info BST" << endl;
        cout << endl << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {

        } else if (pilihan == 2) {

        } else if (pilihan == 3) {

        } else if (pilihan == 4) {

        } else if (pilihan == 5) {

        } else if (pilihan == 6) {
            string noRM, nama;
            int usia;
            cout << "No RM  : ";
            cin >> noRM;
            cout << "Nama   : ";
            cin >> nama;
            cout << "Usia   : ";
            cin >> usia;
            adrPasien p = createElemenPasien(noRM, nama, usia);
            insertLastPasien(LP, p);
            adrNode q = createNode(noRM, nama, usia);
            insertNode(root, q);
            cout << "Data pasien tersimpan." << endl;
        } else if (pilihan == 7) {
            int id;
            string noRM, hari;
            Konsultasi data;
            cout << "ID Dokter           : ";
            cin >> id;
            cout << "No RM Pasien        : ";
            cin >> noRM;
            cout << "Hari Konsultasi     : ";
            cin >> hari;
            cout << "Tanggal Konsultasi  : ";
            cin >> data.tanggal;
            cout << "Keluhan             : ";
            cin >> data.keluhan;
            cout << "Biaya               : ";
            cin >> data.biaya;
            daftarKonsultasi(LK, LD, LP, root, id, noRM, hari, data);
        } else if (pilihan == 8) {
            displayListPasien(LP);
        } else if (pilihan == 9) {
            displayPasienWithDokter(LP, LK);
        } else if (pilihan == 10) {
            string noRM;
            cout << "Total Daftar Pasien: " << countPasien(LP) << endl;
            cout << "Masukkan No RM untuk cek jumlah dokter: ";
            cin >> noRM;
            cout << "Jumlah dokter pasien (" << noRM << "): " << countDokterPasien(LK, noRM) << endl;
        } else if (pilihan == 11) {
            string noRM;
            cout << "Masukkan No RM yang ingin dihapus: ";
            cin >> noRM;
            deletePasien(LP, LK, root, noRM);
        } else if (pilihan == 12) {
            string noRM;
            cout << "No RM Pasien : ";
            cin >> noRM;
            printRiwayatPasien(root, LK, noRM);
        } else if (pilihan == 13) {
            displayTopDokterPerSpesialisasi(LD, LK);
        } else if (pilihan == 14) {
            displayPendapatanPerDokter(LD, LK);
        } else if (pilihan == 15) {
            int id;
            string noRM, tanggal;
            cout << "ID Dokter          : ";
            cin >> id;
            cout << "No RM Pasien       : ";
            cin >> noRM;
            cout << "Tanggal Konsultasi : ";
            cin >> tanggal;
            deleteKonsultasiTertentu(LK, id, noRM, tanggal);
        } else if (pilihan == 16) {
            if (root == NULL) {
                cout << "Data BST kosong." << endl;
            } else {
                cout << "In-Order:" << endl;
                printInOrder(root);
                cout << endl << "Pre-Order:" << endl;
                printPreOrder(root);
                cout << endl << "Post-Order:" << endl;
                printPostOrder(root);
            
                Pasien pMin = getMinValue(root);
                Pasien pMax = getMaxValue(root);
                cout << endl << "Info BST:" << endl;
                cout << "Jumlah node    : " << countNode(root) << endl;
                cout << "Tinggi tree    : " << getHeight(root) << endl;
                cout << "No RM terkecil : " << pMin.noRM << " (" << pMin.nama << ")" << endl;
                cout << "No RM terbesar : " << pMax.noRM << " (" << pMax.nama << ")" << endl;
            }
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}
