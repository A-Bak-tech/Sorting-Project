@echo off
echo Creating test input files...
echo.

echo Creating test.txt...
echo 10 3 92 43 1 20 39 45 98 > inputs\test.txt

echo Creating input1.txt (1-100)...
(for /l %%i in (1,1,100) do @set /p =%%i <nul) > inputs\input1.txt
echo. >> inputs\input1.txt

echo Creating input1_rev.txt (100-1)...
(for /l %%i in (100,-1,1) do @set /p =%%i <nul) > inputs\input1_rev.txt
echo. >> inputs\input1_rev.txt

echo Creating smaller input2.txt (1-20 for testing)...
(for /l %%i in (1,1,20) do @set /p =%%i <nul) > inputs\input2.txt
echo. >> inputs\input2.txt

echo Creating input2_rev.txt (20-1)...
(for /l %%i in (20,-1,1) do @set /p =%%i <nul) > inputs\input2_rev.txt
echo. >> inputs\input2_rev.txt

echo Input files created!
dir inputs\