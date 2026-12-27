// Praktikum P12: Laboratorium Rekursi
// Melengkapi empat fungsi rekursif (pangkat, palindrom, hanoi, cariBiner)
// dengan base case di awal dan recursive case yang mendekati batas berhenti.
#include <iostream>
#include <string>

using namespace std;

int bacaBulat(string label, int bawah, int atas);
int faktorial(int n);
int jumlahDeret(int n);
int pangkat(int basis, int n);
bool palindrom(string s, int kiri, int kanan);
void hanoi(int n, char dari, char ke, char bantu, int& langkah);
int cariBiner(const int a[], int kiri, int kanan, int dicari);

int main() {
    const int PANJANG_LARIK = 8;
    int data_urut[PANJANG_LARIK] = {3, 8, 15, 21, 27, 34, 42, 50};

    int menu = -1;
    do {
        cout << "\n--- Menu Laboratorium Rekursi ---\n"
             << "1. Faktorial & deret\n"
             << "2. Pangkat\n"
             << "3. Cek palindrom\n"
             << "4. Menara Hanoi\n"
             << "5. Cari biner\n"
             << "0. Keluar\n";
        menu = bacaBulat("Pilih menu", 0, 5);

        switch (menu) {
            case 1: {
                int batas = bacaBulat("n (0..12)", 0, 12);
                cout << "Hasil faktorial : " << faktorial(batas) << "\n"
                     << "Hasil deret     : " << jumlahDeret(batas) << "\n";
                break;
            }
            case 2: {
                int angka_dasar = bacaBulat("Basis (1..9)", 1, 9);
                int eksponen = bacaBulat("Pangkat (0..9)", 0, 9);
                cout << angka_dasar << "^" << eksponen << " = "
                     << pangkat(angka_dasar, eksponen) << "\n";
                break;
            }
            case 3: {
                string teks;
                cout << "Masukkan kata (tanpa spasi): ";
                cin >> teks;
                bool simetris = teks.empty() ? true : palindrom(teks, 0, static_cast<int>(teks.size()) - 1);
                cout << teks << (simetris ? " termasuk palindrom\n" : " bukan palindrom\n");
                break;
            }
            case 4: {
                int jumlah_cakram = bacaBulat("Jumlah cakram (1..8)", 1, 8);
                int total_gerak = 0;
                hanoi(jumlah_cakram, 'A', 'C', 'B', total_gerak);
                cout << "Total " << total_gerak << " langkah\n";
                break;
            }
            case 5: {
                cout << "Data terurut:";
                for (int idx = 0; idx < PANJANG_LARIK; idx++) {
                    cout << " " << data_urut[idx];
                }
                cout << "\n";
                int target = bacaBulat("Nilai dicari", 0, 99);
                int ketemu_di = cariBiner(data_urut, 0, PANJANG_LARIK - 1, target);
                if (ketemu_di < 0) {
                    cout << target << " tidak ditemukan\n";
                } else {
                    cout << target << " berada di indeks " << ketemu_di << "\n";
                }
                break;
            }
            case 0: {
                cout << "Program selesai.\n";
                break;
            }
            default: {
                cout << "Opsi tidak valid.\n";
                break;
            }
        }
    } while (menu != 0);

    return 0;
}

int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << ": ";
    while (!(cin >> nilai) || nilai < bawah || nilai > atas) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input harus bulat [" << bawah << ".." << atas << "]. " << label << ": ";
    }
    return nilai;
}

int faktorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * faktorial(n - 1);
}

int jumlahDeret(int n) {
    if (n == 0) {
        return 0;
    }
    return n + jumlahDeret(n - 1);
}

// TODO 1: pangkat rekursif (basis^0 = 1)
int pangkat(int basis, int n) {
    if (n == 0) {
        return 1;
    }
    int sisa = pangkat(basis, n - 1);
    return basis * sisa;
}

// TODO 2: cek palindrom dari dua ujung ke tengah
bool palindrom(string s, int kiri, int kanan) {
    if (kiri >= kanan) {
        return true;
    }
    if (s[kiri] != s[kanan]) {
        return false;
    }
    return palindrom(s, kiri + 1, kanan - 1);
}

// TODO 3: Menara Hanoi dengan penghitung langkah lewat referensi
void hanoi(int n, char dari, char ke, char bantu, int& langkah) {
    if (n == 0) {
        return;
    }
    hanoi(n - 1, dari, bantu, ke, langkah);
    langkah += 1;
    cout << "Langkah " << langkah << ": pindahkan cakram " << n
         << " dari " << dari << " ke " << ke << "\n";
    hanoi(n - 1, bantu, ke, dari, langkah);
}

// TODO 4: pencarian biner rekursif pada larik terurut menaik
int cariBiner(const int a[], int kiri, int kanan, int dicari) {
    if (kiri > kanan) {
        return -1;
    }
    int mid = kiri + (kanan - kiri) / 2;
    if (a[mid] == dicari) {
        return mid;
    }
    if (dicari < a[mid]) {
        return cariBiner(a, kiri, mid - 1, dicari);
    }
    return cariBiner(a, mid + 1, kanan, dicari);
}