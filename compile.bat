@echo off
echo ===========================================
echo     PAPPU SHELL v1.0 COMPILER
echo ===========================================
echo.

REM Stop any running instance
taskkill /F /IM pappushell.exe 2>nul >nul
timeout /t 1 /nobreak >nul

REM Check compiler
where gcc >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: GCC compiler not found!
    echo Install MinGW from: https://mingw-w64.org/
    pause
    exit /b 1
)

echo Checking project structure...
if not exist "src\pappushell.c" (
    echo ERROR: Source file not found!
    echo Expected: src\pappushell.c
    pause
    exit /b 1
)

if not exist "build\" mkdir build

echo.
echo Compiling Pappu Shell with intelligent ping...
echo ===========================================
echo.

REM Compile
gcc src\pappushell.c -o build\pappushell.exe -Wall -Wextra -Wno-unused-parameter

if %errorlevel% neq 0 (
    echo.
    echo COMPILATION FAILED!
    echo Check src\pappushell.c for syntax errors.
    pause
    exit /b 1
)

REM Check if executable was created
if not exist "build\pappushell.exe" (
    echo.
    echo ERROR: Executable not created!
    pause
    exit /b 1
)

echo.
echo COMPILATION SUCCESSFUL!
echo.
echo Details:
echo    File: build\pappushell.exe
for %%F in ("build\pappushell.exe") do (
    set /a size=%%~zF
    echo    Size: !size! bytes
)
echo.
echo Features:
echo    * Intelligent ping (auto-adds -n 4)
echo    * Built-in: help, exit, cls, color, title, dir, cd
echo    * Extended: echo, pwd, mkdir, rm/del, type/cat, date/time, ver
echo    * Windows CMD compatible
echo.
echo Next steps:
echo    1. Test: build\pappushell.exe
echo    2. Install: script\install_pappushell.bat
echo    3. Share with friends!
echo.
echo Created by: Pappu Kumar Singh
echo ===========================================
pause