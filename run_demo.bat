@echo off
REM ============================================================
REM  Script demo: jalankan semua program dan tampilkan perbandingan
REM ============================================================

title Demo - Pencarian Kata Paralel vs Sekuensial

setlocal
set KEYWORD=algoritma
set DATA_DIR=data
set THREADS=4

REM Buat folder build jika belum ada
if not exist build mkdir build

REM ---- Kompilasi dulu ----
echo ============================================================
echo  LANGKAH 1: Kompilasi
echo ============================================================
call compile.bat
if errorlevel 1 exit /b 1

echo.
echo ============================================================
echo  LANGKAH 2: Pencarian SEKUENSIAL (tanpa OpenMP)
echo ============================================================
build\sequential_search.exe "%KEYWORD%" %DATA_DIR%

echo.
echo ============================================================
echo  LANGKAH 3: Pencarian PARALEL (OpenMP, %THREADS% thread)
echo ============================================================
build\parallel_search.exe "%KEYWORD%" %DATA_DIR% %THREADS%

echo.
echo ============================================================
echo  LANGKAH 4: BENCHMARK (Sequential vs 2/4/8/16 thread)
echo ============================================================
build\benchmark.exe "%KEYWORD%" %DATA_DIR%

echo.
echo ============================================================
echo  SELESAI! Cek folder results\ untuk file CSV.
echo ============================================================
echo.
pause
