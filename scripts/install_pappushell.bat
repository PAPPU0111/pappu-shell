@echo off
echo ========================================
echo     Pappu Shell Installation
echo ========================================
echo.

REM Check if running as admin
net session >nul 2>&1
if %errorLevel% neq 0 (
    echo Please run this installer as Administrator!
    pause
    exit /b 1
)

REM Create installation directory
set INSTALL_DIR=C:\Program Files\PappuShell
echo Installing to: %INSTALL_DIR%

if exist "%INSTALL_DIR%" (
    echo Removing old installation...
    rmdir /s /q "%INSTALL_DIR%"
)

mkdir "%INSTALL_DIR%"

REM Copy the executable from build folder
if exist "build\pappushell.exe" (
    copy "build\pappushell.exe" "%INSTALL_DIR%\"
    echo ✓ Executable copied
) else (
    echo ERROR: build\pappushell.exe not found!
    echo Compile the project first using compile.bat
    pause
    exit /b 1
)

REM Add to PATH
echo Adding to system PATH...
setx /M PATH "%PATH%;%INSTALL_DIR%"

REM Create desktop shortcut
echo Creating desktop shortcut...
echo Set oWS = WScript.CreateObject("WScript.Shell") > "%TEMP%\shortcut.vbs"
echo sLinkFile = "%USERPROFILE%\Desktop\Pappu Shell.lnk" >> "%TEMP%\shortcut.vbs"
echo Set oLink = oWS.CreateShortcut(sLinkFile) >> "%TEMP%\shortcut.vbs"
echo oLink.TargetPath = "%INSTALL_DIR%\pappushell.exe" >> "%TEMP%\shortcut.vbs"
echo oLink.WorkingDirectory = "%USERPROFILE%" >> "%TEMP%\shortcut.vbs"
echo oLink.Save >> "%TEMP%\shortcut.vbs"
cscript //nologo "%TEMP%\shortcut.vbs"
del "%TEMP%\shortcut.vbs"

echo.
echo ========================================
echo Installation Complete!
echo ========================================
echo.
echo You can now:
echo 1. Double-click 'Pappu Shell' on Desktop
echo 2. Run 'pappushell' from any Command Prompt (after restart)
echo 3. Navigate to: %INSTALL_DIR%\pappushell.exe
echo.
pause