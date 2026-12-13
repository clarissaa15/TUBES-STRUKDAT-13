# TUBES STRUKTUR DATA - KELOMPOK 13

## DATA PERGURUAN TINGGI

### Deskripsi
Project ini merupakan Tugas Besar mata kuliah Struktur Data dengan kasus nomor 13, yaitu Data Perguruan Tinggi.

Program ini dibuat menggunakan bahasa pemrograman C++ dengan menerapkan konsep Abstract Data Type (ADT) dan Multi Linked-List N-to-M Model 1. Aplikasi digunakan untuk mengelola data perguruan tinggi dan fakultas yang memiliki hubungan banyak-ke-banyak (N-to-M).

Satu perguruan tinggi dapat memiliki banyak fakultas, sedangkan satu fakultas dapat terhubung dengan beberapa perguruan tinggi tanpa menduplikasi data fakultas.

### Struktur Data
Struktur data yang digunakan dalam program ini:
- **List Parent (Perguruan Tinggi):** Double Linked List dengan metode insertFirst.
- **Sub-list Relasi:** Single Linked List dengan metode insertLast.
- **List Child (Fakultas):** Single Linked List dengan metode insertLast.
- **Model:** Multi Linked-List N-to-M Model 1.

### Fitur Program
1. Menambahkan data perguruan tinggi.
2. Menambahkan data fakultas.
3. Membuat relasi perguruan tinggi dengan fakultas.
4. Menghapus data perguruan tinggi beserta relasinya.
5. Menghapus data fakultas beserta seluruh relasi yang terhubung.
6. Menampilkan seluruh data perguruan tinggi beserta fakultasnya.
7. Menampilkan perguruan tinggi berdasarkan fakultas.
8. Menampilkan fakultas berdasarkan perguruan tinggi.
9. Menampilkan perguruan tinggi dengan jumlah fakultas terbanyak dan tersedikit.
10. Menampilkan daftar fakultas.

### Data Contoh
Program dilengkapi dengan data contoh yang terdiri dari:
- 5 data perguruan tinggi.
- 8 data fakultas.
- 15 data relasi perguruan tinggi dan fakultas.

Nama perguruan tinggi pada data contoh merupakan nama fiktif.

### Teknologi yang Digunakan
- Bahasa Pemrograman: C++
- IDE: Code::Blocks
- Standar C++: C++11

### Pengujian
Program telah diuji menggunakan skenario penambahan, penghapusan, pencarian, pembuatan relasi, serta penampilan data. Pengujian juga dilakukan menggunakan AddressSanitizer dan UndefinedBehaviorSanitizer untuk memeriksa kesalahan program dan kebocoran memori.

### Anggota Kelompok
1. [Nayla Salsabila Manurung] - [108092500051]
2. [Septina Rachel Clarissa] - [108092500041]

### Cara Menjalankan Program
1. Download seluruh file source code dari repository ini.
2. Buka Code::Blocks.
3. Buat project C++ baru.
4. Masukkan seluruh file `.cpp` dan `.h` ke dalam project.
5. Jalankan program menggunakan fitur Build and Run.
