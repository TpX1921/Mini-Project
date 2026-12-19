#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const int MAX_DATA = 100;

struct Mahasiswa {
    string nim;
    string nama;
    float nilai;
};

// Fungsi 1: Menambahkan data mahasiswa
void tambahData(Mahasiswa data[], int &jumlah) {
    if (jumlah >= MAX_DATA) {
        cout << "Kapasitas data sudah penuh!\n";
        return;
    }

    cout << "\n--- Tambah Data Mahasiswa ---\n";
    cout << "Masukkan NIM   : ";
    cin >> data[jumlah].nim;

    cin.ignore(); // Membersihkan sisa newline sebelum getline
    cout << "Masukkan Nama  : ";
    getline(cin, data[jumlah].nama);

    cout << "Masukkan Nilai : ";
    cin >> data[jumlah].nilai;

    jumlah++;
    cout << "Data berhasil ditambahkan!\n";
}

// Fungsi 2: Menampilkan seluruh data mahasiswa
void tampilData(Mahasiswa data[], int jumlah) {
    if (jumlah == 0) {
        cout << "\nBelum ada data mahasiswa.\n";
        return;
    }

    cout << "\n=============================================\n";
    cout << left << setw(15) << "NIM"
         << setw(22) << "Nama"
         << setw(8) << "Nilai" << endl;
    cout << "=============================================\n";

    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(15) << data[i].nim
             << setw(22) << data[i].nama
             << setw(8) << data[i].nilai << endl;
    }
    cout << "=============================================\n";
}

// Fungsi 3: Mengurutkan data berdasarkan nilai (Descending / Terbesar ke Terkecil)
void urutkanNilai(Mahasiswa data[], int jumlah) {
    if (jumlah <= 1) {
        cout << "\nData terlalu sedikit untuk diurutkan.\n";
        return;
    }

    // Menggunakan Bubble Sort
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (data[j].nilai < data[j + 1].nilai) {
                Mahasiswa temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
    cout << "\nData berhasil diurutkan berdasarkan nilai (tertinggi ke terendah).\n";
}

// Fungsi 4: Mencari mahasiswa berdasarkan NIM (Linear Search)
int cariNIM(Mahasiswa data[], int jumlah, string targetNIM) {
    for (int i = 0; i < jumlah; i++) {
        if (data[i].nim == targetNIM) {
            return i; // Mengembalikan indeks jika ditemukan
        }
    }
    return -1; // Mengembalikan -1 jika tidak ditemukan
}

int main() {
    Mahasiswa daftar[MAX_DATA];
    int jumlah = 0;
    int pilihan;
    string target;

    do {
        cout << "\n=== MENU DATA MAHASISWA ===\n";
        cout << "1. Tambah Data\n";
        cout << "2. Tampilkan Semua Data\n";
        cout << "3. Urutkan Berdasarkan Nilai\n";
        cout << "4. Cari Berdasarkan NIM\n";
        cout << "5. Keluar\n";
        cout << "Pilih menu (1-5): ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                tambahData(daftar, jumlah);
                break;
            case 2:
                tampilData(daftar, jumlah);
                break;
            case 3:
                urutkanNilai(daftar, jumlah);
                tampilData(daftar, jumlah);
                break;
            case 4:
                if (jumlah == 0) {
                    cout << "\nBelum ada data untuk dicari.\n";
                } else {
                    cout << "\nMasukkan NIM yang dicari: ";
                    cin >> target;
                    int posisi = cariNIM(daftar, jumlah, target);
                    if (posisi != -1) {
                        cout << "\nData Ditemukan:\n";
                        cout << "NIM   : " << daftar[posisi].nim << endl;
                        cout << "Nama  : " << daftar[posisi].nama << endl;
                        cout << "Nilai : " << daftar[posisi].nilai << endl;
                    } else {
                        cout << "\nMahasiswa dengan NIM " << target << " tidak ditemukan.\n";
                    }
                }
                break;
            case 5:
                cout << "\nProgram selesai. Terima kasih!\n";
                break;
            default:
                cout << "\nPilihan tidak valid!\n";
        }
    } while (pilihan != 5);

    return 0;
}
