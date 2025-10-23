@echo off
REM TARUS Diagnostic Script - Find out what's missing

echo ========================================
echo  TARUS - System Diagnostic
echo ========================================
echo.

echo [1/6] Checking if CMake is installed...
where cmake >nul 2>&1
if %errorlevel% equ 0 (
    echo [OK] CMake found!
    cmake --version
) else (
    echo [ERROR] CMake NOT found!
    echo.
    echo Please install CMake from: https://cmake.org/download/
    echo Make sure to check "Add CMake to PATH" during installation
    echo.
)

echo.
echo [2/6] Checking if Visual Studio is installed...
where cl >nul 2>&1
if %errorlevel% equ 0 (
    echo [OK] Visual Studio compiler found!
) else (
    echo [WARNING] Visual Studio compiler not in PATH
    echo You may need to run this from "Developer Command Prompt for VS"
    echo.
)

echo.
echo [3/6] Checking if vcpkg is installed...
if exist "C:\vcpkg\vcpkg.exe" (
    echo [OK] vcpkg found at C:\vcpkg\
) else (
    echo [WARNING] vcpkg not found at C:\vcpkg\
    echo.
    if defined VCPKG_ROOT (
        echo VCPKG_ROOT is set to: %VCPKG_ROOT%
        if exist "%VCPKG_ROOT%\vcpkg.exe" (
            echo [OK] vcpkg found at %VCPKG_ROOT%
        )
    ) else (
        echo [ERROR] VCPKG_ROOT environment variable not set
        echo.
        echo To install vcpkg:
        echo   1. git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
        echo   2. cd C:\vcpkg
        echo   3. bootstrap-vcpkg.bat
        echo   4. setx VCPKG_ROOT "C:\vcpkg"
        echo.
    )
)

echo.
echo [4/6] Checking if SDL2 is installed...
if exist "C:\vcpkg\installed\x64-windows\include\SDL2\SDL.h" (
    echo [OK] SDL2 found in vcpkg!
) else if defined VCPKG_ROOT (
    if exist "%VCPKG_ROOT%\installed\x64-windows\include\SDL2\SDL.h" (
        echo [OK] SDL2 found in vcpkg!
    ) else (
        echo [ERROR] SDL2 NOT installed
        echo.
        echo To install SDL2:
        echo   vcpkg install sdl2:x64-windows
        echo.
    )
) else (
    echo [ERROR] Cannot check SDL2 - vcpkg not found
)

echo.
echo [5/6] Checking project structure...
if exist "CMakeLists.txt" (
    echo [OK] CMakeLists.txt found
) else (
    echo [ERROR] CMakeLists.txt NOT found!
    echo Are you in the correct directory?
)

if exist "src\main.cpp" (
    echo [OK] Source files found
) else (
    echo [ERROR] Source files NOT found!
)

echo.
echo [6/6] Checking build directory...
if exist "build" (
    echo [INFO] Build directory exists
    dir build /b 2>nul | findstr /r "." >nul
    if %errorlevel% equ 0 (
        echo [INFO] Build directory contains files
    ) else (
        echo [INFO] Build directory is empty
    )
) else (
    echo [INFO] Build directory does not exist yet (this is OK)
)

echo.
echo ========================================
echo  Diagnostic Complete
echo ========================================
echo.
echo Next steps:
echo   1. Fix any [ERROR] items above
echo   2. Run build.bat again
echo   3. Check build.log for detailed output
echo.

pause
