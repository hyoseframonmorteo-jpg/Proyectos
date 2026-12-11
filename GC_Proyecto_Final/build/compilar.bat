@echo off
cd /d "%~dp0\.."
if not exist bin mkdir bin
windres build\Scrollbound.rc -O coff -o build\Scrollbound.res --include-dir=build
gcc -Wall -Wextra -Isrc src\Scrollbound.c src\Sistemas.c src\IntroMenu.c src\MundoEventos.c src\MovimientoCamara.c src\Zonas.c src\TiposJuego.c src\villano_raylib\grafo.c src\villano_raylib\rostro.c build\Scrollbound.res -o bin\Scrollbound.exe -lraylib -lopengl32 -lgdi32 -lwinmm -lm
if %errorlevel% neq 0 (
    echo Error al compilar Scrollbound.
    exit /b %errorlevel%
)
echo Compilado correctamente en bin\Scrollbound.exe
