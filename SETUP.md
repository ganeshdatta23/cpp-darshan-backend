# Quick Setup Guide

## Step 1: Install vcpkg and dependencies
```bash
# Run as Administrator
install_vcpkg.bat
```

## Step 2: Build the project
```bash
build.bat
```

## Step 3: Run the server
```bash
cd build\Release
darshan_backend.exe
```

The server will start on http://localhost:8000

## Manual Setup (if scripts fail)

1. Install vcpkg:
```bash
git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
cd C:\vcpkg
bootstrap-vcpkg.bat
```

2. Install dependencies:
```bash
C:\vcpkg\vcpkg install crow:x64-windows postgresql:x64-windows nlohmann-json:x64-windows
```

3. Build:
```bash
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build . --config Release
```