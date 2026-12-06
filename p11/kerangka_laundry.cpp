#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

constexpr int MAKS_CUCIAN = 8;
constexpr int TARIF_PER_KG = 7000;
constexpr int BARU = 0;
constexpr int SELESAI = 1;
constexpr int DIAMBIL = 2;

// Tingkat 1: fungsi utama
void terimaCucian(std::string nama[], double berat[], int status[], int& jumlah);
void lihatDaftar(const std::string nama[], const double berat[], const int status[], int jumlah);
void tandaiSelesai(const std::string nama[], const double berat[], int status[], int jumlah);
void ambilCucian(const std::string nama[], const double berat[], int status[], int jumlah);
void rekapHarian(const double berat[], const int status[], int jumlah);

// Tingkat 2: fungsi pembantu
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

// STUB FUNGSI

int bacaBulat(const std::string& label, int bawah, int atas) {
    // TODO
    return bawah;
}

double bacaDesimal(const std::string& label, double bawah, double atas) {
    // TODO
    return bawah;
}

std::string bacaNama(const std::string& label) {
    // TODO
    return "";
}

std::string namaStatus(int status) {
    // TODO
    return "";
}

int hitungBiaya(double berat) {
    // TODO
    return 0;
}

void cetakBaris(const std::string nama[], const double berat[], const int status[], int i) {
    // TODO
}

void lihatDaftar(const std::string nama[], const double berat[], const int status[], int jumlah) {
    // TODO
}

void terimaCucian(std::string nama[], double berat[], int status[], int& jumlah) {
    // TODO
}

void tandaiSelesai(const std::string nama[], const double berat[], int status[], int jumlah) {
    // TODO
}

void ambilCucian(const std::string nama[], const double berat[], int status[], int jumlah) {
    // TODO
}

void rekapHarian(const double berat[], const int status[], int jumlah) {
    // TODO
}
