// SiNilai v1.0: migrasi empat larik sejajar v0.8 ke larik struct Mahasiswa.
// Bagian fungsi lama, main, struct, prototipe, cetakBaris, dan tukarMahasiswa mengikuti starter.
// TODO 1 sampai 7 diadaptasi dari logika v0.8 ke anggota daftar[...].
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;                            // daya tampung larik
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

// Satu kotak per mahasiswa: menggantikan empat larik sejajar v0.8.
struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

// Fungsi v0.7 dan v0.8 yang tidak berubah sama sekali
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

// Fungsi v1.0: menerima atau mengembalikan Mahasiswa
Mahasiswa bacaMahasiswa();
void cetakBaris(Mahasiswa m);
double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e);

int main() {
    cout << "=== SiNilai v1.0 ===\n";
    int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);

    Mahasiswa daftar[MAKS];                     // satu larik; tiap kotak berisi empat ruang

    for (int i = 0; i < jumlah_mahasiswa; i++) {
        cout << "\n--- Mahasiswa ke-" << i + 1 << " dari " << jumlah_mahasiswa << " ---\n";
        daftar[i] = bacaMahasiswa();            // satu nilai kembalian berisi empat ruang
        cetakBaris(daftar[i]);
    }

    urutkanMenurun(daftar, jumlah_mahasiswa);
    cetakPeringkat(daftar, jumlah_mahasiswa);

    int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);
    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;
    hitungSebaran(daftar, jumlah_mahasiswa, jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : " << rerataKelas(daftar, jumlah_mahasiswa) << "\n";
    cout << "Tertinggi        : " << daftar[0].nama << " (" << daftar[0].nilai_akhir
         << ")\n";                                // sudah terurut
    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);
    return 0;
}

// ---------- Fungsi v0.7 dan v0.8 yang tidak berubah ----------

// Meminta jumlah mahasiswa 1 sampai MAKS sampai sah, lalu membuang sisa baris.
int bacaJumlah() {
    int jumlah = 0;
    cout << "Jumlah mahasiswa (1 sampai " << MAKS << "): ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 1 || jumlah > MAKS) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat 1 sampai " << MAKS << ". Coba lagi: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');
    return jumlah;
}

string bacaNama() {
    string nama;
    bool sah = false;
    do {
        cout << "Nama      : ";
        getline(cin, nama);
        int panjang = nama.length();
        bool ada_huruf = false;
        bool ada_angka = false;
        for (int k = 0; k < panjang; k++) {
            if (nama[k] != ' ') {
                ada_huruf = true;
            }
            if (isdigit(nama[k])) {
                ada_angka = true;
            }
        }
        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            sah = true;
        }
    } while (!sah);

    int panjang = nama.length();
    bool awal_kata = true;
    for (int k = 0; k < panjang; k++) {
        if (nama[k] == ' ') {
            awal_kata = true;
        } else if (awal_kata) {
            nama[k] = toupper(nama[k]);
            awal_kata = false;
        } else {
            nama[k] = tolower(nama[k]);
        }
    }
    return nama;
}

double bacaKomponen(string label) {
    double nilai = 0;
    cout << label << ": ";
    cin >> nilai;
    while (cin.fail() || nilai < 0 || nilai > 100) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka 0 sampai 100. " << label << ": ";
        cin >> nilai;
    }
    return nilai;
}

void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas) {
    nama = bacaNama();
    cout << "NPM       : ";
    getline(cin, npm);
    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");
    cin.ignore(1000, '\n');
}

double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas) {
    return kehadiran * BOBOT_KEHADIRAN + mingguan * BOBOT_MINGGUAN + uts * BOBOT_UTS + uas * BOBOT_UAS;
}

string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 80) {
        return "A";
    } else if (nilai_akhir >= 75) {
        return "B+";
    } else if (nilai_akhir >= 70) {
        return "B";
    } else if (nilai_akhir >= 65) {
        return "C+";
    } else if (nilai_akhir >= 60) {
        return "C";
    } else if (nilai_akhir >= 40) {
        return "D";
    }
    return "E";
}

void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e) {
    switch (awal) {
        case 'A':
            a++;
            break;
        case 'B':
            b++;
            break;
        case 'C':
            c++;
            break;
        case 'D':
            d++;
            break;
        default:
            e++;
    }
}

void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";
    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;
        if (huruf == 'A') {
            banyak = a;
        } else if (huruf == 'B') {
            banyak = b;
        } else if (huruf == 'C') {
            banyak = c;
        } else if (huruf == 'D') {
            banyak = d;
        } else {
            banyak = e;
        }
        cout << huruf << " | ";
        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }
        cout << " " << banyak << "\n";
    }
}

// ---------- Fungsi v1.0 ----------

// Membaca satu mahasiswa lengkap dan mengembalikannya sebagai satu kotak.
Mahasiswa bacaMahasiswa() {
    Mahasiswa m = {};
    double n_hadir = 0.0;
    double n_mingguan = 0.0;
    double n_uts = 0.0;
    double n_uas = 0.0;

    // Isi nama, npm, dan komponen lalu turunkan nilai akhir serta huruf mutunya
    bacaData(m.nama, m.npm, n_hadir, n_mingguan, n_uts, n_uas);
    double skor_akhir = hitungNilaiAkhir(n_hadir, n_mingguan, n_uts, n_uas);
    m.nilai_akhir = skor_akhir;
    m.huruf = hurufMutu(skor_akhir);
    return m;
}

// Menerima salinan satu kotak: cukup satu parameter, bukan empat.
void cetakBaris(Mahasiswa m) {
    cout << "  " << left << setw(20) << m.nama << right << setw(7) << m.nilai_akhir
         << "  " << left << setw(3) << m.huruf;
    if (m.nilai_akhir >= 60) {
        cout << "Lulus\n";
    } else {
        cout << "Belum lulus\n";
    }
}

double rerataKelas(const Mahasiswa daftar[], int jumlah) {
    double jumlah_nilai = 0.0;
    for (int pos = 0; pos < jumlah; pos++) {
        jumlah_nilai = jumlah_nilai + daftar[pos].nilai_akhir;
    }
    return jumlah_nilai / jumlah;
}

int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    int total_lulus = 0;
    for (int pos = 0; pos < jumlah; pos++) {
        if (daftar[pos].nilai_akhir >= 60) {
            total_lulus++;
        }
    }
    return total_lulus;
}

// Indeks nilai tertinggi mulai dari kotak mulai; nilai sama memilih yang lebih dulu.
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah) {
    int posisi_terbaik = mulai;
    for (int cursor = mulai + 1; cursor < jumlah; cursor++) {
        if (daftar[cursor].nilai_akhir > daftar[posisi_terbaik].nilai_akhir) {
            posisi_terbaik = cursor;
        }
    }
    return posisi_terbaik;
}

// Menggantikan tukarAngka dan tukarTeks: seluruh kotak berpindah sekaligus.
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

// Selection sort menurun.
void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    int batas_akhir = jumlah - 1;
    for (int slot = 0; slot < batas_akhir; slot++) {
        int posisi_max = indeksTertinggi(daftar, slot, jumlah);
        if (posisi_max != slot) {
            tukarMahasiswa(daftar[slot], daftar[posisi_max]);
        }
    }
}

void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";
    for (int urutan = 0; urutan < jumlah; urutan++) {
        cout << right << setw(2) << (urutan + 1) << ". "
             << daftar[urutan].npm << " "
             << left << setw(20) << daftar[urutan].nama
             << right << setw(7) << daftar[urutan].nilai_akhir << "  "
             << daftar[urutan].huruf << "\n";
    }
}

void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e) {
    for (int urutan = 0; urutan < jumlah; urutan++) {
        char huruf_awal = daftar[urutan].huruf[0];
        perbaruiPenghitung(huruf_awal, a, b, c, d, e);
    }
}