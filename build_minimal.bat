@echo off
echo "Building minimal Darshan Backend..."

echo "Cleaning previous build..."
if exist "build_minimal" rmdir /s /q build_minimal

echo "Creating build directory..."
mkdir build_minimal
cd build_minimal

echo "Configuring with CMake..."
copy ..\CMakeLists_simple.txt CMakeLists.txt
cmake .. -G "MinGW Makefiles"

if %ERRORLEVEL% NEQ 0 (
    echo "CMake configuration failed!"
    cd ..
    exit /b 1
)

echo "Building..."
mingw32-make -j4

if %ERRORLEVEL% NEQ 0 (
    echo "Build failed!"
    cd ..
    exit /b 1
)

echo "Build successful!"
cd ..
echo "Executable should be in build_minimal/darshan_backend.exe"
echo "To run: cd build_minimal && darshan_backend.exe"