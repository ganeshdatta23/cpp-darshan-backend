@echo off
echo Setting up C++ Darshan Backend with MinGW...

REM Check if MinGW is installed
where gcc >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo MinGW not found. Please install MinGW-w64 first:
    echo https://www.mingw-w64.org/downloads/
    echo Or install via MSYS2: https://www.msys2.org/
    pause
    exit /b 1
)

REM Create directories
if not exist third_party mkdir third_party
cd third_party

REM Download nlohmann/json (header-only)
if not exist nlohmann mkdir nlohmann
cd nlohmann
if not exist json.hpp (
    echo Downloading nlohmann/json...
    curl -L -o json.hpp https://github.com/nlohmann/json/releases/download/v3.11.2/json.hpp
)
cd ..

REM Download Crow (header-only version)
if not exist crow mkdir crow
cd crow
if not exist crow.h (
    echo Downloading Crow framework...
    curl -L -o crow.h https://raw.githubusercontent.com/CrowCpp/Crow/master/include/crow.h
    curl -L -o crow_all.h https://raw.githubusercontent.com/CrowCpp/Crow/master/amalgamate/crow_all.h
)
cd ..

cd ..

echo.
echo Dependencies downloaded!
echo.
echo Next steps:
echo 1. Install PostgreSQL client libraries: pacman -S mingw-w64-x86_64-postgresql
echo 2. Run: build_mingw.bat
echo.
pause