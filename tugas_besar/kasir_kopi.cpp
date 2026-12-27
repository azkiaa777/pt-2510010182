#include <fstream>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

const int MAKS = 100;
const string BERKAS = "menu_kopi.txt";

struct MenuItem {
    string kode;
    int harga;
    int stok;
    int terjual;
    string nama;
};

int bacaBulat(string label, int bawah, int atas);
string bacaTeksNonKosong(string label);
void tambahCatatan(MenuItem daftar[], int& jumlah);
void tampilkanSemua(const MenuItem daftar[], int jumlah);
int cariCatatan(const MenuItem daftar[], int jumlah, string dicari);
void cetakRekap(const MenuItem daftar[], int jumlah);
int muatDaftar(MenuItem daftar[], string nama_berkas);
bool simpanDaftar(const MenuItem daftar[], int jumlah, string nama_berkas);

int main() {
    MenuItem daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);

    cout << "=== Kasir Kedai Kopi ===\n";
    if (jumlah > 0) {
        cout << "Dimuat " << jumlah << " catatan dari " << BERKAS << ".\n";
    } else {
        cout << "Berkas belum ada atau kosong; mulai dari daftar kosong.\n";
    }

    int pilihan = 0;
    do {
        cout << "\n1. Tambah menu\n"
             << "2. Tampilkan semua\n"
             << "3. Cari menu\n"
             << "4. Cetak rekap\n"
             << "0. Simpan dan keluar\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1: {
                tambahCatatan(daftar, jumlah);
                break;
            }
            case 2: {
                tampilkanSemua(daftar, jumlah);
                break;
            }
            case 3: {
                string dicari = bacaTeksNonKosong("Kata kunci kode/nama");
                int idx = cariCatatan(daftar, jumlah, dicari);
                if (idx < 0) {
                    cout << "Tidak ditemukan.\n";
                } else {
                    cout << "Ditemukan di #" << (idx + 1) << ": "
                         << daftar[idx].kode << " - " << daftar[idx].nama
                         << " (Rp" << daftar[idx].harga << ", stok " << daftar[idx].stok << ")\n";
                }
                break;
            }
            case 4: {
                cetakRekap(daftar, jumlah);
                break;
            }
            case 0: {
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Tersimpan ke " << BERKAS << ".\n";
                } else {
                    cout << "Gagal menyimpan berkas.\n";
                }
                break;
            }
            default: {
                cout << "Pilihan tidak dikenal.\n";
                break;
            }
        }
    } while (pilihan != 0);

    return 0;
}

int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << ".." << atas << "): ";
    while (!(cin >> nilai) || nilai < bawah || nilai > atas) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Masukan tidak valid. " << label << " (" << bawah << ".." << atas << "): ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return nilai;
}

string bacaTeksNonKosong(string label) {
    string teks;
    do {
        cout << label << ": ";
        getline(cin, teks);
        if (teks.empty()) {
            cout << "Teks tidak boleh kosong.\n";
        }
    } while (teks.empty());
    return teks;
}

void tambahCatatan(MenuItem daftar[], int& jumlah) {
    if (jumlah >= MAKS) {
        cout << "Kapasitas penuh (maksimal " << MAKS << ").\n";
        return;
    }

    MenuItem item;
    item.kode = bacaTeksNonKosong("Kode menu");
    item.nama = bacaTeksNonKosong("Nama menu");
    item.harga = bacaBulat("Harga", 1000, 1000000);
    item.stok = bacaBulat("Stok awal", 0, 500);
    item.terjual = 0;

    daftar[jumlah] = item;
    jumlah++;
    cout << "Menu ditambahkan.\n";
}

void tampilkanSemua(const MenuItem daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada data menu.\n";
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        cout << (i + 1) << ". [" << daftar[i].kode << "] " << daftar[i].nama
             << " | Rp" << daftar[i].harga
             << " | stok: " << daftar[i].stok
             << " | terjual: " << daftar[i].terjual << "\n";
    }
}

int cariCatatan(const MenuItem daftar[], int jumlah, string dicari) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].kode == dicari || daftar[i].nama == dicari) {
            return i;
        }
    }
    return -1;
}

void cetakRekap(const MenuItem daftar[], int jumlah) {
    int total_stok = 0;
    int total_terjual = 0;
    long long estimasi_omzet = 0;

    for (int i = 0; i < jumlah; i++) {
        total_stok += daftar[i].stok;
        total_terjual += daftar[i].terjual;
        estimasi_omzet += static_cast<long long>(daftar[i].harga) * daftar[i].terjual;
    }

    cout << "Jumlah menu     : " << jumlah << "\n"
         << "Total stok      : " << total_stok << "\n"
         << "Total terjual   : " << total_terjual << "\n"
         << "Estimasi omzet  : Rp" << estimasi_omzet << "\n";
}

int muatDaftar(MenuItem daftar[], string nama_berkas) {
    ifstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return 0;
    }

    int count = 0;
    string baris;
    while (count < MAKS && getline(berkas, baris)) {
        size_t p1 = baris.find('|');
        size_t p2 = (p1 == string::npos) ? string::npos : baris.find('|', p1 + 1);
        size_t p3 = (p2 == string::npos) ? string::npos : baris.find('|', p2 + 1);
        size_t p4 = (p3 == string::npos) ? string::npos : baris.find('|', p3 + 1);
        if (p4 == string::npos) {
            continue;
        }

        MenuItem item;
        item.kode = baris.substr(0, p1);
        item.harga = stoi(baris.substr(p1 + 1, p2 - p1 - 1));
        item.stok = stoi(baris.substr(p2 + 1, p3 - p2 - 1));
        item.terjual = stoi(baris.substr(p3 + 1, p4 - p3 - 1));
        item.nama = baris.substr(p4 + 1);

        daftar[count] = item;
        count++;
    }
    return count;
}

bool simpanDaftar(const MenuItem daftar[], int jumlah, string nama_berkas) {
    ofstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return false;
    }
    for (int i = 0; i < jumlah; i++) {
        berkas << daftar[i].kode << "|"
               << daftar[i].harga << "|"
               << daftar[i].stok << "|"
               << daftar[i].terjual << "|"
               << daftar[i].nama << "\n";
    }
    return true;
}