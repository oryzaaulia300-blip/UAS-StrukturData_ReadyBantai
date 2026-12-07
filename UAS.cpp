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

unordered_map<int, Paket> hashPaket;

void buatHashPaket() {
    for (auto p : paket) {
        hashPaket[p.id] = p;
    }
}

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

void cariIDPaket() {
    int id;

    cout << "\nMasukkan ID paket: ";
    cin >> id;

    if (hashPaket.find(id) != hashPaket.end()) {
        Paket p = hashPaket[id];

        cout << "\nPaket ditemukan!\n";
        cout << "ID       : " << p.id << endl;
        cout << "Nama     : " << p.nama << endl;
        cout << "Kategori : " << p.kategori << endl;
        cout << "Harga    : Rp " << p.harga << endl;
    }
    else {
        cout << "Paket tidak ditemukan.\n";
    }
}

void searchingPaket() {
    int pilihan;

    cout << "\n=== PENCARIAN PAKET WISATA ===\n";
    cout << "1. Berdasarkan nama (Linear Search)\n";
    cout << "2. Berdasarkan harga (Binary Search)\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    if (pilihan == 1) {
        string nama;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Masukkan nama destinasi: ";
        getline(cin, nama);

        bool ditemukan = false;

        for (auto p : paket) {
            if (p.nama.find(nama) != string::npos) {
                cout << "\nID: " << p.id
                     << " | " << p.nama
                     << " | Rp " << p.harga << endl;
                ditemukan = true;
            }
        }

        if (!ditemukan)
            cout << "Paket tidak ditemukan.\n";
    }
    else if (pilihan == 2) {
        int harga;
        cout << "Masukkan harga paket: Rp ";
        cin >> harga;

        vector<Paket> data = paket;

        sort(data.begin(), data.end(), [](Paket a, Paket b) {
            return a.harga < b.harga;
        });

        int kiri = 0;
        int kanan = data.size() - 1;
        int tengah;
        bool ditemukan = false;

        while (kiri <= kanan) {
            tengah = (kiri + kanan) / 2;

            if (data[tengah].harga == harga) {
                int i = tengah;

                while (i >= 0 && data[i].harga == harga)
                    i--;

                i++;

                while (i < (int)data.size() && data[i].harga == harga) {
                    cout << "\nID: " << data[i].id
                         << " | " << data[i].nama
                         << " | Rp " << data[i].harga << endl;

                    ditemukan = true;
                    i++;
                }

                break;
            }
            else if (data[tengah].harga < harga) {
                kiri = tengah + 1;
            }
            else {
                kanan = tengah - 1;
            }
        }

        if (!ditemukan)
            cout << "Paket tidak ditemukan.\n";
    }
    else {
        cout << "Pilihan tidak valid!\n";
    }
}

struct Booking {
    int idBooking;
    vector<Paket> daftarPaket;
    int total;
};

unordered_map<int, Booking> riwayatBooking;
vector<Paket> keranjang;
int nomorBooking = 1001;

void tambahKeranjang() {
    int id;
    cout << "\nMasukkan ID paket: ";
    cin >> id;

    if (hashPaket.find(id) == hashPaket.end()) {
        cout << "ID paket tidak ditemukan.\n";
        return;
    }

    keranjang.push_back(hashPaket[id]);
    cout << "Paket berhasil ditambahkan.\n";
}

void tampilKeranjang() {
    if (keranjang.empty()) {
        cout << "\nKeranjang masih kosong.\n";
        return;
    }

    int total = 0;
    cout << "\nKeranjang Booking:\n";

    for (int i = 0; i < (int)keranjang.size(); i++) {
        cout << i + 1 << ". " << keranjang[i].nama << " - Rp " << keranjang[i].harga << endl;
        total += keranjang[i].harga;
    }

    cout << "Total: Rp " << total << endl;
}

void hapusKeranjang() {
    tampilKeranjang();

    if (keranjang.empty()) {
        return;
    }

    int nomor;
    cout << "Nomor paket yang dihapus: ";
    cin >> nomor;

    if (nomor < 1 || nomor > (int)keranjang.size()) {
        cout << "Nomor tidak valid.\n";
        return;
    }

    keranjang.erase(keranjang.begin() + nomor - 1);
    cout << "Paket berhasil dihapus.\n";
}

void checkout() {
    if (keranjang.empty()) {
        cout << "Keranjang masih kosong.\n";
        return;
    }

    Booking b;
    b.idBooking = nomorBooking++;
    b.daftarPaket = keranjang;
    b.total = 0;

    for (int i = 0; i < (int)keranjang.size(); i++) {
        b.total += keranjang[i].harga;
    }

    riwayatBooking[b.idBooking] = b;

    cout << "\nCheckout berhasil.\n";
    cout << "ID Booking : " << b.idBooking << endl;
    cout << "Total Bayar: Rp " << b.total << endl;

    keranjang.clear();
}

void cariRiwayat() {
    int id;
    cout << "\nMasukkan ID Booking: ";
    cin >> id;

    if (riwayatBooking.find(id) == riwayatBooking.end()) {
        cout << "Riwayat tidak ditemukan.\n";
        return;
    }

    Booking b = riwayatBooking[id];

    cout << "\nDetail Riwayat Booking\n";
    cout << "ID Booking: " << b.idBooking << endl;

    for (int i = 0; i < (int)b.daftarPaket.size(); i++) {
        cout << "- " << b.daftarPaket[i].nama << " (Rp " << b.daftarPaket[i].harga << ")\n";
    }

    cout << "Total: Rp " << b.total << endl;
}

void menuBooking() {
    int pilih;

    do {
        cout << "\nMenu Booking\n";
        cout << "1. Tambah paket ke keranjang\n";
        cout << "2. Lihat keranjang\n";
        cout << "3. Hapus paket\n";
        cout << "4. Checkout\n";
        cout << "5. Cari riwayat booking\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        cin >> pilih;

        switch (pilih) {
            case 1: tambahKeranjang(); break;
            case 2: tampilKeranjang(); break;
            case 3: hapusKeranjang(); break;
            case 4: checkout(); break;
            case 5: cariRiwayat(); break;
            case 0: break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}

const int N = 10;
vector<pair<int, int>> graph[N];

void tambahEdge(int u, int v, int w) {
    graph[u].push_back({v, w});
    graph[v].push_back({u, w});
}

void buatGraph() {
    tambahEdge(0, 1, 5);
    tambahEdge(0, 4, 7);
    tambahEdge(0, 2, 3);
    tambahEdge(1, 3, 4);
    tambahEdge(1, 5, 6);
    tambahEdge(3, 7, 8);
    tambahEdge(3, 5, 3);
    tambahEdge(5, 7, 4);
    tambahEdge(5, 9, 7);
    tambahEdge(7, 9, 2);
    tambahEdge(4, 2, 2);
    tambahEdge(4, 6, 5);
    tambahEdge(4, 8, 6);
    tambahEdge(2, 6, 9);
    tambahEdge(6, 8, 3);
    tambahEdge(8, 9, 5);
}

void BFS(int awal) {
    bool visited[N] = {false};
    queue<int> q;

    visited[awal] = true;
    q.push(awal);

    cout << "Urutan BFS: ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        vector<pair<int, int>> tetangga = graph[u];
        sort(tetangga.begin(), tetangga.end());

        for (int i = 0; i < (int)tetangga.size(); i++) {
            int v = tetangga[i].first;
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    cout << endl;
}

void DFSUtil(int u, bool visited[]) {
    visited[u] = true;
    cout << u << " ";

    vector<pair<int, int>> tetangga = graph[u];
    sort(tetangga.begin(), tetangga.end());

    for (int i = 0; i < (int)tetangga.size(); i++) {
        int v = tetangga[i].first;
        if (!visited[v]) {
            DFSUtil(v, visited);
        }
    }
}

void DFS(int awal) {
    bool visited[N] = {false};
    cout << "Urutan DFS: ";
    DFSUtil(awal, visited);
    cout << endl;
}

void simulasiTraversal() {
    cout << "\nSimulasi BFS & DFS (Titik awal: 0)\n";
    BFS(0);
    DFS(0);
}
