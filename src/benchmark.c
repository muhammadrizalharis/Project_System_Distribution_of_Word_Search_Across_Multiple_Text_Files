/*
 * ============================================================
 *  KELOMPOK 2 - Benchmark: Perbandingan Waktu Eksekusi
 *  Sequential vs Parallel dengan berbagai jumlah thread
 * ============================================================
 *
 *  Program ini menjalankan pencarian sekuensial DAN paralel
 *  (1, 2, 4, 8 thread) lalu menghitung Speedup & Efisiensi.
 *
 *  Kompilasi : gcc -O2 -fopenmp -o benchmark benchmark.c
 *  Jalankan  : ./benchmark <kata_kunci> <direktori_data>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#ifdef _WIN32
  #include <windows.h>
  #include <io.h>
  #define PATH_SEP "\\"
#else
  #include <dirent.h>
  #define PATH_SEP "/"
#endif

#define MAX_LINE_LEN  2048
#define MAX_PATH_LEN  512
#define MAX_FILENAME  256
#define MAX_FILES     256
#define REPEAT        3    /* rata-rata dari 3 kali percobaan */

/* ---- Tipe data sederhana ---- */
typedef struct { char filename[MAX_PATH_LEN]; int match_count; } FileResult;

static int contains_keyword(const char *line, const char *keyword)
{
    char ll[MAX_LINE_LEN], lk[MAX_FILENAME];
    size_t i;
    for (i = 0; i < strlen(line) && i < MAX_LINE_LEN-1; i++) ll[i] = tolower((unsigned char)line[i]); ll[i] = 0;
    for (i = 0; i < strlen(keyword) && i < MAX_FILENAME-1; i++) lk[i] = tolower((unsigned char)keyword[i]); lk[i] = 0;
    return strstr(ll, lk) != NULL;
}

static int search_file(const char *path, const char *kw)
{
    FILE *fp = fopen(path, "r");
    char  line[MAX_LINE_LEN];
    int   count = 0;
    if (!fp) return 0;
    while (fgets(line, sizeof(line), fp)) if (contains_keyword(line, kw)) count++;
    fclose(fp);
    return count;
}

static int collect_files(const char *dir, char list[][MAX_PATH_LEN], int max)
{
    int n = 0;
#ifdef _WIN32
    WIN32_FIND_DATAA fd; HANDLE h; char pat[MAX_PATH_LEN];
    snprintf(pat, sizeof(pat), "%s\\*.txt", dir);
    h = FindFirstFileA(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    do { if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        snprintf(list[n++], MAX_PATH_LEN, "%s\\%s", dir, fd.cFileName);
        if (n >= max) break;
    }} while (FindNextFileA(h, &fd));
    FindClose(h);
#else
    DIR *dp = opendir(dir); struct dirent *e; size_t l;
    if (!dp) return 0;
    while ((e = readdir(dp)) && n < max) {
        l = strlen(e->d_name);
        if (l > 4 && !strcmp(e->d_name+l-4, ".txt")) {
            snprintf(list[n++], MAX_PATH_LEN, "%s/%s", dir, e->d_name);
        }
    }
    closedir(dp);
#endif
    return n;
}

/* ---- Jalankan pencarian dengan num_threads (0 = sequential) ---- */
static double run_search(const char *kw, char list[][MAX_PATH_LEN],
                          int nf, int threads, int *total_out)
{
    int total = 0;
    double t0 = omp_get_wtime();

    if (threads <= 1) {
        /* sequential */
        for (int i = 0; i < nf; i++) total += search_file(list[i], kw);
    } else {
        omp_set_num_threads(threads);
        #pragma omp parallel for schedule(dynamic,1) reduction(+:total)
        for (int i = 0; i < nf; i++) total += search_file(list[i], kw);
    }

    double elapsed = omp_get_wtime() - t0;
    if (total_out) *total_out = total;
    return elapsed;
}

int main(int argc, char *argv[])
{
    char kw[MAX_FILENAME], dir[MAX_PATH_LEN];
    static char list[MAX_FILES][MAX_PATH_LEN];
    int nf;

    if (argc < 3) {
        fprintf(stderr, "Penggunaan: %s <kata_kunci> <direktori_data>\n", argv[0]);
        return 1;
    }
    strncpy(kw, argv[1], sizeof(kw)-1);
    strncpy(dir, argv[2], sizeof(dir)-1);

    nf = collect_files(dir, list, MAX_FILES);
    if (nf == 0) { fprintf(stderr, "Tidak ada file .txt di: %s\n", dir); return 1; }

    printf("\n");
    printf("============================================================\n");
    printf("  BENCHMARK: Sequential vs Parallel OpenMP\n");
    printf("  Kata kunci : \"%s\"  |  File : %d\n", kw, nf);
    printf("============================================================\n");
    printf("  %-12s  %-14s  %-10s  %-10s\n",
           "Mode", "Waktu (detik)", "Speedup", "Efisiensi");
    printf("  %-12s  %-14s  %-10s  %-10s\n",
           "------------", "--------------", "----------", "----------");

    /* Warmup */
    run_search(kw, list, nf, 1, NULL);

    /* Sequential */
    double t_seq = 0;
    int result_count = 0;
    for (int r = 0; r < REPEAT; r++) t_seq += run_search(kw, list, nf, 1, &result_count);
    t_seq /= REPEAT;

    printf("  %-12s  %-14.6f  %-10.3f  %-10.3f\n",
           "Sekuensial", t_seq, 1.0, 1.0);

    /* Parallel dengan berbagai jumlah thread */
    int thread_counts[] = {2, 4, 8, 16};
    int max_phys = omp_get_max_threads();

    for (int t = 0; t < 4; t++) {
        int tc = thread_counts[t];
        if (tc > max_phys * 2) break;

        double t_par = 0;
        for (int r = 0; r < REPEAT; r++)
            t_par += run_search(kw, list, nf, tc, NULL);
        t_par /= REPEAT;

        double speedup    = t_seq / t_par;
        double efficiency = speedup / tc;

        char label[32];
        snprintf(label, sizeof(label), "Paralel (%d thr)", tc);
        printf("  %-12s  %-14.6f  %-10.3f  %-10.3f\n",
               label, t_par, speedup, efficiency);
    }

    printf("============================================================\n");
    printf("  Total temuan: %d baris\n", result_count);
    printf("  Keterangan  : Speedup = T_seq / T_par\n");
    printf("                Efisiensi = Speedup / jumlah_thread\n");
    printf("============================================================\n\n");

    /* Simpan ke CSV */
    char csv_path[MAX_PATH_LEN];
    snprintf(csv_path, sizeof(csv_path), "..%sresults%sbenchmark.csv", PATH_SEP, PATH_SEP);
    FILE *fp = fopen(csv_path, "w");
    if (fp) {
        fprintf(fp, "mode,threads,avg_time_seconds,speedup,efficiency\n");
        fprintf(fp, "Sekuensial,1,%.6f,1.000,1.000\n", t_seq);
        for (int t = 0; t < 4; t++) {
            int tc = thread_counts[t];
            if (tc > max_phys * 2) break;
            double t_par = 0;
            for (int r = 0; r < REPEAT; r++)
                t_par += run_search(kw, list, nf, tc, NULL);
            t_par /= REPEAT;
            fprintf(fp, "Paralel,%d,%.6f,%.4f,%.4f\n",
                    tc, t_par, t_seq/t_par, (t_seq/t_par)/tc);
        }
        fclose(fp);
        printf("[INFO] Data benchmark disimpan ke: %s\n\n", csv_path);
    }

    return 0;
}
