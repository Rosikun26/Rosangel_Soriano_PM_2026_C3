@echo off
setlocal

rem Busca gcc en el PATH y en las instalaciones más comunes de Windows.
set "GCC="
where gcc >nul 2>nul
if %errorlevel% equ 0 set "GCC=gcc"

if not defined GCC if exist "C:\Program Files\CodeBlocks\MinGW\bin\gcc.exe" set "GCC=C:\Program Files\CodeBlocks\MinGW\bin\gcc.exe"
if not defined GCC if exist "C:\Program Files (x86)\CodeBlocks\MinGW\bin\gcc.exe" set "GCC=C:\Program Files (x86)\CodeBlocks\MinGW\bin\gcc.exe"
if not defined GCC if exist "C:\msys64\mingw64\bin\gcc.exe" set "GCC=C:\msys64\mingw64\bin\gcc.exe"
if not defined GCC if exist "C:\MinGW\bin\gcc.exe" set "GCC=C:\MinGW\bin\gcc.exe"
if not defined GCC if exist "C:\w64devkit\bin\gcc.exe" set "GCC=C:\w64devkit\bin\gcc.exe"

if not defined GCC (
    echo.
    echo No se encontro gcc.
    echo Instale MinGW-w64, MSYS2 o Code::Blocks con compilador,
    echo o agregue gcc al PATH y vuelva a ejecutar build.bat.
    echo.
    exit /b 1
)

echo Compilando con: %GCC%
"%GCC%" -std=c11 -O2 -Wall -Wextra -Isrc -Ithird_party ^
    -o prestamos_rosy.exe ^
    src\main.c src\model.c src\util.c src\vehicle.c src\client.c src\loan.c src\storage.c ^
    third_party\cJSON.c -lm

if errorlevel 1 (
    echo.
    echo La compilacion fallo.
    exit /b 1
)

echo.
echo Compilacion exitosa: prestamos_rosy.exe
echo Ejecute: prestamos_rosy.exe
