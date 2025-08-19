@echo off
title Compilando Terminal C
echo Compilando terminal...
gcc -o terminal.exe terminal.c
if %errorlevel% neq 0 (
    echo Error en compilacion
    pause
    exit /b 1
)

echo Iniciando terminal...
echo.
terminal.exe
pause