@echo off
title CS3323 Sorting Project
echo ============================================
echo CS3323 Project 3 - Sorting Algorithms
echo ============================================
echo.

REM Check compiler
where g++ >nul 2>nul || (
    echo ERROR: g++ not found!
    echo Install MinGW and add to PATH
    pause
    exit /b 1
)

echo Step 1: Creating directories...
mkdir bin 2>nul
mkdir inputs 2>nul

echo Step 2: Creating test input files...
echo 10 3 92 43 1 20 39 45 98 > inputs\test.txt
echo 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 > inputs\small.txt
echo ✓ Basic test files created

echo.
echo Step 3: Building programs...
echo.
g++ -std=c++11 -o bin/insertion_sort.exe src/insertion_sort.cpp && echo ✓ insertion_sort
g++ -std=c++11 -o bin/selection_sort.exe src/selection_sort.cpp && echo ✓ selection_sort
g++ -std=c++11 -o bin/quick_sort.exe src/quick_sort.cpp && echo ✓ quick_sort
g++ -std=c++11 -o bin/merge_sort.exe src/merge_sort.cpp && echo ✓ merge_sort
g++ -std=c++11 -o bin/test_all.exe src/test_all.cpp && echo ✓ test_all

echo.
echo Step 4: Testing with example...
echo ============================================
echo Insertion Sort:
bin\insertion_sort.exe inputs\test.txt
echo.
echo Selection Sort:
bin\selection_sort.exe inputs\test.txt
echo.
echo Quick Sort:
bin\quick_sort.exe inputs\test.txt
echo.
echo Merge Sort:
bin\merge_sort.exe inputs\test.txt

echo.
echo Step 5: Running comprehensive tests...
echo ============================================
bin\test_all.exe

echo.
echo ============================================
if exist performance_report.csv (
    echo ✓ Results saved to: performance_report.csv
    echo.
    echo FOR YOUR REPORT:
    echo 1. Open performance_report.csv in Excel
    echo 2. Create charts of time vs input size
    echo 3. Analyze which algorithm is fastest
    echo 4. Document any errors or crashes
) else (
    echo ✗ No performance data generated
)

echo.
echo Files to submit:
echo 1. src\*.cpp (all 5 C++ files)
echo 2. inputs\*.txt (test files)
echo 3. performance_report.csv
echo 4. Your report.docx
echo ============================================
pause