# Scrollbound

Videojuego RPG en 2D con integración de modelo facial 3D para el antagonista final, desarrollado en lenguaje C usando **raylib** y **rlgl/OpenGL** para la materia de Graficación por Computadora.

En Scrollbound controlas a un joven invocador que inicia en su casa, tramita su permiso de aventurero entre el Gremio y la Tienda, explora distintas rutas con criaturas salvajes, fortalece su equipo con fragmentos de mana y enfrenta al Villano y su Dragon Ancestral en la cueva final.

---

## Requisitos

- Sistema operativo: **Windows** (compilado y probado con **MSYS2 / MinGW-w64** `gcc`).
- **raylib** instalado junto con las librerías de sistema para OpenGL y multimedia (`-lraylib -lopengl32 -lgdi32 -lwinmm -lm`).
- Herramienta `windres` (incluida en MinGW-w64) si se recompila el archivo de recursos `build/Scrollbound.rc`.

---

## Como clonar, compilar y ejecutar

### 1. Clonar el repositorio
```bash
git clone <URL_DEL_REPOSITORIO>
cd GC_Proyecto_Final
```

### 2. Compilar desde la estructura del proyecto
Puedes usar cualquiera de los scripts dentro de `build/`:

- **En CMD / doble clic:**
  ```bat
  build\compilar.bat
  ```
- **En PowerShell:**
  ```powershell
  .\build\compilar.ps1
  ```
- **O manualmente con `gcc` desde la raiz del proyecto:**
  ```powershell
  windres build\Scrollbound.rc -O coff -o build\Scrollbound.res --include-dir=build
  gcc -Wall -Wextra -Isrc src\Scrollbound.c src\Sistemas.c src\IntroMenu.c src\MundoEventos.c src\MovimientoCamara.c src\Zonas.c src\TiposJuego.c src\villano_raylib\grafo.c src\villano_raylib\rostro.c build\Scrollbound.res -o bin\Scrollbound.exe -lraylib -lopengl32 -lgdi32 -lwinmm -lm
  ```

### 3. Ejecutar
Desde la raíz del proyecto:
```powershell
.\bin\Scrollbound.exe
```
(El ejecutable también busca `assets/` y `src/villano_raylib/puntos.txt` si lo ejecutas directamente dentro de `bin/`).

---

## Estructura de carpetas

```text
GC_Proyecto_Final/
├── assets/                  # Texturas de entorno, edificios, sprites, criaturas e interfaz UI
├── bin/                     # Ejecutable compilado (Scrollbound.exe)
├── build/                   # Scripts de compilación (.bat / .ps1), icono y recursos (.rc / .res)
├── doc/                     # Documento final en PDF, diagramas de mapas y capturas
│   ├── capturas/            # Capturas del juego en ejecución
│   └── mapas/               # Diagramas de las zonas y mapa general
├── src/                     # Código fuente en C y cabeceras (.c y .h)
│   └── villano_raylib/      # Modulo del rostro 3D del villano (grafo.c/h, rostro.c/h, puntos.txt)
└── README.md                # Este archivo
```

---

## Controles

| Tecla / Botón | Acción |
|---|---|
| `W / A / S / D` o Flechas (o cruceta de mando) | Mover personaje / navegar menús |
| `TAB` | Alternar esquema de controles entre `WASD` y Flechas |
| `C` / `ENTER` / `ESPACIO` | Confirmar opción / interactuar con NPCs, camas y puertas |
| `F` (o `C` en encuentro) | Lanzar pergamino de captura |
| `M` | Abrir / cerrar el Menú de Invocador |
| `U` (dentro del menú) | Usar poción básica (+20 HP) sobre la criatura seleccionada |
| `P` | Pausar / reanudar el juego (congela escena y muestra `PAUSA`) |
| `F5` / `F9` | Guardar partida / cargar partida rápida (`scrollbound_save.dat`) |
| `ESC` | Cancelar, huir en combate o salir en exploración / menú principal |
| `F1` / `F6` / `ESPACIO` *(solo con Modo Desarrollador activo)* | Ver hitboxes / alternar malla alámbrica del villano / teletransporte a Casa |

---

## Mecánicas principales

- **Progresión inicial y exploración:** El jugador comienza en Casa, visita el Gremio y la Tienda para conseguir un pergamino y obtener el permiso que abre las salidas exteriores hacia Norte, Sur, Este y Oeste (13 zonas conectadas en total).
- **Encuentros y captura:** Al caminar fuera de los caminos seguros de las zonas exteriores, un contador de pasos y una tabla con pesos por especie disparan encuentros salvajes. Se puede combatir, huir o lanzar un pergamino cuya probabilidad aumenta conforme baja el HP de la criatura rival.
- **Combate por turnos y jefe final:** Duelos 1v1 contra criaturas salvajes y combate 3v3 contra el Villano y su Dragon Ancestral. Durante el combate del jefe, el rostro 3D del villano cambia de expresión (`Feliz` -> `Enojado` -> `Triste`) según el HP restante del dragón. Al caer derrotado todo el equipo, regresas automáticamente a Casa.
- **Equipo, mejora y guardado:** El Menú de Invocador permite ordenar los 3 slots activos, administrar el casillero (hasta 30 criaturas), combinar 4 fragmentos de mana pequeños en 1 grande para subir nivel y estadísticas, y guardar/cargar todo en archivo binario.

---

## Uso de IA y referencias

- **Uso de IA (~10% - 15%):** Se utilizo inteligencia artificial únicamente como apoyo en partes puntuales y complejas del desarrollo (alrededor de 10% a 15% del trabajo), principalmente para adaptar el código previo de OpenGL/GLUT hacia `rlgl` con `RenderTexture2D`, ajustar el dibujado de paneles 9-slice, depurar errores concretos de transiciones entre zonas.
- **Inspiración en foros y documentación de comunidad:** Para las mecánicas clásicas tipo RPG/Pokemon (formula de captura dependiente del HP faltante, contador de distancia con periodo de espera entre encuentros y tablas de aparición ponderadas por pesos) se tomo inspiración de explicaciones y ejemplos compartidos por la comunidad en:
  - **Bulbapedia** — *Catch rate* (relación entre HP máximo/actual y probabilidad de captura): <https://bulbapedia.bulbagarden.net/wiki/Catch_rate>
  - **PokeCommunity** — discusiones técnicas sobre lógica de pasos y seguridad tras combates en encuentros aleatorios (`pokecommunity.com`).
  - **Stack Overflow / GameDev Stack Exchange** — implementación estándar en C de selección aleatoria ponderada mediante suma acumulada de pesos (`stackoverflow.com`, `gamedev.stackexchange.com`).
  - **Reddit (`r/pokemon`, `r/gamedev`)** — hilos explicativos sobre sistemas de captura y aparición por pasos.
