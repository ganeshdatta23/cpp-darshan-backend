@echo off
echo "Compiling Darshan Backend directly..."

echo "Checking for required files..."
if not exist "src\main_minimal.cpp" (
    echo "Error: src\main_minimal.cpp not found"
    exit /b 1
)

if not exist "third_party\nlohmann\json.hpp" (
    echo "Error: nlohmann/json.hpp not found"
    exit /b 1
)

echo "Compiling with g++..."
g++ -std=c++17 -I third_party -pthread -O2 -o darshan_backend.exe src/main_minimal.cpp -lws2_32 -lwsock32

if %ERRORLEVEL% NEQ 0 (
    echo "Compilation failed!"
    exit /b 1
)

echo "Compilation successful!"
echo "Executable: darshan_backend.exe"
echo "To run: darshan_backend.exe"