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

unordered_map<int, Paket> hashPaket;

string toLower(string teks) {
    for (int i = 0; i < (int)teks.size(); i++) {
        teks[i] = tolower((unsigned char)teks[i]);
    }
    return teks;
}

void buatHashPaket() {
    for (int i = 0; i < (int)paket.size(); i++) {
        hashPaket[paket[i].id] = paket[i];
    }
}

void cariIDPaket() {
    int id;

    cout << "\nMasukkan ID paket: ";
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input ID harus berupa angka.\n";
        return;
    }

    if (hashPaket.find(id) != hashPaket.end()) {
        Paket p = hashPaket[id];
        cout << "\nPaket ditemukan:\n";
        cout << "ID       : " << p.id << endl;
        cout << "Nama     : " << p.nama << endl;
        cout << "Kategori : " << p.kategori << endl;
        cout << "Harga    : Rp " << p.harga << endl;
    } else {
        cout << "Paket tidak ditemukan.\n";
    }
}

void searchingPaket() {
    int pilihan;

    cout << "\nPencarian Paket Wisata\n";
    cout << "1. Berdasarkan nama (Linear Search)\n";
    cout << "2. Berdasarkan kisaran harga (Binary Search)\n";
    cout << "Pilihan: ";

    if (!(cin >> pilihan)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Pilihan harus berupa angka.\n";
        return;
    }

    if (pilihan == 1) {
        string nama;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Masukkan nama destinasi: ";
        getline(cin, nama);

        if (nama.empty()) {
            cout << "Kata kunci pencarian tidak boleh kosong.\n";
            return;
        }

        string kataKunci = toLower(nama);
        bool ketemu = false;

        for (int i = 0; i < (int)paket.size(); i++) {
            if (toLower(paket[i].nama).find(kataKunci) != string::npos) {
                cout << paket[i].id << " - " << paket[i].nama << " (Rp " << paket[i].harga << ")\n";
                ketemu = true;
            }
        }

        if (!ketemu) {
            cout << "Paket tidak ditemukan.\n";
        }
    } else if (pilihan == 2) {
        int hargaMin, hargaMax;
        cout << "Masukkan harga minimum: Rp ";
        if (!(cin >> hargaMin)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Harga harus berupa angka.\n";
            return;
        }

        cout << "Masukkan harga maksimum: Rp ";
        if (!(cin >> hargaMax)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Harga harus berupa angka.\n";
            return;
        }

        if (hargaMin > hargaMax) {
            cout << "Harga minimum tidak boleh lebih besar dari harga maksimum.\n";
            return;
        }

        vector<Paket> data = paket;

        sort(data.begin(), data.end(), [](Paket a, Paket b) {
            return a.harga < b.harga;
        });

        int kiri = 0;
        int kanan = (int)data.size() - 1;
        int awal = (int)data.size();

        while (kiri <= kanan) {
            int tengah = kiri + (kanan - kiri) / 2;

            if (data[tengah].harga >= hargaMin) {
                awal = tengah;
                kanan = tengah - 1;
            } else {
                kiri = tengah + 1;
            }
        }

        bool ketemu = false;
        for (int i = awal; i < (int)data.size() && data[i].harga <= hargaMax; i++) {
            cout << data[i].id << " - " << data[i].nama << " (Rp " << data[i].harga << ")\n";
            ketemu = true;
        }

        if (!ketemu) {
            cout << "Tidak ada paket dalam kisaran harga tersebut.\n";
        }
    } else {
        cout << "Pilihan tidak valid.\n";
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

void dijkstra(int tujuan) {
    int dist[N];
    int parent[N];
    bool visited[N] = {false};

    for (int i = 0; i < N; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }

    dist[0] = 0;

    for (int i = 0; i < N; i++) {
        int u = -1;

        for (int j = 0; j < N; j++) {
            if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                u = j;
            }
        }

        if (u == -1 || dist[u] == INT_MAX)
            break;

        visited[u] = true;

        for (auto edge : graph[u]) {
            int v = edge.first;
            int w = edge.second;

            if (!visited[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
            }
        }
    }

    if (dist[tujuan] == INT_MAX) {
        cout << "Rute tidak ditemukan.\n";
        return;
    }

    vector<int> rute;
    int sekarang = tujuan;

    while (sekarang != -1) {
        rute.push_back(sekarang);
        sekarang = parent[sekarang];
    }

    reverse(rute.begin(), rute.end());

    cout << "\nRute terpendek: ";

    for (int i = 0; i < (int)rute.size(); i++) {
        cout << rute[i];

        if (i < (int)rute.size() - 1)
            cout << " -> ";
    }

    int biaya = dist[tujuan] * 3500;

    cout << "\nTotal jarak: " << dist[tujuan] << " km";
    cout << "\nBiaya transportasi: Rp " << biaya << endl;
}

void menuDijkstra() {
    int tujuan;

    cout << "\nDaftar Titik Wisata\n";

    for (int i = 0; i < N; i++) {
        cout << "Titik " << i << endl;
    }

    cout << "\nTitik awal: 0";
    cout << "\nMasukkan titik tujuan (1-9): ";
    cin >> tujuan;

    if (tujuan < 1 || tujuan >= N) {
        cout << "Titik tujuan tidak valid.\n";
        return;
    }

    dijkstra(tujuan);
}

void primMST() {
    int parent[N];
    int key[N];
    bool mstSet[N] = {false};

    for (int i = 0; i < N; i++) {
        key[i] = INT_MAX;
        parent[i] = -1;
    }

    key[0] = 0;

    for (int count = 0; count < N - 1; count++) {
        int u = -1;

        for (int v = 0; v < N; v++) {
            if (!mstSet[v] && (u == -1 || key[v] < key[u])) {
                u = v;
            }
        }

        if (u == -1 || key[u] == INT_MAX)
            break;

        mstSet[u] = true;

        for (auto edge : graph[u]) {
            int v = edge.first;
            int w = edge.second;

            if (!mstSet[v] && w < key[v]) {
                parent[v] = u;
                key[v] = w;
            }
        }
    }

    int totalJarak = 0;
    int jumlahJalur = 0;

    cout << "\nJalur Shuttle Minimum\n";

    for (int i = 1; i < N; i++) {
        if (parent[i] != -1) {
            cout << parent[i] << " - " << i
                 << " : " << key[i] << " km\n";

            totalJarak += key[i];
            jumlahJalur++;
        }
    }

    cout << "\nJumlah titik: " << N;
    cout << "\nJumlah jalur: " << jumlahJalur;
    cout << "\nTotal jarak MST: " << totalJarak << " km\n";
}

int main() {
    system("cls");
    buatHashPaket();
    buatGraph();

    int pilihan;

    do {
        cout << "\n===== SISTEM PAKET WISATA =====\n";
        cout << "1. Sorting Paket Wisata\n";
        cout << "2. Cari ID Paket (Hashing)\n";
        cout << "3. Searching Paket Wisata\n";
        cout << "4. Menu Booking\n";
        cout << "5. Simulasi BFS dan DFS\n";
        cout << "6. Rute Terpendek (Dijkstra)\n";
        cout << "7. Jalur Shuttle Minimum (Prim MST)\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                sortingPaket();
                break;
            case 2:
                cariIDPaket();
                break;
            case 3:
                searchingPaket();
                break;
            case 4:
                menuBooking();
                break;
            case 5:
                simulasiTraversal();
                break;
            case 6:
                menuDijkstra();
                break;
            case 7:
                primMST();
                break;
            case 0:
                cout << "Terima kasih.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}