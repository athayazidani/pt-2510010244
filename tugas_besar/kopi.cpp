// kopi.cpp: kasir kedai kopi dengan struk dan rekap penjualan.
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAKS = 30;
const string BERKAS = "menu.txt";
const string LAPORAN = "laporan.txt";

struct Menu {
    string nama;
    int harga;
    int stok;
    int terjual;
};

int bacaBulat(string label, int bawah, int atas);
string bacaTeks(string label);
void lihatMenu(const Menu daftar[], int jumlah);
void tambahMenu(Menu daftar[], int& jumlah);
void layaniPembeli(Menu daftar[], int jumlah);
int cariTerlaris(const Menu daftar[], int jumlah);
void rekapPenjualan(const Menu daftar[], int jumlah);
void tulisLaporan(const Menu daftar[], int jumlah, string nama_berkas);
int muatDaftar(Menu daftar[], string nama_berkas);
bool simpanDaftar(const Menu daftar[], int jumlah, string nama_berkas);

int main() {
    Menu daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);
    int pilihan = 0;
    cout << "=== Kedai Kopi ===\nMenu dimuat: " << jumlah << "\n";
    do {
        cout << "\n1. Lihat menu\n2. Tambah menu\n3. Layani pembeli\n"
             << "4. Rekap penjualan\n5. Tulis laporan\n0. Simpan dan keluar\n";
        pilihan = bacaBulat("Pilihan", 0, 5);
        switch (pilihan) {
            case 1: lihatMenu(daftar, jumlah); break;
            case 2: tambahMenu(daftar, jumlah); break;
            case 3: layaniPembeli(daftar, jumlah); break;
            case 4: rekapPenjualan(daftar, jumlah); break;
            case 5: tulisLaporan(daftar, jumlah, LAPORAN); break;
            case 0:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Tersimpan.\n";
                } else {
                    cout << "Gagal menyimpan.\n";
                }
                break;
        }
    } while (pilihan != 0);
    return 0;
}

int bacaBulat(string label, int bawah, int atas) {
    while (true) {
        int nilai = 0;
        string sisa;
        cout << label << " (" << bawah << "-" << atas << "): ";
        cin >> nilai;
        bool gagal = cin.fail();
        if (cin.eof()) {
            exit(1);
        }
        cin.clear();
        getline(cin, sisa);
        bool bersih = sisa.find_first_not_of(" \t\r") == string::npos;
        if (!gagal && bersih && nilai >= bawah && nilai <= atas) {
            return nilai;
        }
        cout << "Masukan tidak sah.\n";
    }
}

string bacaTeks(string label) {
    string teks;
    while (true) {
        cout << label << ": ";
        if (!getline(cin, teks)) {
            exit(1);
        }
        if (teks.find_first_not_of(" \t\r") != string::npos) {
            return teks;
        }
        cout << "Tidak boleh kosong.\n";
    }
}

void lihatMenu(const Menu daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Menu masih kosong.\n";
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". " << left << setw(22) << daftar[i].nama << right
             << " Rp" << setw(7) << daftar[i].harga << "  stok " << daftar[i].stok << "\n";
    }
}

void tambahMenu(Menu daftar[], int& jumlah) {
    if (jumlah >= MAKS) {
        cout << "Menu penuh.\n";
        return;
    }
    Menu baru;
    baru.nama = bacaTeks("Nama menu");
    baru.harga = bacaBulat("Harga", 1000, 100000);
    baru.stok = bacaBulat("Stok", 0, 1000);
    baru.terjual = 0;
    daftar[jumlah] = baru;
    jumlah++;
    cout << "Menu ditambahkan.\n";
}

// Pembeli boleh memesan beberapa menu sampai memilih 0.
void layaniPembeli(Menu daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Menu masih kosong.\n";
        return;
    }
    int pesanan[MAKS] = {0};
    int total = 0;
    int nomor = 0;
    lihatMenu(daftar, jumlah);
    do {
        nomor = bacaBulat("Nomor menu, 0 selesai", 0, jumlah);
        if (nomor > 0) {
            int i = nomor - 1;
            if (daftar[i].stok == 0) {
                cout << "Stok habis.\n";
            } else {
                int banyak = bacaBulat("Banyak", 1, daftar[i].stok);
                daftar[i].stok -= banyak;
                daftar[i].terjual += banyak;
                pesanan[i] += banyak;
                total += banyak * daftar[i].harga;
            }
        }
    } while (nomor != 0);
    if (total == 0) {
        cout << "Tidak ada pesanan.\n";
        return;
    }
    cout << "------ STRUK ------\n";
    for (int i = 0; i < jumlah; i++) {
        if (pesanan[i] > 0) {
            cout << daftar[i].nama << " x" << pesanan[i] << " = Rp"
                 << pesanan[i] * daftar[i].harga << "\n";
        }
    }
    cout << "Total Rp" << total << "\n";
    int bayar = bacaBulat("Uang dibayar", total, 1000000000);
    cout << "Kembalian Rp" << bayar - total << "\n";
}

int cariTerlaris(const Menu daftar[], int jumlah) {
    int terbaik = -1;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].terjual > 0 && (terbaik == -1 || daftar[i].terjual > daftar[terbaik].terjual)) {
            terbaik = i;
        }
    }
    return terbaik;
}

void rekapPenjualan(const Menu daftar[], int jumlah) {
    int gelas = 0;
    long long omzet = 0;
    for (int i = 0; i < jumlah; i++) {
        gelas += daftar[i].terjual;
        omzet += static_cast<long long>(daftar[i].terjual) * daftar[i].harga;
    }
    cout << "Terjual " << gelas << " item, omzet Rp" << omzet << "\n";
    int p = cariTerlaris(daftar, jumlah);
    if (p != -1) {
        cout << "Terlaris: " << daftar[p].nama << " (" << daftar[p].terjual << ")\n";
    }
}

// Fitur tambahan dan berkas (Pertemuan 16)
void tulisLaporan(const Menu daftar[], int jumlah, string nama_berkas) {
    ofstream keluar(nama_berkas);
    if (!keluar.is_open()) {
        cout << "Laporan gagal dibuat.\n";
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        keluar << daftar[i].nama << ": terjual " << daftar[i].terjual << ", sisa " << daftar[i].stok << "\n";
    }
    int p = cariTerlaris(daftar, jumlah);
    if (p != -1) {
        keluar << "Terlaris: " << daftar[p].nama << "\n";
    }
    cout << "Laporan ditulis ke " << nama_berkas << ".\n";
}

// Format baris: harga stok terjual nama
int muatDaftar(Menu daftar[], string nama_berkas) {
    ifstream masuk(nama_berkas);
    if (!masuk.is_open()) {
        return 0;
    }
    int jumlah = 0;
    string baris;
    while (jumlah < MAKS && getline(masuk, baris)) {
        istringstream pecah(baris);
        Menu m;
        if (pecah >> m.harga >> m.stok >> m.terjual && getline(pecah >> ws, m.nama)
            && m.harga > 0 && m.stok >= 0 && m.terjual >= 0) {
            daftar[jumlah] = m;
            jumlah++;
        } else {
            cout << "Baris rusak dilewati: " << baris << "\n";
        }
    }
    return jumlah;
}

bool simpanDaftar(const Menu daftar[], int jumlah, string nama_berkas) {
    ofstream keluar(nama_berkas);
    if (!keluar.is_open()) {
        return false;
    }
    for (int i = 0; i < jumlah; i++) {
        keluar << daftar[i].harga << ' ' << daftar[i].stok << ' ' << daftar[i].terjual << ' '
               << daftar[i].nama << '\n';
    }
    return true;
}
