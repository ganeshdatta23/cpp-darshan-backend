@echo off
if not exist "vcpkg" (
    echo "Please clone vcpkg first: git clone https://github.com/microsoft/vcpkg.git"
    exit /b 1
)

if not exist "vcpkg\vcpkg.exe" (
    call vcpkg\bootstrap-vcpkg.bat
)

echo "Installing dependencies for MinGW..."
vcpkg\vcpkg install --triplet x64-mingw-dynamic

echo "Configuring CMake for MinGW..."
if not exist "build" mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-mingw-dynamic -G "MinGW Makefiles"

echo "Building..."
cmake --build . --config Release

echo "Build complete."
cd ..