#include <iostream>
#include <string>

using namespace std;

int main() {
    const double BOBOT_KEHADIRAN = 0.10;
    const double BOBOT_MINGGUAN  = 0.45;
    const double BOBOT_UTS       = 0.25;
    const double BOBOT_UAS       = 0.20;

    string nama_mhs;
    string npm_mhs;
    double hadir = 0.0;
    double nilai_mingguan = 0.0;
    double nilai_uts = 0.0;
    double nilai_uas = 0.0;

    cout << "=== SiNilai v0.2 ===\n";
    cout << "Nama      : ";
    getline(cin, nama_mhs);

    cout << "NPM       : ";
    cin >> npm_mhs;

    cout << "Kehadiran : ";
    cin >> hadir;

    cout << "Mingguan  : ";
    cin >> nilai_mingguan;

    cout << "UTS       : ";
    cin >> nilai_uts;

    cout << "UAS       : ";
    cin >> nilai_uas;

    double nilai_akhir = hadir * BOBOT_KEHADIRAN +
                         nilai_mingguan * BOBOT_MINGGUAN +
                         nilai_uts * BOBOT_UTS +
                         nilai_uas * BOBOT_UAS;
    double rerata_polos = (hadir + nilai_mingguan + nilai_uts + nilai_uas) / 4.0;

    cout << "\n--- Kartu Nilai Mahasiswa ---\n";
    cout << "Nama         : " << nama_mhs << "\n";
    cout << "NPM          : " << npm_mhs << "\n";
    cout << "Nilai Akhir  : " << nilai_akhir << "\n";
    cout << "Rerata Polos : " << rerata_polos << "\n";

    return 0;
}