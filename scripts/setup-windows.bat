@echo off
REM ============================================================================
REM Weather CLI C - Windows Setup Script
REM ============================================================================
REM
REM Installs all required tools via Chocolatey:
REM   - Chocolatey (package manager)
REM   - MinGW GCC (C11 compiler)
REM   - CMake (build system, 3.20+)
REM   - curl (HTTP library)
REM
REM Requirements: Windows 10/11 (x64), Administrator access
REM Usage: scripts\setup-windows.bat [--help]
REM ============================================================================

setlocal enabledelayedexpansion
chcp 65001 > nul 2>&1
cls

echo.
echo ============================================================================
echo  Weather CLI C - Windows Setup
echo ============================================================================
echo.

if "%1"=="--help" goto :show_help
if "%1"=="/?"     goto :show_help

REM Check administrator privileges
net session > nul 2>&1
if !errorlevel! neq 0 goto :not_admin

for /f "tokens=2 delims=[]" %%i in ('ver') do set VERSION=%%i
echo [INFO] Windows version: %VERSION%

REM ---- STEP 1: Chocolatey ------------------------------------------------
echo.
echo [STEP 1/4] Checking Chocolatey...
echo.

where choco > nul 2>&1
if !errorlevel! equ 0 goto :choco_ok

echo [INFO] Installing Chocolatey (package manager)...
powershell -NoProfile -ExecutionPolicy Bypass -Command "[System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072; iex ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))" > nul 2>&1
if !errorlevel! neq 0 goto :choco_fail
echo [OK] Chocolatey installed
goto :choco_done

:choco_fail
echo [ERROR] Chocolatey install failed.
echo   Visit: https://chocolatey.org/install
pause
exit /b 1

:choco_ok
echo [OK] Chocolatey already installed

:choco_done

REM ---- STEP 2: MinGW GCC -------------------------------------------------
echo.
echo [STEP 2/4] Checking MinGW GCC...
echo.

where gcc > nul 2>&1
if !errorlevel! equ 0 goto :gcc_ok

echo [INFO] Installing MinGW GCC (may take 5-10 minutes)...
call choco install mingw -y
where gcc > nul 2>&1
if !errorlevel! equ 0 goto :gcc_installed

echo [ERROR] MinGW install failed. Run: choco install mingw -y
pause
exit /b 1

:gcc_installed
echo [OK] MinGW GCC installed
goto :gcc_done

:gcc_ok
echo [OK] GCC already installed

:gcc_done

REM ---- STEP 3: CMake -----------------------------------------------------
echo.
echo [STEP 3/4] Checking CMake...
echo.

where cmake > nul 2>&1
if !errorlevel! equ 0 goto :cmake_ok

echo [INFO] Installing CMake...
call choco install cmake -y
where cmake > nul 2>&1
if !errorlevel! equ 0 goto :cmake_installed

echo [ERROR] CMake install failed. Run: choco install cmake -y
pause
exit /b 1

:cmake_installed
echo [OK] CMake installed
goto :cmake_done

:cmake_ok
echo [OK] CMake already installed

:cmake_done

REM ---- STEP 4: curl ------------------------------------------------------
echo.
echo [STEP 4/4] Checking curl...
echo.

where curl > nul 2>&1
if !errorlevel! equ 0 goto :curl_ok

echo [INFO] Installing curl...
call choco install curl -y
where curl > nul 2>&1
if !errorlevel! equ 0 goto :curl_installed

echo [ERROR] curl install failed. Run: choco install curl -y
pause
exit /b 1

:curl_installed
echo [OK] curl installed
goto :curl_done

:curl_ok
echo [OK] curl already installed

:curl_done

REM ---- Done --------------------------------------------------------------
echo.
echo ============================================================================
echo  DONE - All tools ready!
echo ============================================================================
echo.
echo Next steps:
echo   1. Open the project in VS Code
echo   2. Install recommended extensions (C/C++ Extension Pack, CMake Tools)
echo   3. Build: mingw32-make build
echo.
echo Build commands:
echo   mingw32-make build          Build debug executable
echo   mingw32-make test           Build and run unit tests
echo   mingw32-make run CITY=Paris Run for a specific city
echo   mingw32-make clean          Remove build directory
echo.
pause
exit /b 0

:not_admin
echo [ERROR] This script must be run as Administrator.
echo.
echo Right-click on Command Prompt and select "Run as administrator", then retry.
echo.
pause
exit /b 1

:show_help
cls
echo.
echo Weather CLI C - Windows Setup
echo.
echo Installs via Chocolatey: MinGW GCC, CMake, curl
echo cJSON is fetched automatically by CMake (no manual install needed).
echo.
echo Requirements: Windows 10/11 (64-bit), Administrator access
echo.
echo Usage:
echo   scripts\setup-windows.bat          Install all tools
echo   scripts\setup-windows.bat --help   Show this help
echo.
pause
exit /b 0
