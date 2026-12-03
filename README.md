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
