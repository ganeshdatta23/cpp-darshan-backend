# Installation Options

## Option 1: Install Visual Studio (Recommended for vcpkg)
1. Install Visual Studio Community 2022 with C++ workload
2. Run: `install_vcpkg.bat`
3. Run: `build.bat`

## Option 2: Use MinGW (Lightweight)
1. Install MSYS2: https://www.msys2.org/
2. In MSYS2 terminal: `pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-postgresql`
3. Add MinGW to PATH: `C:\msys64\mingw64\bin`
4. Run: `setup_mingw.bat`
5. Run: `build_mingw.bat`

## Option 3: Simplified SQLite Version (Easiest)
1. Install MinGW or any C++ compiler
2. Run: `build_simple.bat`

This will download SQLite automatically and build a working version.

## Quick Start (Recommended)
```bash
# Easiest approach - no external dependencies
build_simple.bat
```

Then run:
```bash
cd build
darshan_backend.exe
```

Server will start on http://localhost:8000