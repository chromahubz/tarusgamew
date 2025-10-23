@echo off
REM TARUS Build Script for Windows

echo ========================================
echo  TARUS - Build Script
echo ========================================
echo.

REM Check if vcpkg path is set
if "%VCPKG_ROOT%"=="" (
    echo WARNING: VCPKG_ROOT environment variable not set
    echo Please set it to your vcpkg installation path
    echo Example: set VCPKG_ROOT=C:\vcpkg
    echo.
    echo Continuing anyway - CMake might find SDL2 if installed system-wide...
    echo.
)

REM Create build directory
if not exist build (
    echo Creating build directory...
    mkdir build
)

cd build

REM Configure with CMake
echo.
echo [1/3] Configuring with CMake...
echo.

if "%VCPKG_ROOT%"=="" (
    cmake ..
) else (
    cmake .. -DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%/scripts/buildsystems/vcpkg.cmake
)

if errorlevel 1 (
    echo.
    echo ========================================
    echo  Configuration FAILED!
    echo ========================================
    echo.
    echo Common issues:
    echo  1. CMake not installed or not in PATH
    echo  2. SDL2 not found - install via vcpkg:
    echo     vcpkg install sdl2:x64-windows
    echo  3. Visual Studio not installed
    echo.
    pause
    exit /b 1
)

REM Build the project
echo.
echo [2/3] Building TARUS (Release)...
echo.

cmake --build . --config Release

if errorlevel 1 (
    echo.
    echo ========================================
    echo  Build FAILED!
    echo ========================================
    echo.
    echo Check the error messages above
    pause
    exit /b 1
)

REM Success!
echo.
echo ========================================
echo  Build SUCCESS!
echo ========================================
echo.
echo TARUS.exe is located at:
echo   %CD%\bin\Release\TARUS.exe
echo.
echo [3/3] To run TARUS:
echo   1. cd bin\Release
echo   2. TARUS.exe
echo.
echo Or use the run.bat script from the project root
echo.

cd ..
pause
