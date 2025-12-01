@echo off
echo ========================================================
echo CS3323 Project 3 - Complete Setup and Run
echo ========================================================
echo.

REM Clean previous builds
echo Cleaning previous builds...
del /q bin\*.exe 2>nul
del /q performance_report.csv 2>nul

REM Create necessary directories
echo Creating directories...
mkdir bin 2>nul
mkdir inputs 2>nul

REM Check if g++ is available
echo Checking compiler...
where g++ >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: g++ not found!
    echo Please install MinGW and add to PATH.
    echo Download from: https://sourceforge.net/projects/mingw/
    pause
    exit /b 1
)
echo ✓ Compiler found

REM Generate input files
echo.
echo Step 1: Generating input files...
g++ -std=c++11 -o bin/generate_inputs.exe src/generate_inputs.cpp
if exist bin\generate_inputs.exe (
    cd bin
    generate_inputs.exe
    cd ..
    echo ✓ Input files generated
) else (
    echo ERROR: Failed to compile generate_inputs.cpp
    pause
    exit /b 1
)

REM Build sorting algorithms
echo.
echo Step 2: Building sorting algorithms...

echo Building insertion_sort.exe...
g++ -std=c++11 -o bin/insertion_sort.exe src/insertion_sort.cpp
if exist bin\insertion_sort.exe (echo ✓) else (echo ✗ Failed)

echo Building selection_sort.exe...
g++ -std=c++11 -o bin/selection_sort.exe src/selection_sort.cpp
if exist bin\selection_sort.exe (echo ✓) else (echo ✗ Failed)

echo Building quick_sort.exe...
g++ -std=c++11 -o bin/quick_sort.exe src/quick_sort.cpp
if exist bin\quick_sort.exe (echo ✓) else (echo ✗ Failed)

echo Building merge_sort.exe...
g++ -std=c++11 -o bin/merge_sort.exe src/merge_sort.cpp
if exist bin\merge_sort.exe (echo ✓) else (echo ✗ Failed)

REM Build test suite
echo.
echo Step 3: Building test suite...
g++ -std=c++11 -o bin/test_all.exe src/test_all.cpp
if exist bin\test_all.exe (
    echo ✓ Test suite built
) else (
    echo ✗ Failed to build test suite
    pause
    exit /b 1
)

REM Run tests
echo.
echo Step 4: Running tests...
echo ========================================================
echo TEST 1: Example from assignment (test.txt)
echo.
echo --- Insertion Sort ---
if exist bin\insertion_sort.exe bin\insertion_sort.exe inputs\test.txt
echo.
echo --- Selection Sort ---
if exist bin\selection_sort.exe bin\selection_sort.exe inputs\test.txt
echo.
echo --- Quick Sort ---
if exist bin\quick_sort.exe bin\quick_sort.exe inputs\test.txt
echo.
echo --- Merge Sort ---
if exist bin\merge_sort.exe bin\merge_sort.exe inputs\test.txt

echo.
echo ========================================================
echo TEST 2: Performance comparison (Part 5)
echo.
if exist bin\test_all.exe (
    bin\test_all.exe
) else (
    echo ERROR: test_all.exe not found
)

echo.
echo ========================================================
echo PROJECT STATUS
echo.
if exist bin\insertion_sort.exe (
    echo ✓ insertion_sort.exe - READY
) else (echo ✗ insertion_sort.exe - FAILED)
if exist bin\selection_sort.exe (
    echo ✓ selection_sort.exe - READY
) else (echo ✗ selection_sort.exe - FAILED)
if exist bin\quick_sort.exe (
    echo ✓ quick_sort.exe - READY
) else (echo ✗ quick_sort.exe - FAILED)
if exist bin\merge_sort.exe (
    echo ✓ merge_sort.exe - READY
) else (echo ✗ merge_sort.exe - FAILED)
if exist bin\test_all.exe (
    echo ✓ test_all.exe - READY
) else (echo ✗ test_all.exe - FAILED)
if exist performance_report.csv (
    echo ✓ performance_report.csv - CREATED
) else (echo ✗ performance_report.csv - NOT FOUND)

echo.
if exist performance_report.csv (
    echo To view results, open 'performance_report.csv' in Excel.
) else (
    echo WARNING: No performance data collected.
)

echo.
echo ========================================================
echo Done! Press any key to exit...
pause >nul