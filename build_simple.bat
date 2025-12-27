@echo off
echo "Cleaning previous build..."
if exist "build" rmdir /s /q build

echo "Bootstrapping vcpkg..."
if not exist "vcpkg\vcpkg.exe" (
    cd vcpkg
    call bootstrap-vcpkg.bat
    cd ..
)

echo "Creating build directory..."
mkdir build
cd build

echo "Configuring with CMake..."
cmake .. -DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows -G "Visual Studio 17 2022" -A x64

if %ERRORLEVEL% NEQ 0 (
    echo "CMake configuration failed!"
    cd ..
    exit /b 1
)

echo "Building..."
cmake --build . --config Release

if %ERRORLEVEL% NEQ 0 (
    echo "Build failed!"
    cd ..
    exit /b 1
)

echo "Build successful!"
cd ..
echo "Executable should be in build/Release/darshan_backend.exe"