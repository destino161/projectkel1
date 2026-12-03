#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Poligon {                    
    int wil; //id wilayah
    int awal, akhir; //buat titik batas di array bLat dan bLon
    double min_lat, max_lat, min_lon, max_lon; //menghitung titik ada di dalam kotak atau tidak
};
struct Titik { int lokasi, tanggal; double frp; };

const int MAX_WIL = 60, MAX_POLI = 200, MAX_BATAS = 7000, MAX_TITIK = 250000;

string nama[MAX_WIL], provinsi[MAX_WIL]; //daftar wilayah
Poligon poli[MAX_POLI];
double bLat[MAX_BATAS], bLon[MAX_BATAS]; //semua titik batas, berurutan
Titik titik[MAX_TITIK];
int hasil[MAX_TITIK]; //daftar nomor titik yang akan dicetak
int kunci[MAX_TITIK], urut[MAX_TITIK]; // kunci sorting & daftar indeks terurut
int jml_wil = 0, jml_poli = 0, jml_batas = 0, jml_titik = 0;
int urut_jenis = 0;                          //0 kosong, 1 lokasi, 2 tanggal, 3 frp

//buat pertukaran sorting
void swap(int &a, int &b){
    int temp = a;
    a = b;
    b = temp;
}

// quick sort
void quick_sort(int arr[], int first, int last, int size){
    int a = first, b = last, pivot;
    pivot = kunci[arr[(first + last) / 2]];
    do {
        while (kunci[arr[a]] < pivot) a++;
        while (kunci[arr[b]] > pivot) b--;
        if (a <= b){
            swap(arr[a], arr[b]);
            a++;
            b--;
        }
    } while (a <= b);
    if (first < b) quick_sort(arr, first, b, size);
    if (a < last) quick_sort(arr, a, last, size);
}

//sorting sesuai pilihan jenis, lokasi, tanggal, frp
void sorting(int jenis){
    if (urut_jenis == jenis) return;
    for (int i = 0; i < jml_titik; i++){
        if (jenis == 1) kunci[i] = titik[i].lokasi;
        else if (jenis == 2) kunci[i] = titik[i].tanggal;
        else kunci[i] = (int)(titik[i].frp * 100);
        urut[i] = i;
    }
    quick_sort(urut, 0, jml_titik - 1, jml_titik);
    urut_jenis = jenis;
}

//binary search di data terurut
int binary_search(int target){
    int kiri = 0;
    int kanan = jml_titik - 1;
    while (kiri <= kanan){
        int tengah = (kiri + kanan) / 2;
        if (kunci[urut[tengah]] == target){
            while (tengah > 0 && kunci[urut[tengah - 1]] == target) tengah--;
            return tengah;
        }
        if (kunci[urut[tengah]] < target) kiri = tengah + 1;
        else kanan = tengah - 1;
    }
    return -1;
}

//konversi koordinat ke wilayah
//cara konversinya adalah mencari apakah titik (lat, lon) terdapat pada margin poligon pada data csv batas_wilayah
bool di_dalam(double lat, double lon, Poligon &p){
    //cek apakah titik berada di dalam poligon
    if (lat < p.min_lat || lat > p.max_lat || lon < p.min_lon || lon > p.max_lon) return false;

    //cast  garis lurus ke timur dari titik, hitung berapa sisi batas yang terpotong
    //ganjil = di dalam, genap = di luar
    int potong = 0;
    for (int i = p.awal; i <= p.akhir; i++){
        int j = i + 1; //titik batas berikutnya
        if (i == p.akhir) j = p.awal; //titik terakhir nyambung ke titik pertama
        bool i_atas = bLat[i] > lat, j_atas = bLat[j] > lat;
        if (i_atas != j_atas){ // sisi i-j melewati ketinggian lat
            //posisi lon tempat sisi itu melewati ketinggian lat (garis lurus)
            double lon_potong = bLon[i] + (lat - bLat[i]) * (bLon[j] - bLon[i]) / (bLat[j] - bLat[i]);
            if (lon_potong > lon) potong++;  // potongannya di sebelah timur titik
        }
    }
    return potong % 2 == 1;
}

//koordinat -> nomor wilayah (-1 = di luar Kalimantan)
int konversi(double lat, double lon){
    int hasil = -1;
    double kecil = 1e18;
    for (int k = 0; k < jml_poli; k++){
        Poligon &p = poli[k];
        double luas = (p.max_lat - p.min_lat) * (p.max_lon - p.min_lon);

        //mengatasi duplikat data
        if (luas < kecil && di_dalam(lat, lon, p)){
            kecil = luas;
            hasil = p.wil;
        }
    }
    return hasil;
}


//pecah satu baris CSV menurut koma ke array kolom, hasil: jumlah kolom
int pecah(string baris, string kolom[]){
    int n = 1;
    kolom[0] = "";
    for (int i = 0; i < (int)baris.size(); i++){
        if (baris[i] == ',') kolom[n++] = "";
        else if (baris[i] != '\r') kolom[n - 1] += baris[i];
    }
    return n;
}

// "2026-09-01" -> 20260901
int tanggal_int(string s){
    return stoi(s.substr(0, 4) + s.substr(5, 2) + s.substr(8, 2));
}

bool baca_batas(string file_name){
    ifstream f(file_name);
    if (!f.is_open()) return false;
    string baris, kolom[20], kode_lama = "", ring_lama = "";
    getline(f, baris); //ambil header
    while (getline(f, baris)){
        if (pecah(baris, kolom) < 6) continue; //kode,kabupaten,provinsi,ring,lat,lon

        if (kolom[0] != kode_lama){ //wilayah baru
            nama[jml_wil] = kolom[1];
            provinsi[jml_wil] = kolom[2];
            jml_wil++;
            kode_lama = kolom[0];
            ring_lama = "";
        }
        if (kolom[3] != ring_lama){ //poligon baru
            ring_lama = kolom[3];
            poli[jml_poli].wil = jml_wil - 1;
            poli[jml_poli].awal = jml_batas;
            poli[jml_poli].min_lat = poli[jml_poli].min_lon = 1000;
            poli[jml_poli].max_lat = poli[jml_poli].max_lon = -1000;
            jml_poli++;
        }

        double lat = stod(kolom[4]), lon = stod(kolom[5]);
        bLat[jml_batas] = lat;
        bLon[jml_batas] = lon;
        Poligon &p = poli[jml_poli - 1];
        p.akhir = jml_batas;
        if (lat < p.min_lat) p.min_lat = lat;
        if (lat > p.max_lat) p.max_lat = lat;
        if (lon < p.min_lon) p.min_lon = lon;
        if (lon > p.max_lon) p.max_lon = lon;
        jml_batas++;
    }
    return true;
}

bool baca_firms(string file_name){
    ifstream f(file_name);
    if (!f.is_open()) return false;
    string baris, kolom[20];
    int total = 0;
    getline(f, baris); //ambil header
    while (getline(f, baris)){
        if (pecah(baris, kolom) < 13) continue;
        total++;
        int lokasi = konversi(stod(kolom[0]), stod(kolom[1])); //kolom 0 lat, 1 lon
        if (lokasi == -1) continue; //di luar kalimantan
        titik[jml_titik].lokasi = lokasi;
        titik[jml_titik].tanggal = tanggal_int(kolom[5]); //kolom 5 acq_date
        titik[jml_titik].frp = stod(kolom[12]); //kolom 12 frp
        jml_titik++;
    }
    cout << "Dibaca " << total << " titik, masuk Kalimantan " << jml_titik << "\n";
    return true;
}

//=====KUMPULAN FUNGSI MENU=====

int baca_int(){
    int x;
    while (!(cin >> x)){ cin.clear(); cin.ignore(10000, '\n'); cout << "Harus angka: "; }
    return x;
}

string spasi(string s, int lebar){
    while ((int)s.size() < lebar) s += " ";   // rapikan kolom
    return s;
}

string tanggal_teks(int t){       // 20260901 -> "2026-09-01"
    string s = to_string(t);
    return s.substr(0, 4) + "-" + s.substr(4, 2) + "-" + s.substr(6, 2);
}

// cetak titik sesuai urutan
void cetak(int jumlah){
    cout << "Tampilkan berapa baris? (0 = semua): ";
    int batas_baris = baca_int();
    int n = jumlah;
    if (batas_baris > 0 && batas_baris < n) n = batas_baris;

    cout << spasi("No", 8) << spasi("Tanggal", 12) << spasi("Kabupaten/Kota", 28)
         << spasi("Provinsi", 20) << "FRP\n";
    for (int i = 0; i < n; i++){
        Titik &t = titik[hasil[i]];
        cout << spasi(to_string(i + 1), 8) << spasi(tanggal_teks(t.tanggal), 12)
             << spasi(nama[t.lokasi], 28) << spasi(provinsi[t.lokasi], 20) << t.frp << "\n";
    }
    cout << "Menampilkan " << n << " dari " << jumlah << " data\n";
}

void menu_tampilkan(){
    for (int i = 0; i < jml_titik; i++) hasil[i] = i;
    cetak(jml_titik);
}

void menu_cari(){
    cout << "Cari berdasarkan: 1. Lokasi  2. Tanggal  0. Kembali\nPilih: ";
    int pilih = baca_int(), target = 0;
    if (pilih == 1){
        for (int i = 0; i < jml_wil; i++) cout << i + 1 << ". " << nama[i] << "\n";
        cout << "Nomor lokasi: ";
        target = baca_int() - 1;
        sorting(1);
    } else if (pilih == 2){
        cout << "Tanggal (tahun bulan hari, contoh 2026 9 15): ";
        int th = baca_int(), bl = baca_int(), tg = baca_int();
        target = th * 10000 + bl * 100 + tg;
        sorting(2);
    } else return;

    int pos = binary_search(target);
    if (pos == -1){ cout << "Data tidak ditemukan.\n"; return; }
    int jumlah = 0;
    while (pos < jml_titik && kunci[urut[pos]] == target) hasil[jumlah++] = urut[pos++];
    cout << "Ditemukan " << jumlah << " titik api.\n";
    cetak(jumlah);
}

void menu_urutkan(){
    cout << "Urutkan berdasarkan: 1. FRP  2. Tanggal  0. Kembali\nPilih: ";
    int pilih = baca_int();
    if (pilih != 1 && pilih != 2) return;
    cout << "1. Naik  2. Turun\nPilih: ";
    int arah = baca_int();

    sorting(pilih == 1 ? 3 : 2);

    for (int i = 0; i < jml_titik; i++) hasil[i] = (arah == 2) ? urut[jml_titik - 1 - i] : urut[i];
    cetak(jml_titik);
}

void menu_ranking(){
    int jumlah[MAX_WIL] = {0}, rank[MAX_WIL];
    for (int i = 0; i < jml_titik; i++) jumlah[titik[i].lokasi]++;
    for (int i = 0; i < jml_wil; i++){
        kunci[i] = jumlah[i]; //kunci dipinjam untuk sort ranking,
        rank[i] = i;
    }
    urut_jenis = 0; //jadi urutan lama harus dibuat ulang nanti
    quick_sort(rank, 0, jml_wil - 1, jml_wil);

    cout << "Top berapa lokasi? (1-" << jml_wil << "): ";
    int top = baca_int();
    if (top < 1) top = 1;
    if (top > jml_wil) top = jml_wil;
    cout << spasi("Rank", 7) << spasi("Kabupaten/Kota", 28) << spasi("Provinsi", 20) << "Jumlah\n";
    for (int r = 0; r < top; r++){
        int w = rank[jml_wil - 1 - r]; //dari jumlah terbesar
        cout << spasi(to_string(r + 1), 7) << spasi(nama[w], 28) << spasi(provinsi[w], 20) << jumlah[w] << "\n";
    }
}

int main(){
    
    cout << "Membaca file...\n";
    if (!baca_batas("batas_wilayah.csv") || !baca_firms("data_lokasi.csv")){
        cout << "File CSV tidak ditemukan.\n";
        return 1;
    }
        
    int pilih = -1;
    while (pilih != 0){
        cout << "\n==== MENU UTAMA ====\n"
             << "1. Tampilkan semua titik api\n"
             << "2. Cari data\n"
             << "3. Urutkan data\n"
             << "4. Ranking top-N lokasi\n"
             << "0. Selesai\n"
             << "Pilih: ";
        pilih = baca_int();

        if (pilih == 1) menu_tampilkan();
        else if (pilih == 2) menu_cari();
        else if (pilih == 3) menu_urutkan();
        else if (pilih == 4) menu_ranking();
    }
    return 0;
}