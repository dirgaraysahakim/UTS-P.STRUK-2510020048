// UTS Praktikum Paket D: Laundry Kampus.
// Lengkapi TODO 1 sampai TODO 6 sesuai lembar soal.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main() {
    const int HARGA_RINGAN = 8000;
    const int HARGA_SEDANG = 7000;
    const int HARGA_BERAT = 6000;
    const int BATAS_RINGAN = 3;
    const int BATAS_SEDANG = 10;
    const int MAKS_BERAT = 50;
    const int BIAYA_EKSPRES = 5000;

    int jumlah = 0;
    cout << "=== Laundry Kampus ===\n";
    cout << "Jumlah pesanan: ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 1) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat paling sedikit 1. Jumlah pesanan: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');

    cout << fixed << setprecision(2);

    int total_berat = 0;
    int total_pendapatan = 0;
    int banyak_ringan = 0;
    int banyak_sedang = 0;
    int banyak_berat = 0;
    int biaya_terbesar = -1;
    string nama_terbesar;

    for (int i = 1; i <= jumlah; i++) {
        string nama;
        int berat = 0;
        char ekspres = ' ';

        cout << "\n--- Pesanan ke-" << i << " dari " << jumlah << " ---\n";

        bool nama_sah = false;
        while (!nama_sah) {
            cout << "Nama pelanggan : ";
            getline(cin, nama);

            bool kosong = true;
            bool ada_angka = false;
            for (char huruf : nama) {
                unsigned char karakter = static_cast<unsigned char>(huruf);
                if (!isspace(karakter)) {
                    kosong = false;
                }
                if (isdigit(karakter)) {
                    ada_angka = true;
                }
            }
            if (kosong) {
                cout << "Nama tidak boleh kosong.\n";
            } else if (ada_angka) {
                cout << "Nama tidak boleh mengandung angka.\n";
            } else {
                nama_sah = true;
            }
        }

        bool awal_kata = true;
        for (char &huruf : nama) {
            unsigned char karakter = static_cast<unsigned char>(huruf);
            if (isspace(karakter)) {
                awal_kata = true;
            } else if (awal_kata) {
                huruf = static_cast<char>(toupper(karakter));
                awal_kata = false;
            } else {
                huruf = static_cast<char>(tolower(karakter));
            }
        }

        cout << "Berat (kg, 1-" << MAKS_BERAT << "): ";
        cin >> berat;
        while (cin.fail() || berat < 1 || berat > MAKS_BERAT) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Harus bilangan bulat 1 sampai 50. Berat (kg): ";
            cin >> berat;
        }

        cout << "Ekspres (Y/T): ";
        cin >> ekspres;
        ekspres = static_cast<char>(toupper(static_cast<unsigned char>(ekspres)));
        while (ekspres != 'Y' && ekspres != 'T') {
            cin.ignore(1000, '\n');
            cout << "Hanya Y atau T. Ekspres (Y/T): ";
            cin >> ekspres;
            ekspres = static_cast<char>(toupper(static_cast<unsigned char>(ekspres)));
        }
        cin.ignore(1000, '\n');

        int harga_per_kg = 0;
        if (berat <= BATAS_RINGAN) {
            harga_per_kg = HARGA_RINGAN;
            banyak_ringan++;
        } else if (berat <= BATAS_SEDANG) {
            harga_per_kg = HARGA_SEDANG;
            banyak_sedang++;
        } else {
            harga_per_kg = HARGA_BERAT;
            banyak_berat++;
        }

        int biaya = berat * harga_per_kg;
        if (ekspres == 'Y') {
            biaya += BIAYA_EKSPRES;
        }

        cout << "  " << left << setw(16) << nama << right << setw(4) << berat << " kg";
        if (ekspres == 'Y') {
            cout << setw(9) << "Ekspres";
        } else {
            cout << setw(9) << "Biasa";
        }
        cout << setw(9) << biaya << "\n";

        total_berat += berat;
        total_pendapatan += biaya;
        if (biaya > biaya_terbesar) {
            biaya_terbesar = biaya;
            nama_terbesar = nama;
        }
    }

    cout << "\n=== Rekap Hari Ini ===\n";
    cout << "Jumlah pesanan   : " << jumlah << "\n";
    cout << "Total berat (kg) : " << total_berat << "\n";
    cout << "Total pendapatan : " << total_pendapatan << "\n";
    cout << "Rata-rata berat  : " << static_cast<double>(total_berat) / jumlah << "\n";
    cout << "Terbesar         : " << nama_terbesar << " (" << biaya_terbesar << ")\n";

    cout << "\nSebaran ukuran pesanan:\n";
    const string kategori[] = {"Ringan", "Sedang", "Berat"};
    const int jumlah_kategori[] = {banyak_ringan, banyak_sedang, banyak_berat};
    for (int i = 0; i < 3; i++) {
        cout << left << setw(7) << kategori[i] << "| ";
        for (int j = 0; j < jumlah_kategori[i]; j++) {
            cout << "#";
        }
        cout << " " << jumlah_kategori[i] << "\n";
    }

    return 0;
}