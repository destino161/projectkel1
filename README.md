**Program Searching dan Sorting Data Titik Api Kalimantan**

Dibuat sebuah program berbasis C++ untuk mengolah data titik api dari file `data_lokasi.csv` yang didapatkan melalui opensource NASA FIRMS. Program akan mengubah sistem koordinat menjadi nama wilayah dengan penyesuaian oleh file `batas_wilayah.csv` yang dibantu oleh AI penyusunan `.csv` nya

Program dirancang hanya menggunakan `iostream`, `fstream`, dan `string`, dengan struktur data array dan struct untuk penyimpanan setiap nilainya.

**Format Data**

`data_lokasi.csv` memiliki kolom berjumlah 14, tetapi hanya akan dipakai 4 kolom berupa `latitude`, `longitude`, `acq_date`, dan `frp`
- `latitude` dan `longitude` = koordinat
- `acq_date` = tanggal (2026-09-01)
- `frp` = Fire Radiative Power (semakin tinggi semakin bahaya)

'batas_wilayah.csv' memiliki kolom berjumlah 6 
- `kode`
- `kabupaten`
- `provinsi`
- `ring` = menandai bagian wilayah yang terpisah (misalnya pulau)
- `lat`
- `lon`

Setiap baris adalah satu titik batas. Setiap ring digambar sendiri sebagai satu poligon, sehingga tidak boleh disambung dengan ring lain.

**Struktur data**

`struct Poligon { int wil; int awal, akhir; double min_lat, max_lat, min_lon, max_lon; };`

`struct Titik   { int lokasi, tanggal; double frp; };`

- `Poligon`: satu bagian wilayah. `awal` dan `akhir` menunjuk posisi titik-titik batasnya di array `bLat` dan `bLon`. Empat nilai `min/max` membentuk "kotak" pembungkus poligon.
- `Titik`: satu titik api. lokasi adalah nomor wilayah hasil konversi, tanggal disimpan sebagai angka yyyymmdd (contoh 20260901) agar mudah dibandingkan.
- Semua data disimpan di array global berukuran tetap.

**ALUR PROGRAM**
1. `baca_batas` membaca batas wilayah dan menyuunnya menjadi poligon.
2. `baca_firms` membaca titik api. Setiap titiknya akan disesuaikan perhitungannya dan dikonversi ke nama wilayah. Karena pengambilan data dari NASA dilakukan secara manual dengan membuat poligon, terdapat wilayah yang tidak terhitung sebagai wilayah Kalimantan sehingga data ini dibuang
3. Menu ditampilkan secara berulang supaya pengguna tidak perlu `run` program berulang secara manual, dan pilih 0 untuk keluar dari program.

**Konversi Koordinat ke Wilayah**

Untuk konversi dilakukan melalui 2 fungsi utama `konversi` dan `di_dalam` yang secara garis besar:
1. Mengecek setiap kotak poligon. Jika sebuah titik berada di luar kotak, maka daerah poligon tersebut akan langsung dilewati
2. Buat "garis" ke kanan, jika titik berada di dalam kotak, hitung berapa sisi batas yang telah dipotong oleh garis lurus dari titik tersebut. Jika jumlah potongannya ganjil berarti tidak keluar dari kotak, maka titik berada didalam poligon. Sebaliknya jika jumlah titik adalah genap berarti di luar dari poligon.
3. Untuk poligon yang saling menumpuk seperti data wilayah Ketapang dan Kayong, akan dipilih kotak poligon yang paling terkecil.


**Sorting dan Searching**

Data `titik[]` tidak akan pernah dipindahkan, melainkan untuk pengurutan digunakan array `urut[]`, berdasarkan patokan nilai di array `kunci[]`
1. `kunci[i]` adalah nilai perbandingan milik `titik[i]`
2. `urut[]` berisi nomor titik, dimana setelah sorting, `urut[0]` adalah nomor titik dengan kunci terkecil.

Sehingga data bisa diurutkan tanpa merusak data aslinya
1. `quick_sort` mengurutkan data `urut[]` secara rekursif.
2. `binary_search` mencari nilai di `kunci` yang sudah terurut, memberikan hasil posisi pertama yang cocok dengan target yang mau dicari.

**MENU**

NOTE : Karena jumlah data yang sangat banyak, diberikan maknisme yang meminta user untuk memasukkan nilai jumlah banyaknya baris yang mau ditampilkan
1. Tampilkan semua titik api = mencetak seluruh data
2. Cari data = mencari berdasarkan lokasi atau tanggal (binary search)
3. Urutkan data = Mengurutkan berdasar FRP atau tanggal, naik, atau turun (quick sort)
4. Ranking top-N lokasi = Menampilkan kabupaten/kota dengan titik api terbanyak dengan N berarti jumlah lokasi yang mau ditampilkan

\0. Selesai = Keluar dari program
