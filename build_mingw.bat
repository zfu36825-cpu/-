@echo off
rem Build with the MinGW g++ shipped with Qt (use this when Visual Studio is not installed).
rem Usage: double-click this file, or run build_mingw.bat in a command prompt.
setlocal

set MINGW_BIN=D:\Qt\Tools\mingw1310_64\bin
if not exist "%MINGW_BIN%\g++.exe" (
    echo Cannot find "%MINGW_BIN%\g++.exe"
    echo Please edit MINGW_BIN in this file.
    pause
    exit /b 1
)
set PATH=%MINGW_BIN%;%PATH%

if not exist build mkdir build

echo Compiling...
g++ -std=c++17 -Wall -Wextra -static -o build\LibrarySystem.exe src\*.cpp
if errorlevel 1 (
    echo.
    echo Build FAILED. See the errors above.
    pause
    exit /b 1
)

echo.
echo Build OK: build\LibrarySystem.exe
echo Run it with: build\LibrarySystem.exe
pause
