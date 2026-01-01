@echo off
echo ========================================
echo     Pappu Shell Uninstallation
echo ========================================
echo.

REM Check if running as admin
net session >nul 2>&1
if %errorLevel% neq 0 (
    echo Please run this uninstaller as Administrator!
    pause
    exit /b 1
)

set INSTALL_DIR=C:\Program Files\PappuShell

REM Remove desktop shortcut
echo Removing desktop shortcut...
del "%USERPROFILE%\Desktop\Pappu Shell.lnk" 2>nul

REM Remove from PATH (simplified)
echo Note: You may need to manually remove from PATH
echo       Remove: ;C:\Program Files\PappuShell

REM Remove installation directory
if exist "%INSTALL_DIR%" (
    echo Removing installation files...
    rmdir /s /q "%INSTALL_DIR%"
    echo Files removed.
) else (
    echo Pappu Shell not found in Program Files.
)

echo.
echo ========================================
echo Uninstallation Complete!
echo ========================================
echo.
pause