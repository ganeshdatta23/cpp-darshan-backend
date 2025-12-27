@echo off
echo Setting up third-party dependencies...

REM Create third_party directory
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

REM Note: Crow framework would need to be built from source
REM For now, create placeholder directories
if not exist crow mkdir crow
if not exist crow\include mkdir crow\include

echo.
echo Third-party setup complete!
echo.
echo NOTE: You still need to:
echo 1. Install PostgreSQL development libraries
echo 2. Build and install Crow framework from source
echo 3. Or use vcpkg: vcpkg install crow postgresql nlohmann-json
echo.

cd ..