@echo off
REM ============================================================
REM  KELOMPOK 2 - Build Script (Windows)
REM  Topik: Pembagian Pencarian Kata pada Banyak File Teks
REM ============================================================
REM  Prasyarat: MinGW-w64 atau TDM-GCC harus ada di PATH
REM  Cek dengan: gcc --version
REM ============================================================

title Build - Pencarian Kata Paralel (OpenMP)
setlocal

cd /d "%~dp0src"

echo.
echo [1/3] Mengkompilasi sequential_search.c ...
gcc -O2 -Wall -o ..\build\sequential_search.exe sequential_search.c
if errorlevel 1 (
    echo [ERROR] Kompilasi sequential_search gagal!
    goto :fail
)
echo       OK - sequential_search.exe

echo.
echo [2/3] Mengkompilasi parallel_search.c (dengan OpenMP) ...
gcc -O2 -Wall -fopenmp -o ..\build\parallel_search.exe parallel_search.c
if errorlevel 1 (
    echo [ERROR] Kompilasi parallel_search gagal!
    echo         Pastikan GCC versi Anda mendukung OpenMP (-fopenmp)
    goto :fail
)
echo       OK - parallel_search.exe

echo.
echo [3/3] Mengkompilasi benchmark.c (dengan OpenMP) ...
gcc -O2 -Wall -fopenmp -o ..\build\benchmark.exe benchmark.c
if errorlevel 1 (
    echo [ERROR] Kompilasi benchmark gagal!
    goto :fail
)
echo       OK - benchmark.exe

echo.
echo ============================================================
echo  Kompilasi berhasil! File executable ada di folder: build\
echo ============================================================
echo.
echo  Cara menjalankan:
echo    build\sequential_search.exe "openmp" data
echo    build\parallel_search.exe   "openmp" data 4
echo    build\benchmark.exe         "openmp" data
echo.
goto :end

:fail
echo.
echo [GAGAL] Periksa pesan error di atas.
echo  Tips: jalankan "gcc --version" untuk cek apakah GCC terinstall.
echo  Download MinGW-w64: https://www.mingw-w64.org/
echo.
pause
exit /b 1

:end
pause
