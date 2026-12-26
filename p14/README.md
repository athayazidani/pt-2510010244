# P14 Berkas Teks: Menyimpan dan Memuat Data Program

Folder kode Pertemuan 14 Pemrograman Terstruktur. `ofstream` dan `ifstream` dipakai persis seperti
`cout` dan `cin`; satu-satunya yang benar-benar baru adalah membuka, memeriksa `is_open()`, membaca
sampai akhir berkas, dan menutup.

## Isi

| Berkas | Kegunaan |
|---|---|
| `tulis_berkas.cpp` | `ofstream`: menimpa (`catatan.txt`), menambah di akhir dengan `ios::app` (`log.txt`), dan berkas yang gagal dibuka (folder tidak ada) tanpa error |
| `baca_berkas.cpp` | `ifstream`: baris per baris dengan `while (getline(...))`, angka per angka dengan `while (berkas >> x)`, membedakan habis (`eof()`) dari isi yang salah |
| `angka.txt` | Data untuk `baca_berkas.cpp`; sengaja berisi `abc` supaya pembacaan berhenti sebelum habis |
| `daftar_berkas.cpp` | `simpanDaftar` dan `muatDaftar` untuk larik dari `struct`, satu mahasiswa per baris `npm nilai_akhir huruf nama`; pola SiNilai v1.1 |
| `sinilai_v11_awal.cpp` | Starter SiNilai v1.1: `main` dan semua fungsi v1.0 sudah jadi; TODO 1 `muatDaftar`, TODO 2 `simpanDaftar`, TODO 3 `bacaJumlah(sisa)` |
| `contoh_masukan.txt` | Sesi pertama (sama dengan Pertemuan 7 sampai 13): enam mahasiswa, sengaja berantakan |
| `contoh_masukan_2.txt` | Sesi kedua: menambah satu mahasiswa ke daftar yang dimuat dari `sinilai.txt` |
| `.vscode/`, `.gitignore` | Sama dengan pertemuan sebelumnya |

`tulis_berkas`, `baca_berkas`, dan `daftar_berkas` membuat `catatan.txt`, `log.txt`, dan `coba.txt`
di folder tempat program dijalankan; SiNilai v1.1 membuat `sinilai.txt`.

## SiNilai v1.1

Format `sinilai.txt`: satu baris per mahasiswa, nama paling akhir karena boleh berspasi.

```
2024010104 90 A Dewi Lestari
2024010101 83.975 A Siti Aminah
```

| Fungsi | Perubahan dari v1.0 | Status di starter |
|---|---|---|
| `int muatDaftar(Mahasiswa daftar[], string nama_berkas)` | baru; 0 kalau berkas belum ada; berhenti di akhir berkas atau `MAKS` | TODO 1 |
| `bool simpanDaftar(const Mahasiswa daftar[], int jumlah, string nama_berkas)` | baru; menimpa isi lama | TODO 2 |
| `int bacaJumlah(int sisa)` | prompt `Tambah mahasiswa (0 sampai sisa): `, boleh 0 | TODO 3 |
| `main` | memuat dulu, menambah `tambahan` mahasiswa, mengolah seperti v1.0, menyimpan di akhir; berhenti dengan `Belum ada data mahasiswa.` kalau daftar kosong | jadi |
| semua fungsi lain | tidak berubah | jadi |

Sesi pertama (`sinilai.txt` belum ada) dengan `contoh_masukan.txt` berbeda dari v1.0 hanya pada baris
judul, baris `sinilai.txt belum ada`, prompt jumlah, dan baris `Tersimpan 6 mahasiswa` di akhir.
Sesi kedua dengan `contoh_masukan_2.txt` memuat enam mahasiswa itu, menambah Gita Permata (90.00, A),
dan mencetak peringkat tujuh orang. Starter memberi 6 warning `unused parameter`.

## Yang dikumpulkan mahasiswa

Folder `p14` di repository `pt-NPM` berisi `sinilai_v11.cpp` dan `sinilai.txt` hasil dua sesi.
Lihat Modul Pertemuan 14 bagian E.

## Deklarasi AI
Tidak Menggunakan AI 