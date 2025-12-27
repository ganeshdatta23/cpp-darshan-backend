@echo off
if not exist "vcpkg" (
    echo "Please clone vcpkg first: git clone https://github.com/microsoft/vcpkg.git"
    exit /b 1
)

if not exist "vcpkg\vcpkg.exe" (
    call vcpkg\bootstrap-vcpkg.bat
)

echo "Installing dependencies..."
vcpkg\vcpkg install --triplet x64-mingw-static

echo "Configuring CMake..."
if not exist "build" mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-mingw-static -G "MinGW Makefiles"

echo "Building..."
mingw32-make -j4

echo "Build complete."
cd ..