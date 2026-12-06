#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <queue>
#include <iomanip>
#include <limits>
#include <climits>

using namespace std;

struct Paket {
    int id;
    string nama;
    string kategori;
    int harga;
};

vector<Paket> paket = {
    {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
    {202, "Camping Bukit Holbung", "Alam", 200000},
    {203, "Snorkeling Pulau Weh", "Alam", 350000},
    {204, "Sunrise Gunung Sibayak", "Alam", 175000},
    {205, "Wisata Danau Toba & Samosir", "Alam", 250000},
    {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
    {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
    {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
    {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
    {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},
    {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
    {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
    {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
    {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
    {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},
    {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
    {217, "Wahana Air Waterpark", "Hiburan", 100000},
    {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
    {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
    {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
};

void tampilPaket(vector<Paket> data) {
    cout << "\nData Paket Wisata\n";
    cout << left << setw(6) << "ID"
         << setw(40) << "Nama Paket"
         << setw(11) << "Kategori"
         << "Harga\n";

    for (int i = 0; i < (int)data.size(); i++) {
        cout << left << setw(6) << data[i].id
             << setw(40) << data[i].nama
             << setw(11) << data[i].kategori
             << "Rp " << data[i].harga << endl;
    }
}

void sortingPaket() {
    int pilihan;

    cout << "\nSorting Paket Wisata\n";
    cout << "1. Berdasarkan kategori\n";
    cout << "2. Harga termurah ke termahal\n";
    cout << "3. Harga termahal ke termurah\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    vector<Paket> data = paket;

    if (pilihan == 1) {
        sort(data.begin(), data.end(), [](Paket a, Paket b) {
            if (a.kategori != b.kategori)
                return a.kategori < b.kategori;
            return a.harga < b.harga;
        });
    } else if (pilihan == 2) {
        sort(data.begin(), data.end(), [](Paket a, Paket b) {
            return a.harga < b.harga;
        });
    } else if (pilihan == 3) {
        sort(data.begin(), data.end(), [](Paket a, Paket b) {
            return a.harga > b.harga;
        });
    } else {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    tampilPaket(data);
}