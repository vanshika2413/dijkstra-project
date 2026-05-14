@echo off
echo ===================================================
echo   Dijkstra Shortest Path Finder - Build Script
echo ===================================================
echo.

:: Check for g++
where g++ >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERROR] g++ was not found in your PATH.
    echo Please install MinGW or a C++ compiler and add it to your PATH.
    echo.
    pause
    exit /b
)

echo [1/2] Compiling main.cpp...
g++ -std=c++17 -o dijkstra.exe main.cpp

if %errorlevel% equ 0 (
    echo [2/2] Launching application...
    echo.
    dijkstra.exe
) else (
    echo.
    echo [ERROR] Compilation failed.
    pause
)
