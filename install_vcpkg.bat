@echo off
echo Installing vcpkg and dependencies...

REM Check if vcpkg already exists
if exist "C:\vcpkg" (
    echo vcpkg already installed at C:\vcpkg
    set VCPKG_ROOT=C:\vcpkg
    goto :install_deps
)

REM Clone and setup vcpkg
echo Cloning vcpkg...
git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
cd C:\vcpkg
call bootstrap-vcpkg.bat

REM Add to PATH (for current session)
set PATH=%PATH%;C:\vcpkg
set VCPKG_ROOT=C:\vcpkg

:install_deps
echo Installing dependencies...
C:\vcpkg\vcpkg install crow:x64-windows libpq:x64-windows nlohmann-json:x64-windows

echo.
echo Setup complete!
echo.
echo To build the project:
echo mkdir build ^&^& cd build
echo cmake .. -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
echo cmake --build .
echo.
pause