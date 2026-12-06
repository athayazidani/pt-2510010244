// Laundry Kiloan: terima cucian, lihat daftar, tandai selesai, pelanggan ambil, rekap harian.
// Dirancang top-down (lihat rancangan.md): main hanya menu dan pemanggilan fungsi.
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

constexpr int MAKS_CUCIAN = 8;
constexpr int TARIF_PER_KG = 7000;
constexpr int BARU = 0;      // status: baru diterima
constexpr int SELESAI = 1;   // status: sudah dicuci, menunggu diambil
constexpr int DIAMBIL = 2;   // status: sudah diambil pelanggan

// Tingkat 1: sub-masalah yang dipanggil main
void terimaCucian(std::string nama[], double berat[], int status[], int& jumlah);
void lihatDaftar(const std::string nama[], const double berat[], const int status[], int jumlah);
void tandaiSelesai(const std::string nama[], const double berat[], int status[], int jumlah);
void ambilCucian(const std::string nama[], const double berat[], int status[], int jumlah);
void rekapHarian(const double berat[], const int status[], int jumlah);
// Tingkat 2: pembantu (bacaBulat juga dipakai main)
int bacaBulat(const std::string& label, int bawah, int atas);
double bacaDesimal(const std::string& label, double bawah, double atas);
std::string bacaNama(const std::string& label);
std::string namaStatus(int status);
int hitungBiaya(double berat);
void cetakBaris(const std::string nama[], const double berat[], const int status[], int i);

int main() {
    std::string nama[MAKS_CUCIAN];
    double berat[MAKS_CUCIAN] = {};
    int status[MAKS_CUCIAN] = {};
    int jumlah = 0;

    while (true) {
        std::cout << "\n=== Laundry Kiloan ===\n"
                  << "1. Terima cucian\n"
                  << "2. Lihat daftar cucian\n"
                  << "3. Tandai selesai\n"
                  << "4. Pelanggan ambil cucian\n"
                  << "5. Rekap harian\n"
                  << "0. Keluar\n";
        int pilihan = bacaBulat("Pilihan", 0, 5);

        if (pilihan == 0) {
            std::cout << "Laundry ditutup. Terima kasih.\n";
            break;
        } else if (pilihan == 1) {
            terimaCucian(nama, berat, status, jumlah);
        } else if (pilihan == 2) {
            lihatDaftar(nama, berat, status, jumlah);
        } else if (pilihan == 3) {
            tandaiSelesai(nama, berat, status, jumlah);
        } else if (pilihan == 4) {
            ambilCucian(nama, berat, status, jumlah);
        } else {
            rekapHarian(berat, status, jumlah);
        }
    }
    return 0;
}

// Membaca bilangan bulat dalam [bawah, atas]; menolak huruf dan sisa karakter di belakang angka.
// Jika masukan habis (EOF), mengembalikan bawah agar tidak berputar tanpa akhir.
int bacaBulat(const std::string& label, int bawah, int atas) {
    int nilai = 0;
    while (true) {
        std::cout << label << ": ";
        bool terbaca = static_cast<bool>(std::cin >> nilai);
        if (terbaca && (std::cin.peek() == '\n' || std::cin.peek() == EOF)
            && nilai >= bawah && nilai <= atas) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return nilai;
        }
        if (std::cin.eof()) {
            return bawah;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". ";
    }
}

// Sama seperti bacaBulat, tetapi untuk bilangan desimal (berat dalam kg).
double bacaDesimal(const std::string& label, double bawah, double atas) {
    double nilai = 0.0;
    while (true) {
        std::cout << label << ": ";
        bool terbaca = static_cast<bool>(std::cin >> nilai);
        if (terbaca && (std::cin.peek() == '\n' || std::cin.peek() == EOF)
            && nilai >= bawah && nilai <= atas) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return nilai;
        }
        if (std::cin.eof()) {
            return bawah;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Harus bilangan " << bawah << " sampai " << atas << ". ";
    }
}

// Membaca satu baris nama yang tidak kosong. Jika EOF, mengembalikan teks kosong.
std::string bacaNama(const std::string& label) {
    std::string baris;
    while (true) {
        std::cout << label << ": ";
        if (!std::getline(std::cin, baris)) {
            return "";
        }
        if (!baris.empty()) {
            return baris;
        }
        std::cout << "Nama tidak boleh kosong. ";
    }
}

// Mengubah kode status menjadi kata untuk dicetak.
std::string namaStatus(int status) {
    switch (status) {
        case BARU:
            return "diproses";
        case SELESAI:
            return "siap diambil";
        default:
            return "sudah diambil";
    }
}

// Biaya = berat x tarif per kg, dibulatkan ke rupiah terdekat.
int hitungBiaya(double berat) {
    return static_cast<int>(berat * TARIF_PER_KG + 0.5);
}

// Mencetak satu cucian: nomor, nama, berat, status.
void cetakBaris(const std::string nama[], const double berat[], const int status[], int i) {
    std::cout << std::setw(2) << i + 1 << "  " << std::left << std::setw(14) << nama[i]
              << std::right << std::fixed << std::setprecision(1) << std::setw(5) << berat[i]
              << " kg  " << namaStatus(status[i]) << "\n";
}

// Mencetak seluruh cucian hari ini; memberi tahu bila belum ada.
void lihatDaftar(const std::string nama[], const double berat[], const int status[], int jumlah) {
    std::cout << "\n--- Daftar Cucian ---\n";
    if (jumlah == 0) {
        std::cout << "Belum ada cucian.\n";
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        cetakBaris(nama, berat, status, i);
    }
}

// Menerima satu cucian baru: nama dan berat dibaca, status awal "diproses", biaya dicetak.
void terimaCucian(std::string nama[], double berat[], int status[], int& jumlah) {
    if (jumlah >= MAKS_CUCIAN) {
        std::cout << "Antrean cucian penuh (" << MAKS_CUCIAN << ").\n";
        return;
    }
    nama[jumlah] = bacaNama("Nama pelanggan");
    berat[jumlah] = bacaDesimal("Berat (kg)", 0.1, 20.0);
    status[jumlah] = BARU;
    std::cout << "Diterima sebagai nomor " << jumlah + 1 << ". Biaya: "
              << hitungBiaya(berat[jumlah]) << "\n";
    jumlah++;
}

// Menandai satu cucian selesai; hanya cucian berstatus "diproses" yang boleh.
void tandaiSelesai(const std::string nama[], const double berat[], int status[], int jumlah) {
    lihatDaftar(nama, berat, status, jumlah);
    if (jumlah == 0) {
        return;
    }
    int nomor = bacaBulat("Nomor cucian yang selesai (0 batal)", 0, jumlah);
    if (nomor == 0) {
        return;
    }
    int i = nomor - 1;
    if (status[i] != BARU) {
        std::cout << "Cucian " << nama[i] << " sudah " << namaStatus(status[i]) << ".\n";
    } else {
        status[i] = SELESAI;
        std::cout << "Cucian " << nama[i] << " selesai dan siap diambil.\n";
    }
}

// Pelanggan mengambil cucian; hanya yang berstatus "siap diambil", dan biayanya dicetak.
void ambilCucian(const std::string nama[], const double berat[], int status[], int jumlah) {
    lihatDaftar(nama, berat, status, jumlah);
    if (jumlah == 0) {
        return;
    }
    int nomor = bacaBulat("Nomor cucian yang diambil (0 batal)", 0, jumlah);
    if (nomor == 0) {
        return;
    }
    int i = nomor - 1;
    if (status[i] == BARU) {
        std::cout << "Cucian " << nama[i] << " belum selesai.\n";
    } else if (status[i] == DIAMBIL) {
        std::cout << "Cucian " << nama[i] << " sudah diambil.\n";
    } else {
        status[i] = DIAMBIL;
        std::cout << "Cucian " << nama[i] << " diambil. Bayar: " << hitungBiaya(berat[i]) << "\n";
    }
}

// Mencetak jumlah cucian per status, total berat, dan pendapatan dari yang sudah diambil.
void rekapHarian(const double berat[], const int status[], int jumlah) {
    int per_status[3] = {};
    double total_berat = 0.0;
    int pendapatan = 0;
    for (int i = 0; i < jumlah; i++) {
        per_status[status[i]]++;
        total_berat += berat[i];
        if (status[i] == DIAMBIL) {
            pendapatan += hitungBiaya(berat[i]);
        }
    }
    std::cout << "\n--- Rekap Harian ---\n"
              << "Diproses      : " << per_status[BARU] << "\n"
              << "Siap diambil  : " << per_status[SELESAI] << "\n"
              << "Sudah diambil : " << per_status[DIAMBIL] << "\n"
              << "Total berat   : " << std::fixed << std::setprecision(1) << total_berat << " kg\n"
              << "Pendapatan    : " << pendapatan << "\n";
}
