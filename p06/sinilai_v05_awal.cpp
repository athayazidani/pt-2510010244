// SiNilai v0.6: rekap nilai kelas dengan pemeriksaan masukan.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main()
{
    const double BOBOT_KEHADIRAN = 0.10, BOBOT_MINGGUAN = 0.45;
    const double BOBOT_UTS = 0.25, BOBOT_UAS = 0.20;

    int jumlah_mahasiswa = 0;
    cout << "=== SiNilai v0.6 ===\n";
    cout << "Banyak mahasiswa : ";
    cin >> jumlah_mahasiswa;
    while (cin.fail() || jumlah_mahasiswa < 1)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka minimal 1. Ulangi : ";
        cin >> jumlah_mahasiswa;
    }
    cin.ignore(1000, '\n');

    cout << fixed << setprecision(2);

    int jumlah_a = 0, jumlah_b = 0, jumlah_c = 0, jumlah_d = 0, jumlah_e = 0;
    int jumlah_lulus = 0;
    double total_nilai = 0;
    double nilai_tertinggi = -1;
    string nama_tertinggi;

    int nomor = 1;
    while (nomor <= jumlah_mahasiswa)
    {
        string nama, npm;
        double kehadiran = 0, mingguan = 0, uts = 0, uas = 0;
        bool nama_salah = true;

        cout << "\n[ Mahasiswa " << nomor << "/" << jumlah_mahasiswa << " ]\n";

        do
        {
            cout << "Nama      : ";
            getline(cin, nama);

            int huruf_ada = 0, angka_ada = 0;
            for (size_t i = 0; i < nama.length(); i++)
            {
                unsigned char c = nama[i];
                if (isalpha(c)) huruf_ada++;
                else if (isdigit(c)) angka_ada++;
            }

            nama_salah = huruf_ada == 0 || angka_ada > 0;
            if (nama_salah)
            {
                cout << "Nama wajib berisi huruf dan tanpa angka.\n";
            }
        } while (nama_salah);

        // Huruf setelah spasi (atau huruf pertama) dibuat kapital
        for (size_t i = 0; i < nama.length(); i++)
        {
            unsigned char c = nama[i];
            if (i == 0 || nama[i - 1] == ' ')
                nama[i] = toupper(c);
            else
                nama[i] = tolower(c);
        }

        cout << "NPM       : ";
        getline(cin, npm);

        cout << "Kehadiran : ";
        while (!(cin >> kehadiran) || kehadiran < 0 || kehadiran > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Isi 0 sampai 100 : ";
        }

        cout << "Mingguan  : ";
        while (!(cin >> mingguan) || mingguan < 0 || mingguan > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Isi 0 sampai 100 : ";
        }

        cout << "UTS       : ";
        while (!(cin >> uts) || uts < 0 || uts > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Isi 0 sampai 100 : ";
        }

        cout << "UAS       : ";
        while (!(cin >> uas) || uas < 0 || uas > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Isi 0 sampai 100 : ";
        }
        cin.ignore(1000, '\n');

        double nilai_akhir = BOBOT_KEHADIRAN * kehadiran + BOBOT_MINGGUAN * mingguan
                           + BOBOT_UTS * uts + BOBOT_UAS * uas;
        bool lulus = nilai_akhir >= 60;

        string huruf_mutu = nilai_akhir >= 80 ? "A"
                          : nilai_akhir >= 75 ? "B+"
                          : nilai_akhir >= 70 ? "B"
                          : nilai_akhir >= 65 ? "C+"
                          : nilai_akhir >= 60 ? "C"
                          : nilai_akhir >= 40 ? "D"
                                              : "E";

        cout << "  " << left << setw(20) << nama
             << right << setw(7) << nilai_akhir << "  "
             << left << setw(3) << huruf_mutu
             << (lulus ? "Lulus" : "Belum lulus") << "\n";

        switch (huruf_mutu[0])
        {
        case 'A': jumlah_a++; break;
        case 'B': jumlah_b++; break;
        case 'C': jumlah_c++; break;
        case 'D': jumlah_d++; break;
        default:  jumlah_e++; break;
        }

        total_nilai += nilai_akhir;
        if (lulus) jumlah_lulus++;
        if (nilai_akhir > nilai_tertinggi)
        {
            nilai_tertinggi = nilai_akhir;
            nama_tertinggi = nama;
        }
        nomor++;
    }

    cout << "\n=== Laporan Kelas ===\n"
         << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n"
         << "Lulus            : " << jumlah_lulus << "\n"
         << "Belum lulus      : " << jumlah_mahasiswa - jumlah_lulus << "\n"
         << "Rata-rata kelas  : " << total_nilai / jumlah_mahasiswa << "\n"
         << "Tertinggi        : " << nama_tertinggi << " (" << nilai_tertinggi << ")\n";

    cout << "\nSebaran huruf mutu:\n";
    for (char huruf = 'A'; huruf <= 'E'; huruf++)
    {
        int banyak = 0;
        if (huruf == 'A')      banyak = jumlah_a;
        else if (huruf == 'B') banyak = jumlah_b;
        else if (huruf == 'C') banyak = jumlah_c;
        else if (huruf == 'D') banyak = jumlah_d;
        else                   banyak = jumlah_e;

        cout << huruf << " | ";
        int cetak = 0;
        while (cetak < banyak)
        {
            cout << '#';
            cetak++;
        }
        cout << ' ' << banyak << "\n";
    }
    return 0;
}