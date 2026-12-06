# Rancangan Top-Down: Laundry Kiloan

Rancangan ini ditulis sebelum `laundry.cpp` dibuat; kode hanya mengikuti keputusan di sini.

## 1. Masalah dan pengguna

Sebuah laundry kiloan menerima cucian dari pelanggan, menimbang beratnya, dan menghitung biaya
per kilogram. Cucian melewati tiga status: diproses, siap diambil, sudah diambil. Di akhir hari
pemilik ingin tahu berapa cucian di tiap status, total berat, dan pendapatan. Pengguna: satu
petugas laundry, di satu komputer, lewat terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu cucian)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama[MAKS_CUCIAN]` | `string` | nama pelanggan | ya, terisi saat cucian diterima |
| `berat[MAKS_CUCIAN]` | `double` | berat dalam kg | ya, terisi saat cucian diterima |
| `status[MAKS_CUCIAN]` | `int` | 0 diproses, 1 siap diambil, 2 sudah diambil | ya, naik satu tingkat tiap tahap |
| `jumlah` | `int` | banyaknya cucian tercatat (daya tampung `MAKS_CUCIAN` = 8) | ya, bertambah saat menerima |

Konstanta: `MAKS_CUCIAN` = 8, `TARIF_PER_KG` = 7000, dan kode status `BARU`, `SELESAI`, `DIAMBIL`.

## 3. Bagan hierarki

```
main
 |- bacaBulat              (tingkat 2, juga dipakai tandaiSelesai dan ambilCucian)
 |- terimaCucian           (tingkat 1)
 |    |- bacaNama          (tingkat 2)
 |    |- bacaDesimal       (tingkat 2)
 |    |- hitungBiaya       (tingkat 2)
 |- lihatDaftar            (tingkat 1)
 |    |- cetakBaris        (tingkat 2)
 |         |- namaStatus   (tingkat 3)
 |- tandaiSelesai          (tingkat 1)
 |    |- lihatDaftar
 |    |- bacaBulat
 |    |- namaStatus
 |- ambilCucian            (tingkat 1)
 |    |- lihatDaftar
 |    |- bacaBulat
 |    |- namaStatus
 |    |- hitungBiaya
 |- rekapHarian            (tingkat 1)
      |- hitungBiaya
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: terima, daftar, selesai, ambil, rekap, keluar | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `bacaDesimal(label, bawah, atas)` | Membaca bilangan desimal dalam rentang sampai sah | label, batas bawah, batas atas | `double` yang sah | 2 |
| `bacaNama(label)` | Membaca satu baris nama sampai tidak kosong | label | `string` | 2 |
| `namaStatus(status)` | Mengubah kode status menjadi kata | kode status | `string` | 2 |
| `hitungBiaya(berat)` | Menghitung biaya dari berat dan tarif per kg | berat | `int` rupiah | 2 |
| `cetakBaris(nama, berat, status, i)` | Mencetak satu cucian bernomor beserta statusnya | tiga larik `const`, indeks | `void` | 2 |
| `lihatDaftar(nama, berat, status, jumlah)` | Mencetak seluruh cucian atau memberi tahu bila kosong | tiga larik `const`, jumlah | `void` | 2 |
| `terimaCucian(nama, berat, status, jumlah)` | Mencatat satu cucian baru dan mencetak biayanya | `nama`, `berat`, `status` diubah; `jumlah` referensi karena bertambah | `void` | 3 |
| `tandaiSelesai(nama, berat, status, jumlah)` | Mengubah status satu cucian dari diproses menjadi siap diambil | `status` diubah; `nama`, `berat` `const` | `void` | 3 |
| `ambilCucian(nama, berat, status, jumlah)` | Mengubah status satu cucian siap diambil menjadi sudah diambil dan mencetak biaya | `status` diubah; `nama`, `berat` `const` | `void` | 3 |
| `rekapHarian(berat, status, jumlah)` | Mencetak jumlah per status, total berat, dan pendapatan | dua larik `const`, jumlah | `void` | 3 |

## 5. Rencana tahap

1. Tahap 1 (kerangka): konstanta, semua prototipe, `main` lengkap, semua fungsi stub. Dibangun, dijalankan, menu bisa dipilih.
2. Tahap 2: `bacaBulat`, `bacaDesimal`, `bacaNama`, `namaStatus`, `hitungBiaya`, `cetakBaris`, `lihatDaftar`. Masukan salah sudah ditolak dan menu 2 sudah benar.
3. Tahap 3: `terimaCucian`, `tandaiSelesai`, `ambilCucian`, `rekapHarian`. Semua menu bekerja; uji dengan `contoh_masukan.txt`.

## 6. Uji yang direncanakan

1. Terima "Budi" 2.5 kg: tercatat sebagai nomor 1 dengan biaya 17500 dan status diproses.
2. Ambil nomor 1 sebelum ditandai selesai: ditolak "belum selesai". Tandai selesai lalu ambil: berhasil, bayar 17500; ambil lagi: ditolak "sudah diambil".
3. Berat `abc`, `0`, `-3`, dan `25`, serta pilihan menu `5x` dan nomor cucian `x` atau `9`: semuanya ditolak dengan pesan rentang, tidak ada perulangan tanpa akhir.
4. Setelah Budi (diambil) dan Sari 4 kg (diproses): rekap menunjukkan diproses 1, siap diambil 0, sudah diambil 1, total berat 6.5 kg, pendapatan 17500.
