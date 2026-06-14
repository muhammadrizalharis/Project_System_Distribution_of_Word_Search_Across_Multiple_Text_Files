```
╔══════════════════════════════════════════════════════════════════╗
║   PEMBAGIAN PENCARIAN KATA PADA BANYAK FILE TEKS                ║
║   Menggunakan OpenMP Parallel Programming                        ║
║   Algoritma Pemrograman Paralel — Kelompok 2                    ║
╚══════════════════════════════════════════════════════════════════╝
```

---

## Anggota Kelompok 2

| No | Nama Lengkap | Peran |
|----|-------------|-------|
| 1 | **M. Taslim Januar** | Koordinator & Implementasi OpenMP |
| 2 | **AL-HIZRA** | Implementasi Sekuensial & Validasi |
| 3 | **Muhammad Rizal Haris** | Benchmark & Analisis Performa |
| 4 | **Muh. Iqbal Tawakkal** | Pengumpulan Data & File Uji |
| 5 | **Hamsah** | Debugging & Testing |
| 6 | **Wafiq Azizah** | Dokumentasi & Laporan |
| 7 | **Arsy Auliya Tihurua** | Visualisasi Hasil & Presentasi |

> **Mata Kuliah:** Algoritma Pemrograman Paralel
> **Topik Kelas:** OpenMP — Pembagian Pencarian Kata pada Banyak File Teks
> **Semester:** 6

---

## Daftar Isi

1. [Latar Belakang](#latar-belakang)
2. [Tujuan](#tujuan)
3. [Arsitektur Solusi](#arsitektur-solusi)
4. [Struktur Direktori](#struktur-direktori)
5. [Persyaratan Sistem](#persyaratan-sistem)
6. [Instalasi & Kompilasi](#instalasi--kompilasi)
7. [Cara Menjalankan](#cara-menjalankan)
8. [Penjelasan Program](#penjelasan-program)
9. [Contoh Output](#contoh-output)
10. [Konsep Teoritis](#konsep-teoritis)
11. [Analisis Performa](#analisis-performa)
12. [Troubleshooting](#troubleshooting)

---

## Latar Belakang

Di era informasi modern, kebutuhan untuk mencari kata atau frasa tertentu
di dalam ribuan bahkan jutaan file teks adalah hal yang sangat umum —
mulai dari mesin pencari, sistem log monitoring, hingga analisis dokumen
hukum. Ketika dilakukan secara **sekuensial** (satu per satu), proses ini
bisa memakan waktu yang sangat lama.

**Solusinya: Paralelisme.**

Dengan memanfaatkan banyak *core* prosesor secara bersamaan menggunakan
**OpenMP**, pekerjaan pencarian dapat dibagi ke banyak *thread* sehingga
waktu eksekusi berkurang drastis.

```
Sekuensial:  File1 → File2 → File3 → File4 → ... → FileN
             ←──────────────── waktu T ───────────────→

Paralel(4):  Thread1: File1 → File5 → File9  → ...
             Thread2: File2 → File6 → File10 → ...
             Thread3: File3 → File7 → ...
             Thread4: File4 → File8 → ...
             ←────── waktu ≈ T/4 ──────→
```

---

## Tujuan

- Mengimplementasikan pencarian kata paralel menggunakan **OpenMP** di C
- Membandingkan waktu eksekusi **sekuensial vs paralel**
- Mengukur **Speedup** dan **Efisiensi** dengan berbagai jumlah thread
- Memahami konsep *embarrassingly parallel problem*
- Menerapkan `schedule(dynamic)` untuk *load balancing* yang optimal

---

## Arsitektur Solusi

```
┌─────────────────────────────────────────────────────┐
│                   INPUT                             │
│  kata_kunci + direktori_data + jumlah_thread        │
└──────────────────────┬──────────────────────────────┘
                       │
                       ▼
┌─────────────────────────────────────────────────────┐
│            collect_files()                          │
│  Scan direktori → kumpulkan semua path .txt         │
└──────────────────────┬──────────────────────────────┘
                       │  file_list[0..N]
                       ▼
┌─────────────────────────────────────────────────────┐
│   #pragma omp parallel for schedule(dynamic, 1)     │
│   ┌──────────┐ ┌──────────┐ ┌──────────┐           │
│   │ Thread 0 │ │ Thread 1 │ │ Thread 2 │  ...       │
│   │ file[0]  │ │ file[1]  │ │ file[2]  │           │
│   │ file[4]  │ │ file[5]  │ │ file[6]  │           │
│   └────┬─────┘ └────┬─────┘ └────┬─────┘           │
│        └────────────┴────────────┘                  │
│                     │ results[i]                    │
└─────────────────────┬───────────────────────────────┘
                       │
                       ▼
┌─────────────────────────────────────────────────────┐
│            Agregasi & Output                        │
│  Cetak hasil + hitung speedup + simpan CSV          │
└─────────────────────────────────────────────────────┘
```

---

## Struktur Direktori

```
ALGORITMA_PEMROGRAMAN_PARALEL/
│
├── src/                            ← Kode sumber C
│   ├── parallel_search.c           ← Program utama (OpenMP paralel)
│   ├── sequential_search.c         ← Versi sekuensial (pembanding)
│   ├── benchmark.c                 ← Uji performa otomatis (1/2/4/8/16 thread)
│   └── Makefile                    ← Build script untuk Linux/WSL/Mac
│
├── data/                           ← File teks uji (10 artikel)
│   ├── artikel_01_komputasi_paralel.txt
│   ├── artikel_02_openmp_dasar.txt
│   ├── artikel_03_algoritma_pencarian.txt
│   ├── artikel_04_struktur_data.txt
│   ├── artikel_05_analisis_performa.txt
│   ├── artikel_06_sistem_operasi_thread.txt
│   ├── artikel_07_pemrosesan_file.txt
│   ├── artikel_08_bigdata_pencarian.txt
│   ├── artikel_09_pemrograman_c_paralel.txt
│   └── artikel_10_studi_kasus.txt
│
├── build/                          ← File executable hasil kompilasi
│   ├── sequential_search.exe
│   ├── parallel_search.exe
│   └── benchmark.exe
│
├── results/                        ← Output otomatis dalam format CSV
│   ├── hasil_sekuensial.csv
│   ├── hasil_paralel.csv
│   └── benchmark.csv
│
├── docs/                           ← Laporan teknis (PDF, DOCX)
│
├── compile.bat                     ← Kompilasi semua program (Windows)
├── run_demo.bat                    ← Demo lengkap sekali klik (Windows)
└── README.md                       ← Dokumentasi ini
```

---

## Persyaratan Sistem

| Komponen | Minimum | Direkomendasikan |
|----------|---------|-----------------|
| OS | Windows 7 / Ubuntu 18.04 | Windows 10/11 atau Ubuntu 22.04 |
| GCC | 4.9 (OpenMP 3.1) | 9.0+ (OpenMP 5.0) |
| RAM | 256 MB | 4 GB |
| CPU Core | 2 core | 4+ core |
| Storage | 10 MB | — |

**Cek versi GCC:**
```powershell
gcc --version
```

---

## Instalasi & Kompilasi

### Windows — MinGW-w64 (MSYS2)

Jika GCC belum terinstall, download MSYS2 dari https://www.msys2.org/ lalu:
```bash
pacman -S mingw-w64-x86_64-gcc
```

**Kompilasi semua program:**
```bat
compile.bat
```

Atau manual dari terminal:
```powershell
cd src

# Sekuensial (tanpa OpenMP)
gcc -O2 -Wall -o ..\build\sequential_search.exe sequential_search.c

# Paralel (dengan OpenMP)
gcc -O2 -Wall -fopenmp -o ..\build\parallel_search.exe parallel_search.c

# Benchmark
gcc -O2 -Wall -fopenmp -o ..\build\benchmark.exe benchmark.c
```

### Linux / WSL / Mac

```bash
# Install GCC (jika belum)
sudo apt install gcc          # Ubuntu/Debian
brew install gcc              # macOS

# Kompilasi
cd src
make

# Atau manual
make run_seq                  # langsung jalankan sekuensial
make run_par                  # langsung jalankan paralel
make benchmark                # langsung jalankan benchmark
```

---

## Cara Menjalankan

### Demo Otomatis (Windows — Paling Mudah)

Double-klik `run_demo.bat` atau dari terminal:
```powershell
.\run_demo.bat
```
Script ini akan: kompilasi → jalankan sekuensial → paralel → benchmark secara otomatis.

---

### Menjalankan Manual

> Semua perintah dijalankan dari folder `src\`

#### 1. Pencarian Sekuensial
```powershell
..\build\sequential_search.exe "openmp" ..\data
```

#### 2. Pencarian Paralel
```powershell
# Dengan 2 thread
..\build\parallel_search.exe "openmp" ..\data 2

# Dengan 4 thread
..\build\parallel_search.exe "openmp" ..\data 4

# Dengan 8 thread
..\build\parallel_search.exe "openmp" ..\data 8
```

#### 3. Benchmark Otomatis (semua konfigurasi thread)
```powershell
..\build\benchmark.exe "openmp" ..\data
```

---

### Referensi Kata Kunci yang Ada di Data

Kata-kata berikut dijamin ditemukan di file data:

| Kata Kunci | Estimasi Temuan |
|-----------|----------------|
| `openmp` | banyak (ada di hampir semua file) |
| `paralel` | sangat banyak |
| `thread` | banyak |
| `algoritma` | sedang |
| `speedup` | sedang |
| `memori` | sedang |
| `sekuensial` | sedang |
| `race` | sedikit |
| `cache` | sedikit |

---

### Parameter Lengkap

```
parallel_search.exe  <kata_kunci>  <direktori_data>  [jumlah_thread]
sequential_search.exe <kata_kunci>  <direktori_data>
benchmark.exe         <kata_kunci>  <direktori_data>
```

| Parameter | Tipe | Keterangan | Default |
|-----------|------|-----------|---------|
| `kata_kunci` | string | Kata yang dicari, **case-insensitive** | wajib |
| `direktori_data` | path | Folder berisi file `.txt` | wajib |
| `jumlah_thread` | integer | Jumlah thread OpenMP (1–64) | `4` |

---

## Penjelasan Program

### `parallel_search.c` — Program Utama

Inti dari program ini adalah satu baris direktif OpenMP:

```c
#pragma omp parallel for schedule(dynamic, 1) shared(results)
for (int i = 0; i < num_files; i++) {
    search_in_file(file_list[i], keyword, &results[i]);
}
```

**Mengapa `schedule(dynamic, 1)`?**

Karena ukuran setiap file `.txt` bisa berbeda-beda. Jika menggunakan
`schedule(static)`, thread yang kebagian file kecil akan selesai duluan
dan menganggur sementara thread lain masih berjuang memproses file besar.

Dengan `dynamic`, thread yang sudah selesai **langsung mengambil file
berikutnya** dari antrian — tidak ada thread yang menganggur.

```
static (buruk untuk file ukuran bervariasi):
  Thread 1: [File Besar 10MB ──────────────────]
  Thread 2: [Kecil][Kecil][Kecil] (menganggur →)

dynamic (optimal):
  Thread 1: [File Besar 10MB ──────────────────]
  Thread 2: [K][K][K][K][K][K][K][K][K][K][K]
```

**Thread Safety:** Setiap thread menulis ke `results[i]` dengan indeks
yang berbeda sehingga tidak ada *race condition* — ini pola yang aman.

---

### `sequential_search.c` — Pembanding

Versi ini memproses file **satu per satu** tanpa paralelisme, sebagai
*baseline* pengukuran. Algoritma pencarian identik dengan versi paralel
untuk memastikan perbandingan yang adil.

---

### `benchmark.c` — Pengukur Performa

Menjalankan pencarian sebanyak **3 kali** untuk setiap konfigurasi thread
(1, 2, 4, 8, 16) lalu menghitung rata-rata, kemudian menampilkan tabel:

```
Mode           Waktu (detik)   Speedup    Efisiensi
------------   --------------  ---------  ---------
Sekuensial     0.012500        1.000      1.000
Paralel (2)    0.006800        1.838      0.919
Paralel (4)    0.003700        3.378      0.845
Paralel (8)    0.002200        5.682      0.710
```

---

## Contoh Output

### Output `sequential_search.exe`

```
[INFO] Mode SEKUENSIAL (tanpa OpenMP)
[INFO] Memindai direktori: ..\data
[INFO] Ditemukan 10 file .txt
[INFO] Mencari kata "openmp"...

============================================================
  HASIL PENCARIAN SEKUENSIAL
============================================================
  Kata kunci    : "openmp"
  File diperiksa: 10
  File cocok    : 6
  Total temuan  : 40 baris
  Waktu eksekusi: 0.003120 detik
============================================================

  [FILE] ..\data\artikel_02_openmp_dasar.txt
         Ditemukan di 25 baris: 1, 3, 5, 8, ...

  [FILE] ..\data\artikel_05_analisis_performa.txt
         Ditemukan di 4 baris: 12, 28, 45, 60

[INFO] Hasil disimpan ke: ..\results\hasil_sekuensial.csv
```

### Output `benchmark.exe`

```
============================================================
  BENCHMARK: Sequential vs Parallel OpenMP
  Kata kunci : "openmp"  |  File : 10
============================================================
  Mode           Waktu (detik)   Speedup    Efisiensi
  ------------   --------------  ---------  ---------
  Sekuensial     0.003120        1.000      1.000
  Paralel (2)    0.001800        1.733      0.867
  Paralel (4)    0.001050        2.971      0.743
  Paralel (8)    0.000667        4.678      0.585
============================================================
  Total temuan: 40 baris
  Keterangan  : Speedup = T_seq / T_par
                Efisiensi = Speedup / jumlah_thread
============================================================
```

### File `results/benchmark.csv`

```csv
mode,threads,avg_time_seconds,speedup,efficiency
Sekuensial,1,0.003120,1.0000,1.0000
Paralel,2,0.001800,1.7333,0.8667
Paralel,4,0.001050,2.9714,0.7429
Paralel,8,0.000667,4.6787,0.5848
```

---

## Konsep Teoritis

### Embarrassingly Parallel Problem

Pencarian kata dalam banyak file adalah contoh klasik dari
**embarrassingly parallel problem** — masalah yang dapat dibagi menjadi
sub-tugas yang **sepenuhnya independen** satu sama lain.

Setiap file dapat diproses tanpa perlu berkomunikasi atau berbagi data
dengan thread lain (kecuali saat menulis hasil akhir). Ini adalah
kondisi terbaik untuk paralelisme.

---

### Hukum Amdahl

$$S(p) = \frac{1}{(1-f) + \frac{f}{p}}$$

Dimana:
- $S(p)$ = speedup dengan $p$ prosesor
- $f$ = proporsi kode yang dapat diparalelkan
- $p$ = jumlah prosesor/thread

Jika 95% kode dapat diparalelkan ($f = 0.95$):

| Thread (p) | Speedup Teoritis | Speedup Aktual (tipikal) |
|-----------|-----------------|------------------------|
| 1 | 1.00× | 1.00× |
| 2 | 1.90× | 1.75× |
| 4 | 3.48× | 3.00× |
| 8 | 5.93× | 5.00× |
| 16 | 8.97× | 6.50× |

> Penurunan dari teoritis disebabkan overhead I/O disk, thread creation, dan cache coherency.

---

### OpenMP Fork-Join Model

```
Master Thread
     │
     │  #pragma omp parallel
     ├──────────────────────────────┐
     │          FORK                │
     ▼          ▼          ▼        ▼
  Thread 0  Thread 1  Thread 2  Thread 3
  (cari      (cari      (cari      (cari
  file 0,4)  file 1,5)  file 2,6)  file 3,7)
     │          │          │        │
     └──────────┴──────────┴────────┘
                    JOIN
                     │
              Master mengumpulkan hasil
```

---

### Dynamic vs Static Scheduling

```c
// Static: iterasi dibagi merata di awal
#pragma omp parallel for schedule(static)

// Dynamic: thread ambil iterasi berikutnya saat selesai
#pragma omp parallel for schedule(dynamic, 1)

// Guided: blok makin kecil, baik untuk beban tidak seimbang
#pragma omp parallel for schedule(guided)
```

Untuk pencarian file dengan ukuran bervariasi, **`dynamic`** adalah pilihan terbaik.

---

## Analisis Performa

### Faktor yang Mempengaruhi Speedup

| Faktor | Dampak | Cara Mitigasi |
|--------|--------|--------------|
| I/O Disk | Bottleneck utama, membatasi speedup | Gunakan SSD, OS page cache |
| Thread Overhead | Overhead kecil untuk banyak file | Pastikan jumlah file >> jumlah thread |
| Cache Coherency | Minimal (tiap thread baca file berbeda) | Tidak diperlukan tindakan khusus |
| Load Imbalance | Jika ukuran file sangat bervariasi | Gunakan `schedule(dynamic)` |
| False Sharing | Minimal dalam desain ini | Indeks array berbeda per thread |

### Interpretasi Hasil Efisiensi

| Efisiensi | Interpretasi |
|-----------|-------------|
| > 0.9 | Sangat baik — hampir linear speedup |
| 0.7 – 0.9 | Baik — overhead masih terkendali |
| 0.5 – 0.7 | Cukup — ada bottleneck signifikan |
| < 0.5 | Kurang baik — overhead > manfaat paralelisme |

### Kapan Paralel Lebih Lambat dari Sekuensial?

Untuk **file sangat sedikit** (< 5 file) atau **file sangat kecil** (< 1KB),
overhead pembuatan thread OpenMP bisa lebih besar dari waktu pencarian itu sendiri.
Dalam kasus tersebut, versi sekuensial lebih efisien.

---

## Troubleshooting

### GCC tidak ditemukan
```
'gcc' is not recognized as an internal or external command
```
**Solusi:** Tambahkan path GCC ke environment variable PATH.
Contoh: `C:\msys64\mingw64\bin`

---

### OpenMP tidak berjalan (hanya 1 thread)
```
[INFO] Mencari kata "x" dengan 4 thread...
(tapi terasa lambat seperti 1 thread)
```
**Solusi:** Pastikan kompilasi menggunakan flag `-fopenmp`:
```powershell
gcc -fopenmp -o program.exe program.c
```

---

### Tidak ada file .txt ditemukan
```
[ERROR] Tidak ada file .txt di direktori: ..\data
```
**Solusi:** Pastikan path direktori benar. Gunakan path absolut jika perlu:
```powershell
..\build\parallel_search.exe "kata" "D:\DATA_RIZAL\...\data" 4
```

---

### Hasil paralel berbeda dari sekuensial
Ini tidak seharusnya terjadi. Jika terjadi, kemungkinan ada **race condition**.
Laporkan sebagai bug dan periksa apakah ada variabel shared yang tidak dilindungi.

---

## Referensi

1. Chapman, B., Jost, G., & Van Der Pas, R. (2008). *Using OpenMP: Portable Shared Memory Parallel Programming*. MIT Press.
2. OpenMP Architecture Review Board. (2021). *OpenMP Application Programming Interface Specification v5.2*. https://www.openmp.org/
3. Amdahl, G. M. (1967). Validity of the single processor approach to achieving large scale computing capabilities. *AFIPS Conference Proceedings*.
4. Pacheco, P. (2011). *An Introduction to Parallel Programming*. Morgan Kaufmann.
5. GCC OpenMP Documentation: https://gcc.gnu.org/onlinedocs/libgomp/

---

## Lisensi

Proyek ini dibuat untuk keperluan akademik — **Algoritma Pemrograman Paralel, Semester 6**.
Bebas digunakan dan dimodifikasi untuk tujuan pembelajaran.

---

> *"Parallelism is not a luxury, it is a necessity."*
> — setiap programmer yang pernah menunggu program sekuensial selesai berjalan.
