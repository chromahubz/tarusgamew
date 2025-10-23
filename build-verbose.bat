@echo off
REM TARUS Build Script with VERBOSE output and logging

echo ========================================
echo  TARUS - Verbose Build Script
echo ========================================
echo.
echo This will show ALL output and save to build.log
echo.

REM Create log file
set LOGFILE=build.log
echo Build started at %date% %time% > %LOGFILE%
echo. >> %LOGFILE%

REM Check current directory
echo Current directory: %CD%
echo Current directory: %CD% >> %LOGFILE%

REM Check for CMakeLists.txt
if not exist "CMakeLists.txt" (
    echo [ERROR] CMakeLists.txt not found!
    echo [ERROR] Are you running this from the osmos-remake folder?
    echo [ERROR] CMakeLists.txt not found! >> %LOGFILE%
    pause
    exit /b 1
)

echo [OK] Found CMakeLists.txt
echo [OK] Found CMakeLists.txt >> %LOGFILE%

REM Check for vcpkg
set VCPKG_CMAKE=""
if exist "C:\vcpkg\scripts\buildsystems\vcpkg.cmake" (
    set VCPKG_CMAKE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
    echo [OK] Found vcpkg at C:\vcpkg
    echo [OK] Found vcpkg at C:\vcpkg >> %LOGFILE%
) else if defined VCPKG_ROOT (
    if exist "%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake" (
        set VCPKG_CMAKE=%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake
        echo [OK] Found vcpkg at %VCPKG_ROOT%
        echo [OK] Found vcpkg at %VCPKG_ROOT% >> %LOGFILE%
    )
)

if %VCPKG_CMAKE%=="" (
    echo [WARNING] vcpkg not found - CMake may not find SDL2
    echo [WARNING] vcpkg not found >> %LOGFILE%
)

REM Create build directory
if not exist build (
    echo Creating build directory...
    mkdir build
)

cd build

echo.
echo ========================================
echo  Step 1: CMake Configuration
echo ========================================
echo.

REM Configure with CMake (VERBOSE)
if %VCPKG_CMAKE%=="" (
    echo Running: cmake .. >> ..\%LOGFILE%
    cmake .. >> ..\%LOGFILE% 2>&1
) else (
    echo Running: cmake .. -DCMAKE_TOOLCHAIN_FILE=%VCPKG_CMAKE% >> ..\%LOGFILE%
    cmake .. -DCMAKE_TOOLCHAIN_FILE=%VCPKG_CMAKE% >> ..\%LOGFILE% 2>&1
)

set CMAKE_RESULT=%errorlevel%

REM Show last 20 lines of log
echo Last 20 lines of CMake output:
echo ----------------------------------------
powershell -Command "Get-Content ..\%LOGFILE% -Tail 20"
echo ----------------------------------------

if not %CMAKE_RESULT% equ 0 (
    echo.
    echo [ERROR] CMake configuration FAILED!
    echo [ERROR] Check %LOGFILE% for details
    echo.
    echo Common issues:
    echo   - CMake not installed
    echo   - SDL2 not installed: vcpkg install sdl2:x64-windows
    echo   - Visual Studio not installed
    echo.
    cd ..
    pause
    exit /b 1
)

echo.
echo [OK] CMake configuration succeeded!
echo.

echo.
echo ========================================
echo  Step 2: Building TARUS
echo ========================================
echo.

REM Build (VERBOSE)
echo Running: cmake --build . --config Release --verbose >> ..\%LOGFILE%
cmake --build . --config Release --verbose >> ..\%LOGFILE% 2>&1

set BUILD_RESULT=%errorlevel%

REM Show last 30 lines of log
echo Last 30 lines of build output:
echo ----------------------------------------
powershell -Command "Get-Content ..\%LOGFILE% -Tail 30"
echo ----------------------------------------

if not %BUILD_RESULT% equ 0 (
    echo.
    echo [ERROR] Build FAILED!
    echo [ERROR] Check %LOGFILE% for details
    echo.
    cd ..
    pause
    exit /b 1
)

echo.
echo ========================================
echo  Build SUCCESS!
echo ========================================
echo.

REM Find the executable
if exist "bin\Release\TARUS.exe" (
    echo [OK] TARUS.exe found at: %CD%\bin\Release\TARUS.exe
    echo.
    echo To run:
    echo   cd bin\Release
    echo   TARUS.exe
    echo.
    echo Or use: run.bat
) else if exist "Release\TARUS.exe" (
    echo [OK] TARUS.exe found at: %CD%\Release\TARUS.exe
    echo.
    echo To run:
    echo   cd Release
    echo   TARUS.exe
) else (
    echo [WARNING] Could not find TARUS.exe
    echo Searching...
    dir /s /b TARUS.exe
)

echo.
echo Full build log saved to: %LOGFILE%
echo.

cd ..
pause
