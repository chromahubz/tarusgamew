@echo off
REM TARUS Run Script

echo ========================================
echo  TARUS - Quick Run
echo ========================================
echo.

REM Check if built
if not exist "build\bin\Release\TARUS.exe" (
    echo ERROR: TARUS.exe not found!
    echo.
    echo Please build the project first:
    echo   1. Run build.bat
    echo   OR
    echo   2. Follow BUILD_INSTRUCTIONS.md
    echo.
    pause
    exit /b 1
)

REM Check if SDL2.dll exists
if not exist "build\bin\Release\SDL2.dll" (
    echo WARNING: SDL2.dll not found in Release folder
    echo.
    echo If the game fails to start, you need to copy SDL2.dll
    echo From: %%VCPKG_ROOT%%\installed\x64-windows\bin\SDL2.dll
    echo To:   build\bin\Release\SDL2.dll
    echo.
    echo Press any key to try running anyway...
    pause > nul
)

REM Run TARUS
echo Starting TARUS...
echo.
echo ========================================
echo  CONTROLS:
echo ========================================
echo  LEFT MOUSE    - Propel toward cursor
echo  1-4           - Time scale (slow-mo)
echo  B             - Toggle bloom
echo  [ ]           - Bloom intensity
echo  +/-           - Zoom
echo  ESC           - Exit
echo ========================================
echo.

cd build\bin\Release
TARUS.exe

cd ..\..\..

echo.
echo ========================================
echo TARUS has exited
echo ========================================
pause
