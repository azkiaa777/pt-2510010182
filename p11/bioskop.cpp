#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

const int MAKS_KURSI = 10;
const int HARGA_TIKET = 35000;

int bacaBulat(const string& label, int bawah, int atas);
int cariIndeksKursi(const int nomor_kursi[], int jumlah, int nomor_dicari);
int hitungTerisi(const bool terisi[], int jumlah);
void tampilkanDenah(const int nomor_kursi[], const bool terisi[], const string pemesan[], int jumlah);
void pesanKursi(const int nomor_kursi[], bool terisi[], string pemesan[], int jumlah, int& pendapatan);
void batalkanKursi(const int nomor_kursi[], bool terisi[], string pemesan[], int jumlah, int& pendapatan);
void cetakPendapatan(const bool terisi[], int jumlah, int pendapatan);

int main() {
    int nomor_kursi[MAKS_KURSI];
    bool terisi[MAKS_KURSI] = {};
    string pemesan[MAKS_KURSI];

    for (int i = 0; i < MAKS_KURSI; i++) {
        nomor_kursi[i] = i + 1;
        pemesan[i] = "-";
    }

    int jumlah_kursi = MAKS_KURSI;
    int pendapatan = 0;
    int pilihan = 0;

    do {
        cout << "\n=== Kasir Tiket Bioskop ===\n";
        cout << "1. Lihat denah kursi\n";
        cout << "2. Pesan kursi\n";
        cout << "3. Batalkan kursi\n";
        cout << "4. Rekap pendapatan\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanDenah(nomor_kursi, terisi, pemesan, jumlah_kursi);
                break;
            case 2:
                pesanKursi(nomor_kursi, terisi, pemesan, jumlah_kursi, pendapatan);
                break;
            case 3:
                batalkanKursi(nomor_kursi, terisi, pemesan, jumlah_kursi, pendapatan);
                break;
            case 4:
                cetakPendapatan(terisi, jumlah_kursi, pendapatan);
                break;
            case 0:
                cout << "Loket ditutup. Terima kasih.\n";
                break;
            default:
                break;
        }
    } while (pilihan != 0);

    return 0;
}

int bacaBulat(const string& label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << ".." << atas << "): ";
    while (!(cin >> nilai) || nilai < bawah || nilai > atas) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Masukan harus bilangan bulat " << bawah << " sampai " << atas << ". "
             << label << ": ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return nilai;
}

int cariIndeksKursi(const int nomor_kursi[], int jumlah, int nomor_dicari) {
    for (int i = 0; i < jumlah; i++) {
        if (nomor_kursi[i] == nomor_dicari) {
            return i;
        }
    }
    return -1;
}

int hitungTerisi(const bool terisi[], int jumlah) {
    int total_terisi = 0;
    for (int i = 0; i < jumlah; i++) {
        if (terisi[i]) {
            total_terisi++;
        }
    }
    return total_terisi;
}

void tampilkanDenah(const int nomor_kursi[], const bool terisi[], const string pemesan[], int jumlah) {
    cout << "\n--- Denah Kursi Bioskop ---\n";
    for (int i = 0; i < jumlah; i++) {
        cout << "Kursi " << right << setw(2) << nomor_kursi[i] << " : ";
        if (terisi[i]) {
            cout << "TERISI  (" << pemesan[i] << ")\n";
        } else {
            cout << "KOSONG\n";
        }
    }
    cout << "Terisi: " << hitungTerisi(terisi, jumlah) << " / " << jumlah << " kursi\n";
}

void pesanKursi(const int nomor_kursi[], bool terisi[], string pemesan[], int jumlah, int& pendapatan) {
    int no = bacaBulat("Nomor kursi", 1, jumlah);
    int idx = cariIndeksKursi(nomor_kursi, jumlah, no);
    if (idx < 0) {
        cout << "Nomor kursi tidak ditemukan.\n";
        return;
    }
    if (terisi[idx]) {
        cout << "Kursi " << nomor_kursi[idx] << " sudah terisi atas nama " << pemesan[idx] << ".\n";
        return;
    }

    string nama_pembeli;
    cout << "Nama pemesan: ";
    getline(cin, nama_pembeli);
    while (nama_pembeli.empty()) {
        cout << "Nama pemesan tidak boleh kosong. Nama pemesan: ";
        getline(cin, nama_pembeli);
    }

    terisi[idx] = true;
    pemesan[idx] = nama_pembeli;
    pendapatan += HARGA_TIKET;
    cout << "Berhasil memesan kursi " << nomor_kursi[idx] << " untuk " << pemesan[idx]
         << " (Rp" << HARGA_TIKET << ").\n";
}

void batalkanKursi(const int nomor_kursi[], bool terisi[], string pemesan[], int jumlah, int& pendapatan) {
    int no = bacaBulat("Nomor kursi yang dibatalkan", 1, jumlah);
    int idx = cariIndeksKursi(nomor_kursi, jumlah, no);
    if (idx < 0) {
        cout << "Nomor kursi tidak ditemukan.\n";
        return;
    }
    if (!terisi[idx]) {
        cout << "Kursi " << nomor_kursi[idx] << " masih kosong, tidak ada yang dibatalkan.\n";
        return;
    }

    terisi[idx] = false;
    pemesan[idx] = "-";
    if (pendapatan >= HARGA_TIKET) {
        pendapatan -= HARGA_TIKET;
    }
    cout << "Pesanan kursi " << nomor_kursi[idx] << " berhasil dibatalkan.\n";
}

void cetakPendapatan(const bool terisi[], int jumlah, int pendapatan) {
    int terjual = hitungTerisi(terisi, jumlah);
    cout << "\n--- Rekap Pendapatan ---\n";
    cout << "Kursi terjual    : " << terjual << " dari " << jumlah << "\n";
    cout << "Harga per tiket  : Rp" << HARGA_TIKET << "\n";
    cout << "Total pendapatan : Rp" << pendapatan << "\n";
}