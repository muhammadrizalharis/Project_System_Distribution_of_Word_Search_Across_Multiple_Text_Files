# Makefile untuk Linux/WSL/Mac
# Penggunaan:
#   make           -> kompilasi semua
#   make run_seq   -> jalankan sekuensial
#   make run_par   -> jalankan paralel (4 thread)
#   make benchmark -> jalankan benchmark
#   make clean     -> hapus file hasil kompilasi

CC       = gcc
CFLAGS   = -O2 -Wall -Wextra
OMPFLAGS = -fopenmp

KEYWORD  = algoritma
DATA_DIR = ../data
THREADS  = 4

BUILD    = ../build

.PHONY: all clean run_seq run_par benchmark

all: $(BUILD)/sequential_search $(BUILD)/parallel_search $(BUILD)/benchmark

$(BUILD)/sequential_search: sequential_search.c | $(BUILD)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD)/parallel_search: parallel_search.c | $(BUILD)
	$(CC) $(CFLAGS) $(OMPFLAGS) -o $@ $<

$(BUILD)/benchmark: benchmark.c | $(BUILD)
	$(CC) $(CFLAGS) $(OMPFLAGS) -o $@ $<

$(BUILD):
	mkdir -p $(BUILD)

run_seq: $(BUILD)/sequential_search
	cd $(BUILD) && ./sequential_search "$(KEYWORD)" "$(DATA_DIR)"

run_par: $(BUILD)/parallel_search
	cd $(BUILD) && ./parallel_search "$(KEYWORD)" "$(DATA_DIR)" $(THREADS)

benchmark: $(BUILD)/benchmark
	cd $(BUILD) && ./benchmark "$(KEYWORD)" "$(DATA_DIR)"

clean:
	rm -f $(BUILD)/sequential_search $(BUILD)/parallel_search $(BUILD)/benchmark
	rm -f ../results/*.csv
