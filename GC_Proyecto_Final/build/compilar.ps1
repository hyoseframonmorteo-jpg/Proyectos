$raiz = Split-Path -Parent $PSScriptRoot
Set-Location $raiz
if (Test-Path "C:\msys64\mingw64\bin") {
    $env:PATH = "C:\msys64\mingw64\bin;" + $env:PATH
}
if (-not (Test-Path "bin")) {
    New-Item -ItemType Directory -Force -Path "bin" | Out-Null
}
windres build\Scrollbound.rc -O coff -o build\Scrollbound.res --include-dir=build
gcc -Wall -Wextra -Isrc src\Scrollbound.c src\Sistemas.c src\IntroMenu.c src\MundoEventos.c src\MovimientoCamara.c src\Zonas.c src\TiposJuego.c src\villano_raylib\grafo.c src\villano_raylib\rostro.c build\Scrollbound.res -o bin\Scrollbound.exe -lraylib -lopengl32 -lgdi32 -lwinmm -lm
if ($LASTEXITCODE -ne 0) { exit 1 }
Write-Output "Compilado correctamente en bin\Scrollbound.exe"
