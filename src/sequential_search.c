/*
 * ============================================================
 *  KELOMPOK 2 - Algoritma Pemrograman Paralel
 *  Topik   : Pembagian Pencarian Kata pada Banyak File Teks
 *  Metode  : Sequential Word Search (versi pembanding)
 * ============================================================
 *
 *  Kompilasi : gcc -O2 -o sequential_search sequential_search.c
 *  Jalankan  : ./sequential_search <kata_kunci> <dir_data>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
  #include <windows.h>
  #include <io.h>
  #define PATH_SEP "\\"
  #define MAX_FILES 256
#else
  #include <dirent.h>
  #define PATH_SEP "/"
  #define MAX_FILES 256
#endif

#define MAX_LINE_LEN  2048
#define MAX_PATH_LEN  512
#define MAX_FILENAME  256

typedef struct {
    char filename[MAX_PATH_LEN];
    int  match_count;
    int  line_numbers[1024];
    int  line_count;
} SearchResult;

typedef struct {
    int    total_files_searched;
    int    total_files_matched;
    int    total_matches;
    double elapsed_time;
} Summary;

/* ---- Timer portable ---- */
static double get_time_seconds(void)
{
#ifdef _WIN32
    LARGE_INTEGER freq, count;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&count);
    return (double)count.QuadPart / (double)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
#endif
}

static int contains_keyword(const char *line, const char *keyword)
{
    char lower_line[MAX_LINE_LEN];
    char lower_key[MAX_FILENAME];
    size_t i;

    for (i = 0; i < strlen(line) && i < MAX_LINE_LEN - 1; i++)
        lower_line[i] = (char)tolower((unsigned char)line[i]);
    lower_line[i] = '\0';

    for (i = 0; i < strlen(keyword) && i < MAX_FILENAME - 1; i++)
        lower_key[i] = (char)tolower((unsigned char)keyword[i]);
    lower_key[i] = '\0';

    return (strstr(lower_line, lower_key) != NULL);
}

static void search_in_file(const char *filepath,
                            const char *keyword,
                            SearchResult *result)
{
    FILE *fp;
    char  line[MAX_LINE_LEN];
    int   line_number = 0;

    strncpy(result->filename, filepath, MAX_PATH_LEN - 1);
    result->match_count = 0;
    result->line_count  = 0;

    fp = fopen(filepath, "r");
    if (!fp) { result->match_count = -1; return; }

    while (fgets(line, sizeof(line), fp)) {
        line_number++;
        if (contains_keyword(line, keyword)) {
            result->match_count++;
            if (result->line_count < 1024)
                result->line_numbers[result->line_count++] = line_number;
        }
    }
    fclose(fp);
}

static int collect_files(const char *dir_path,
                          char file_list[][MAX_PATH_LEN],
                          int max_files)
{
    int count = 0;
#ifdef _WIN32
    WIN32_FIND_DATAA fdata;
    HANDLE hFind;
    char search_pattern[MAX_PATH_LEN];
    snprintf(search_pattern, sizeof(search_pattern), "%s\\*.txt", dir_path);
    hFind = FindFirstFileA(search_pattern, &fdata);
    if (hFind == INVALID_HANDLE_VALUE) return 0;
    do {
        if (!(fdata.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            snprintf(file_list[count], MAX_PATH_LEN, "%s\\%s", dir_path, fdata.cFileName);
            count++;
            if (count >= max_files) break;
        }
    } while (FindNextFileA(hFind, &fdata) && count < max_files);
    FindClose(hFind);
#else
    DIR *dp;
    struct dirent *entry;
    size_t len;
    dp = opendir(dir_path);
    if (!dp) return 0;
    while ((entry = readdir(dp)) != NULL && count < max_files) {
        len = strlen(entry->d_name);
        if (len > 4 && strcmp(entry->d_name + len - 4, ".txt") == 0) {
            snprintf(file_list[count], MAX_PATH_LEN, "%s/%s", dir_path, entry->d_name);
            count++;
        }
    }
    closedir(dp);
#endif
    return count;
}

static Summary sequential_search(const char *keyword,
                                   char file_list[][MAX_PATH_LEN],
                                   int num_files,
                                   SearchResult *results)
{
    Summary summary = {0};
    double t_start, t_end;

    t_start = get_time_seconds();

    /* Proses satu per satu tanpa paralelisme */
    for (int i = 0; i < num_files; i++) {
        search_in_file(file_list[i], keyword, &results[i]);
    }

    t_end = get_time_seconds();
    summary.total_files_searched = num_files;
    summary.elapsed_time = t_end - t_start;

    for (int i = 0; i < num_files; i++) {
        if (results[i].match_count > 0) {
            summary.total_files_matched++;
            summary.total_matches += results[i].match_count;
        }
    }
    return summary;
}

static void print_results(const char *keyword,
                           SearchResult *results,
                           int num_files,
                           const Summary *summary)
{
    printf("\n");
    printf("============================================================\n");
    printf("  HASIL PENCARIAN SEKUENSIAL\n");
    printf("============================================================\n");
    printf("  Kata kunci    : \"%s\"\n", keyword);
    printf("  File diperiksa: %d\n", summary->total_files_searched);
    printf("  File cocok    : %d\n", summary->total_files_matched);
    printf("  Total temuan  : %d baris\n", summary->total_matches);
    printf("  Waktu eksekusi: %.6f detik\n", summary->elapsed_time);
    printf("============================================================\n\n");

    for (int i = 0; i < num_files; i++) {
        if (results[i].match_count <= 0) continue;
        printf("  [FILE] %s\n", results[i].filename);
        printf("         Ditemukan di %d baris: ", results[i].line_count);
        for (int j = 0; j < results[i].line_count; j++) {
            printf("%d", results[i].line_numbers[j]);
            if (j < results[i].line_count - 1) printf(", ");
        }
        printf("\n\n");
    }
}

static void save_results_csv(const char *keyword,
                              const Summary *summary,
                              const char *output_file)
{
    FILE *fp = fopen(output_file, "a");
    if (!fp) return;
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0)
        fprintf(fp, "keyword,threads,files_searched,files_matched,total_matches,time_seconds\n");
    fprintf(fp, "\"%s\",1 (seq),%d,%d,%d,%.6f\n",
            keyword,
            summary->total_files_searched,
            summary->total_files_matched,
            summary->total_matches,
            summary->elapsed_time);
    fclose(fp);
}

int main(int argc, char *argv[])
{
    char   keyword[MAX_FILENAME];
    char   data_dir[MAX_PATH_LEN];
    int    num_files = 0;

    static char        file_list[MAX_FILES][MAX_PATH_LEN];
    static SearchResult results[MAX_FILES];

    if (argc < 3) {
        fprintf(stderr,
            "Penggunaan: %s <kata_kunci> <direktori_data>\n"
            "Contoh    : %s \"algoritma\" ..\\data\n",
            argv[0], argv[0]);
        return EXIT_FAILURE;
    }

    strncpy(keyword,  argv[1], MAX_FILENAME - 1);
    strncpy(data_dir, argv[2], MAX_PATH_LEN - 1);

    printf("\n[INFO] Mode SEKUENSIAL (tanpa OpenMP)\n");
    printf("[INFO] Memindai direktori: %s\n", data_dir);
    num_files = collect_files(data_dir, file_list, MAX_FILES);

    if (num_files == 0) {
        fprintf(stderr, "[ERROR] Tidak ada file .txt di: %s\n", data_dir);
        return EXIT_FAILURE;
    }

    printf("[INFO] Ditemukan %d file .txt\n", num_files);
    printf("[INFO] Mencari kata \"%s\"...\n\n", keyword);

    Summary summary = sequential_search(keyword, file_list, num_files, results);
    print_results(keyword, results, num_files, &summary);

    char csv_path[MAX_PATH_LEN];
    snprintf(csv_path, sizeof(csv_path), "..%sresults%shasil_sekuensial.csv",
             PATH_SEP, PATH_SEP);
    save_results_csv(keyword, &summary, csv_path);
    printf("[INFO] Hasil disimpan ke: %s\n\n", csv_path);

    return EXIT_SUCCESS;
}
