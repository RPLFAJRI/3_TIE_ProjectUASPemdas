#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Buku {
    string judul;
    string pengarang;
    int tahun;
    bool dipinjam;
};

const int MAKS = 100;
Buku* daftar = nullptr;  
int jumlahBuku = 0;

// ------------------------------------------------------
// SIMPAN DATA KE FILE
// ------------------------------------------------------
void simpanKeFile() {
    ofstream file("data_buku.txt");
    if (!file.is_open()) {
        cout << "Gagal membuka file untuk menyimpan.\n";
        return;
    }

    // Tambahkan header seperti di Excel
    file << "Judul|Pengarang|Tahun|Dipinjam\n";

    for (int i = 0; i < jumlahBuku; i++) {
        file << daftar[i].judul << "|"
             << daftar[i].pengarang << "|"
             << daftar[i].tahun << "|"
             << daftar[i].dipinjam << "\n";
    }
    file.close();
}

// ------------------------------------------------------
// MUAT DATA DARI FILE
// ------------------------------------------------------
void muatDariFile() {
    ifstream file("data_buku.txt");
    if (!file.is_open()) return;

    jumlahBuku = 0;
    string header;
    getline(file, header);  // Baca dan abaikan header

    string judul, pengarang, tahunStr, pinjamStr;

    while (getline(file, judul, '|')) {
        getline(file, pengarang, '|');
        getline(file, tahunStr, '|');
        getline(file, pinjamStr);

        daftar[jumlahBuku].judul = judul;
        daftar[jumlahBuku].pengarang = pengarang;
        daftar[jumlahBuku].tahun = stoi(tahunStr);
        daftar[jumlahBuku].dipinjam = (pinjamStr == "1");

        jumlahBuku++;
    }
    file.close();
}

// ------------------------------------------------------
// TAMBAH BUKU (DENGAN PERULANGAN)
// ------------------------------------------------------
void tambahBuku() {
    bool lanjutTambah = true;

    while (lanjutTambah) {
        if (jumlahBuku >= MAKS) {
            cout << "Kapasitas penuh!\n";
            return;
        }

        cout << "Judul buku: ";
        getline(cin, daftar[jumlahBuku].judul);

        cout << "Pengarang: ";
        getline(cin, daftar[jumlahBuku].pengarang);

        cout << "Tahun terbit: ";
        cin >> daftar[jumlahBuku].tahun;
        cin.ignore();

        daftar[jumlahBuku].dipinjam = false;

        jumlahBuku++;
        cout << "Buku berhasil ditambahkan!\n";

        
        char pilihan;
        cout << "Apakah ingin menambah buku lagi? (y/n): ";
        cin >> pilihan;
        cin.ignore();  

        if (pilihan != 'y' && pilihan != 'Y') {
            lanjutTambah = false;
        }
    }
}

// ------------------------------------------------------
// TAMPILKAN BUKU (DENGAN REKURSIF)
// ------------------------------------------------------
void tampilkanBukuRekursif(int index) {
    if (index >= jumlahBuku) return;  // Kondisi base: jika index melebihi jumlah buku, berhenti

    cout << "Buku " << index + 1 << ":\n";
    cout << "Judul buku : " << daftar[index].judul << "\n";
    cout << "Pengarang : " << daftar[index].pengarang << "\n";
    cout << "Tahun terbit : " << daftar[index].tahun << "\n";
    cout << "\n";  // Baris kosong antara buku

    tampilkanBukuRekursif(index + 1);  
}

void tampilkanBuku() {
    if (jumlahBuku == 0) {
        cout << "Belum ada buku.\n";
        return;
    }

    cout << "\n=== DAFTAR BUKU ===\n";
    tampilkanBukuRekursif(0);  
}

// ------------------------------------------------------
// PINJAM BUKU
// ------------------------------------------------------
void pinjamBuku() {
    tampilkanBuku();
    if (jumlahBuku == 0) return;

    int pilih;
    cout << "Pilih nomor buku: ";
    cin >> pilih;
    cin.ignore();

    if (pilih < 1 || pilih > jumlahBuku) {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    if (daftar[pilih - 1].dipinjam) {
        cout << "Buku sudah dipinjam.\n";
    } else {
        daftar[pilih - 1].dipinjam = true;
        cout << "Peminjaman berhasil.\n";
    }
}

// ------------------------------------------------------
// KEMBALIKAN BUKU
// ------------------------------------------------------
void kembalikanBuku() {
    tampilkanBuku();
    if (jumlahBuku == 0) return;

    int pilih;
    cout << "Pilih nomor buku: ";
    cin >> pilih;
    cin.ignore();

    if (pilih < 1 || pilih > jumlahBuku) {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    if (!daftar[pilih - 1].dipinjam) {
        cout << "Buku ini tidak sedang dipinjam.\n";
    } else {
        daftar[pilih - 1].dipinjam = false;
        cout << "Pengembalian berhasil.\n";
    }
}

// ------------------------------------------------------
// MAIN PROGRAM
// ------------------------------------------------------
int main() {
    daftar = new Buku[MAKS];  

    muatDariFile();  

    int pilihan;

    do {
        cout << "\n=== SISTEM PERPUSTAKAAN ===\n";
        cout << "1. Tambah Buku\n";
        cout << "2. Lihat Daftar Buku\n";
        cout << "3. Pinjam Buku\n";
        cout << "4. Kembalikan Buku\n";
        cout << "5. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1: tambahBuku(); break;
            case 2: tampilkanBuku(); break;
            case 3: pinjamBuku(); break;
            case 4: kembalikanBuku(); break;
            case 5:
                simpanKeFile();
                cout << "Data disimpan. Keluar...\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
                break;
        }

    } while (pilihan != 5);

    delete[] daftar;  
    return 0;
}
