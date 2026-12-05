# Perancangan Top-Down: Tiket Bioskop

## 1. Masalah dan Pengguna
Petugas loket bioskop melayani pemesanan kursi, pembatalan kursi, melihat denah kursi, dan mengecek rekap pendapatan harian melalui antarmuka terminal. Pengguna program adalah satu petugas kasir dalam satu sesi operasional. Program dianggap selesai apabila pemesanan mengurangi ketersediaan kursi dan menambah pendapatan, pembatalan mengembalikan kursi menjadi kosong dan menyesuaikan pendapatan, masukan di luar batas atau salah tipe ditangani dengan aman, serta rekap pendapatan tampil akurat.

## 2. Data
- Konstanta kapasitas: `const int MAKS_KURSI = 10;`
- Konstanta harga tiket: `const int HARGA_TIKET = 35000;`
- Larik sejajar (indeks `0` sampai `MAKS_KURSI - 1`, mewakili nomor kursi `1` sampai `MAKS_KURSI`):
  - `int nomor_kursi[MAKS_KURSI]` — nomor kursi (`1..10`), hanya dibaca (`const` di fungsi pembaca/pencetak).
  - `bool terisi[MAKS_KURSI]` — status kursi (`false` = kosong, `true` = terisi), diubah saat pesan dan batal kursi.
  - `string pemesan[MAKS_KURSI]` — nama pemesan kursi, diubah saat pesan dan dikosongkan saat batal kursi.
- Variabel kendali di `main`: `int jumlah_kursi = 10;`, `int pendapatan = 0;`, `int pilihan = 0;`. Tidak ada variabel global selain konstanta.

## 3. Bagan Hierarki
- **Tingkat 0:** `main`
- **Tingkat 1:** `bacaBulat`, `tampilkanDenah`, `pesanKursi`, `batalkanKursi`, `cetakPendapatan`
- **Tingkat 2:** `cariIndeksKursi` (dipanggil oleh `pesanKursi` dan `batalkanKursi`), `hitungTerisi` (dipanggil oleh `tampilkanDenah` dan `cetakPendapatan`), serta `bacaBulat` (dipakai ulang di `main`, `pesanKursi`, dan `batalkanKursi`)

Total terdapat 7 fungsi dalam 2 tingkat (memenuhi syarat minimal 6 fungsi dalam 2 tingkat).

## 4. Tabel Fungsi
| Fungsi | Tugas (satu kalimat, tanpa "dan") | Parameter (mana yang `const`) | Kembalian | Tahap |
| :--- | :--- | :--- | :--- | :--- |
| `bacaBulat` | Membaca bilangan bulat dalam rentang tertentu sampai masukan sah | `const string& label, int bawah, int atas` | `int` | Tahap 2 |
| `cariIndeksKursi` | Mencari indeks larik berdasarkan nomor kursi yang diminta | `const int nomor_kursi[], int jumlah, int nomor_dicari` | `int` | Tahap 2 |
| `hitungTerisi` | Menghitung jumlah kursi yang sedang berstatus terisi | `const bool terisi[], int jumlah` | `int` | Tahap 2 |
| `tampilkanDenah` | Menampilkan daftar nomor kursi beserta status kosong atau terisi dan pemesannya | `const int nomor_kursi[], const bool terisi[], const string pemesan[], int jumlah` | `void` | Tahap 2 |
| `pesanKursi` | Memesan satu kursi kosong dan mencatat nama pemesan serta menambah pendapatan | `const int nomor_kursi[], bool terisi[], string pemesan[], int jumlah, int& pendapatan` | `void` | Tahap 3 |
| `batalkanKursi` | Membatalkan satu kursi yang sudah terisi dan mengembalikan statusnya menjadi kosong | `const int nomor_kursi[], bool terisi[], string pemesan[], int jumlah, int& pendapatan` | `void` | Tahap 3 |
| `cetakPendapatan` | Menampilkan jumlah kursi terjual dan total pendapatan bioskop | `const bool terisi[], int jumlah, int pendapatan` | `void` | Tahap 2 |

## 5. Rencana Tahap
- **Tahap 1 (Kerangka):** Menulis konstanta, prototipe fungsi, `main()` lengkap dengan inisialisasi larik dan menu `do-while`, serta *stub* untuk semua 7 fungsi. *Compile* dan lakukan *commit* kerangka.
- **Tahap 2 (Fungsi dasar & rekap):** Merinci `bacaBulat`, `cariIndeksKursi`, `hitungTerisi`, `tampilkanDenah`, dan `cetakPendapatan`, lalu *compile* dan uji menu lihat denah serta rekap pendapatan.
- **Tahap 3 (Transaksi & finalisasi):** Merinci `pesanKursi` dan `batalkanKursi`, *compile* hingga bebas *error* dan *warning*, jalankan 4 rencana uji, lalu *commit* versi selesai.

## 6. Rencana Uji
1. **Uji 1 (Pesan kursi valid):** Pilih menu `2`, masukkan nomor kursi `1` dan nama `Budi`. Hasil yang diharapkan: kursi `1` berubah menjadi terisi atas nama `Budi`, dan pendapatan bertambah `35000`.
2. **Uji 2 (Tolak kursi sudah terisi):** Pilih menu `2` lagi lalu masukkan nomor kursi `1`. Hasil yang diharapkan: program menolak karena kursi `1` sudah terisi dan tidak mengubah data.
3. **Uji 3 (Batal kursi & cek rekap):** Pilih menu `3`, masukkan nomor kursi `1`, lalu pilih menu `4` (rekap). Hasil yang diharapkan: kursi `1` kembali kosong, pendapatan berkurang `35000`, dan rekap menampilkan `0` kursi terjual serta pendapatan `0`.
4. **Uji 4 (Masukan tidak valid / di luar batas):** Ketik `abc` saat diminta pilihan menu atau ketik `99` saat diminta nomor kursi. Hasil yang diharapkan: program menolak masukan tidak sah dan meminta ulang sampai valid tanpa keluar batas larik.