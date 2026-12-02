@echo off
setlocal

REM Agrega MinGW de Code::Blocks al PATH si no esta disponible globalmente
where g++ >nul 2>nul
if errorlevel 1 (
    if exist "C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" (
        set "PATH=C:\Program Files\CodeBlocks\MinGW\bin;%PATH%"
    ) else (
        echo [ERROR] No se encontro g++ en el sistema.
        exit /b 1
    )
)

if not exist "build" mkdir build
if not exist "lib" mkdir lib

echo [1/4] Compilando modulos base (Validador, ArbolTurnos, ConsolaUI)...
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/Validador.cpp -o build/Validador.o
if errorlevel 1 goto :error

echo [2/4] Compilando entidades como librerias estaticas independientes (.a)...
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/Mascota.cpp -o build/Mascota.o
if errorlevel 1 goto :error
ar rcs lib/libmascota.a build/Mascota.o
if errorlevel 1 goto :error

g++ -std=c++17 -Wall -Wextra -Iinclude -c src/Veterinario.cpp -o build/Veterinario.o
if errorlevel 1 goto :error
ar rcs lib/libveterinario.a build/Veterinario.o
if errorlevel 1 goto :error

g++ -std=c++17 -Wall -Wextra -Iinclude -c src/Turno.cpp -o build/Turno.o
if errorlevel 1 goto :error
ar rcs lib/libturno.a build/Turno.o
if errorlevel 1 goto :error

echo [3/4] Compilando estructura ABB, interfaz y controlador...
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/ArbolTurnos.cpp -o build/ArbolTurnos.o
if errorlevel 1 goto :error
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/ConsolaUI.cpp -o build/ConsolaUI.o
if errorlevel 1 goto :error
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/SistemaVeterinaria.cpp -o build/SistemaVeterinaria.o
if errorlevel 1 goto :error
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/main.cpp -o build/main.o
if errorlevel 1 goto :error

echo [4/4] Enlazando ejecutable VetTurnos.exe importando librerias de lib/...
g++ -std=c++17 -Wall -Wextra build/main.o build/SistemaVeterinaria.o build/ArbolTurnos.o build/ConsolaUI.o build/Validador.o -Llib -lturno -lveterinario -lmascota -o VetTurnos.exe
if errorlevel 1 goto :error

echo.
echo [OK] Compilacion exitosa: VetTurnos.exe
echo      Librerias generadas: lib\libmascota.a, lib\libveterinario.a, lib\libturno.a
exit /b 0

:error
echo.
echo [ERROR] Fallo la compilacion.
exit /b 1
