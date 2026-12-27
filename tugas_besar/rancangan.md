# Rancangan Top-Down — Kasir Kedai Kopi

- Nama / NPM: Muhammad Nor Azkia Rabbani / 2510010182
- Pertemuan: Pertemuan 15 (Tugas Besar I)
- Judul program: Kasir Kedai Kopi

## 1. Masalah dan Pengguna
Program konsol untuk membantu kasir kedai kopi mencatat menu minuman, melihat daftar menu, mencari item, dan mencetak rekap penjualan; dianggap siap untuk tahap 1–2 bila menu berjalan, validasi angka/teks aman, dan fitur inti bisa diuji.

## 2. Data yang Disimpan
| Larik, ruang struct, atau variabel | Tipe | Isi | Berubah? |
| :--- | :--- | :--- | :--- |
| `MenuItem.kode` | `string` | Kode singkat menu (tanpa spasi) | Tidak |
| `MenuItem.harga` | `int` | Harga satuan (Rp) | Ya |
| `MenuItem.stok` | `int` | Sisa porsi tersedia | Ya |
| `MenuItem.terjual` | `int` | Jumlah porsi terjual | Ya |
| `MenuItem.nama` | `string` | Nama menu (boleh berspasi, paling akhir) | Ya |
| `daftar` | `MenuItem[MAKS]` | Larik catatan menu | Ya |
| `jumlah` | `int` | Jumlah catatan terpakai | Ya |

Format satu baris berkas (tugas besar): `kode|harga|stok|terjual|nama menu`

## 3. Bagan Hierarki
- `main`
  - `muatDaftar`
  - `tambahCatatan` -> `bacaBulat`, `bacaTeksNonKosong`
  - `tampilkanSemua`
  - `cariCatatan` -> `bacaTeksNonKosong`
  - `cetakRekap`
  - `simpanDaftar`
  - `bacaBulat` (dipanggil dari `main` dan `tambahCatatan`)

## 4. Tabel Fungsi
| Fungsi | Tugas (satu kalimat) | Parameter (const?) | Kembalian | Tahap |
| :--- | :--- | :--- | :--- | :--- |
| `bacaBulat` | Membaca bilangan bulat tervalidasi dalam rentang tertentu. | `string label, int bawah, int atas` | `int` | 1 |
| `bacaTeksNonKosong` | Membaca teks baris yang tidak boleh kosong. | `string label` | `string` | 1 |
| `tambahCatatan` | Menambahkan satu menu baru ke larik bila belum penuh. | `MenuItem daftar[], int& jumlah` | `void` | 2 |
| `tampilkanSemua` | Menampilkan seluruh menu beserta stok dan harga. | `const MenuItem daftar[], int jumlah` | `void` | 2 |
| `cariCatatan` | Mencari indeks menu berdasarkan kode atau nama. | `const MenuItem daftar[], int jumlah, string dicari` | `int` | 2 |
| `cetakRekap` | Menampilkan ringkasan total stok dan total porsi terjual. | `const MenuItem daftar[], int jumlah` | `void` | 2 |
| `muatDaftar` | Memuat data awal dari berkas teks bila tersedia. | `MenuItem daftar[], string nama_berkas` | `int` | 3 |
| `simpanDaftar` | Menyimpan data menu ke berkas teks saat keluar. | `const MenuItem daftar[], int jumlah, string nama_berkas` | `bool` | 3 |

## 5. Rencana Tahap
| Tahap | Fungsi yang dirinci | Yang sudah bisa dicoba setelah tahap ini |
| :--- | :--- | :--- |
| 1 | `main` dan semua stub | Menu `do-while` + `switch` bisa dipilih dan keluar di `0` |
| 2 | `tambahCatatan`, `tampilkanSemua`, `cariCatatan`, `cetakRekap` | Fitur inti berjalan untuk kasus normal dan validasi input |
| 3 | `muatDaftar`, `simpanDaftar` | Data bertahan lintas sesi (P16 / UAS) |

## 6. Uji yang Direncanakan
1. Normal: tambah 2 menu, tampilkan daftar, cari kode, cetak rekap.
2. Salah tipe: ketik `abc` saat diminta pilihan atau angka.
3. Batas: daftar kosong saat tampil/cari, serta input di luar rentang (`-1`, `0`).
4. Perubahan larik: `jumlah` bertambah setelah `tambahCatatan` dan `terjual` terpantau di rekap.