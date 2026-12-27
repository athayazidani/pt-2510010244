# Rancangan Top-Down: Kasir Kedai Kopi

Nama / NPM: (isi) / (isi)

## 1. Masalah dan pengguna

Kasir kedai kopi kecil sering menghitung total dan kembalian secara manual serta tidak tahu menu mana yang paling laku. Program ini dipakai kasir untuk mengelola menu, melayani pembeli dengan struk, dan melihat rekap penjualan. Dianggap selesai jika total struk cocok dengan hitungan tangan, stok berkurang, dan data tetap ada setelah program ditutup.

## 2. Data yang disimpan

Satu struct `Menu` per catatan, disimpan dalam larik berdaya tampung `MAKS` dengan variabel jumlah terpakai.

| Ruang struct | Tipe | Isi | Berubah? |
|---|---|---|---|
| `nama` | `string` | nama menu | tidak |
| `harga` | `int` | rupiah | tidak |
| `stok` | `int` | sisa stok | ya |
| `terjual` | `int` | jumlah terjual | ya |

Format satu baris berkas (`menu.txt`): `harga stok terjual nama`

## 3. Bagan hierarki

```
main
|- muatDaftar   (tahap 3)
|- bacaBulat
|- lihatMenu
|- tambahMenu
    |- bacaTeks
    |- bacaBulat
|- layaniPembeli
    |- lihatMenu
    |- bacaBulat
|- rekapPenjualan
    |- cariTerlaris
|- tulisLaporan   (tahap 3)
    |- cariTerlaris
|- simpanDaftar   (tahap 3)
```

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter | Kembalian | Tahap |
|---|---|---|---|---|
| `main` | Menjalankan menu berulang sampai pilihan 0. | - | `int` | 1 |
| `bacaBulat` | Membaca bilangan bulat dalam rentang sampai sah. | `string label, int bawah, int atas` | `int` | 1 |
| `bacaTeks` | Membaca teks yang tidak kosong. | `string label` | `string` | 2 |
| `lihatMenu` | Menampilkan semua menu. | `const Menu daftar[], int jumlah` | `void` | 2 |
| `tambahMenu` | Menambah satu menu baru. | `Menu daftar[], int& jumlah` | `void` | 2 |
| `layaniPembeli` | Mencatat pesanan, mengurangi stok, dan mencetak struk. | `Menu daftar[], int jumlah` | `void` | 2 |
| `cariTerlaris` | Mencari indeks menu paling laku. | `const Menu daftar[], int jumlah` | `int` | 2 |
| `rekapPenjualan` | Menampilkan jumlah terjual, omzet, dan terlaris. | `const Menu daftar[], int jumlah` | `void` | 2 |
| `tulisLaporan` | Menulis laporan penjualan ke berkas lain. | `const Menu daftar[], int jumlah, string nama_berkas` | `void` | 3 (Pertemuan 16) |
| `muatDaftar` | Memuat data dari berkas teks. | `Menu daftar[], string nama_berkas` | `int` | 3 (Pertemuan 16) |
| `simpanDaftar` | Menyimpan data ke berkas teks. | `const Menu daftar[], int jumlah, string nama_berkas` | `bool` | 3 (Pertemuan 16) |

## 5. Rencana tahap

1. `main` dan `bacaBulat`, fungsi lain stub. Menu bisa dipilih.
2. bacaTeks, lihatMenu, tambahMenu, layaniPembeli, cariTerlaris, rekapPenjualan. Fitur inti bisa dicoba.
3. tulisLaporan, muatDaftar, simpanDaftar. Data tersimpan dan fitur tambahan jalan.

## 6. Uji yang direncanakan

- Normal: lihat menu, tambah menu, layani pembeli dengan struk, rekap penjualan.
- Salah tipe: `abc`, `3abc`, `2.5` pada masukan angka ditolak.
- Batas: `MAKS` diubah menjadi 3 lalu diisi sampai penuh.
- Berkas: pilih 0, buka lagi, data masih ada.
