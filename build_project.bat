@echo off
cd /d d:\XTI202_Cybersecurite_1_2526\TP2_mots_de_passe

echo Checking tools...
cmake --version
gcc --version
echo.

echo Creating build directory...
if not exist build mkdir build
cd build

echo.
echo ========== CMAKE CONFIGURATION ==========
cmake .. 

echo.
echo ========== BUILD ==========
cmake --build .

echo.
echo Build complete!
pause
