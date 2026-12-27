# Catatan Tugas Besar: Kasir Kedai Kopi

Nama / NPM: (isi) / (isi)
Berkas: `kopi.cpp`, `menu.txt`
Tautan GitHub (folder tugas_besar): (isi)
Tautan video demo (YouTube, tidak publik): (isi)
Nomor kartu tantangan: (isi)

## 1. Apa yang dikerjakan program

Fitur inti: lihat menu, tambah menu, layani pembeli dengan struk, rekap penjualan. Fitur tambahan: tulis laporan ke laporan.txt.

## 2. Cara kerja singkat

Data berupa larik struct `Menu`. Saat dibuka, program memuat `menu.txt` (jika belum ada, mulai kosong),
menjalankan menu berulang, lalu menyimpan saat pilihan 0.

## 3. Yang berubah dari Pertemuan 15 ke 16

Menambah tulisLaporan, muatDaftar, simpanDaftar. Rancangan tidak diganti.

## 4. Uji yang dilakukan

| Uji | Masukan | Hasil |
|---|---|---|
| Normal | lihat menu, tambah menu, layani pembeli dengan struk, rekap penjualan | sesuai hitungan |
| Salah tipe | `abc`, `3abc`, `2.5` pada angka | ditolak, ditanya ulang |
| Batas | MAKS = 3, tambah data ke-4 | muncul "Menu penuh" |
| Berkas | simpan lalu buka lagi | data masih ada |

## 5. Yang belum selesai atau masih lemah

- Total struk hanya disimpan sebagai jumlah terjual, tidak ada riwayat transaksi.
- Stok menu lama belum bisa ditambah dan harga belum bisa diubah.
- Baris berkas yang rusak dilewati saat dimuat dan hilang ketika disimpan ulang.

## 6. Deklarasi penggunaan AI

(isi)
