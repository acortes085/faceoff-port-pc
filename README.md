# Face-Off para PC

Port nativo para Windows del juego de hockey sobre hielo **Face-Off** (Krisalis, 1991) de Amiga, en la versión M5 [cr SR]. Está escrito en C y usa SDL2.

No es un emulador. El código 68000 del original se ha pasado a C, rutina a rutina, a partir del desensamblado. Lo que se ha emulado del hardware del Amiga es lo justo para que el juego se vea y suene igual:

- la pantalla, que se pinta siguiendo la copper list;
- el Blitter;
- el sonido, con el chip Paula;
- las entradas: teclado, ratón y joystick.

| | |
|---|---|
| ![Menú principal](docs/menu.png) | ![Partido, repetición de la jugada](docs/partido.png) |
| ![Prórroga](docs/prorroga.png) | ![Secuencia de campeón](docs/campeon.png) |

## Qué funciona

Todo el juego original:

- **Menús** completos, la pantalla de créditos y la de opciones (nivel, duración, repetición…).
- **Partido amistoso**, con uno o dos jugadores.
- **Liga** de 30 equipos, con fase de grupos, octavos, cuartos, semifinales y final. Admite hasta 4 equipos humanos.
- **Modo entrenador**: alineación, entrenamiento, médico, noche libre y tácticas.
- **El partido completo**: presentación, saque, IA, porteros, peleas, árbitro, descansos con la Zamboni, prórroga en las eliminatorias y repetición de la jugada.
- **Sonido**: la música del menú, los efectos y el público del partido.
- **Secuencia de campeón** al ganar la liga. En el nivel más difícil sigue con la foto del equipo.
- **Grabar y cargar la liga**, en 5 ranuras dentro del propio juego.

## Cómo se juega

Descarga el zip de la última versión en **Releases**, que trae `faceoff.exe` y `SDL2.dll`, o compílalo tú mismo (ver más abajo).

Ejecuta `faceoff.exe`. En la misma carpeta tienen que estar estos archivos:

- `SDL2.dll`: de [SDL2 2.32.10](https://github.com/libsdl-org/SDL/releases/tag/release-2.32.10), en la versión x64 para MinGW. Va dentro del zip de Releases.
- `faceoff.adf`: la imagen de disquete *Face-Off - Ice Hockey (1991)(Krisalis)(M5)[cr SR].adf*, renombrada a `faceoff.adf`. **Tiene que ser exactamente esa versión** (ver la tabla de abajo): otras versiones del juego no funcionan.
- `cram_limpia.bin`: los primeros 512 KB de la Chip RAM del Amiga, sacados de un estado guardado de WinUAE con ese mismo disquete, en el menú principal recién cargado. Se explica paso a paso justo debajo.

**Los dos últimos no están en el repositorio**, porque contienen el juego original. Tienes que ponerlos tú.

### Qué `.adf` hace falta

Solo funciona con esta imagen. Comprueba que la tuya coincide:

| | |
|---|---|
| Nombre | `Face-Off - Ice Hockey (1991)(Krisalis)(M5)[cr SR].adf` |
| Tamaño | 901 120 bytes |
| CRC32 | `7E4D9F0A` |
| MD5 | `75f0348aa7b6bbca92a43253c69086ef` |
| SHA-1 | `b7c9c961f8dc8bef1a2d2ea8e949f8c8aa152eff` |

La variante `[f AGA AFL]` es otra imagen distinta y **no vale**. Para comprobarlo en Windows: `certutil -hashfile faceoff.adf MD5`.

### Cómo generar `cram_limpia.bin`

Solo hay que hacerlo una vez. Necesitas [WinUAE](https://www.winuae.net/), [Python 3](https://www.python.org/downloads/) y el `faceoff.adf`.

1. **Configura WinUAE** con un Amiga 500 de serie: procesador 68000, chipset OCS o ECS y 512 KB de Chip RAM. Hace falta una ROM de Kickstart 1.3 o 2.x, que WinUAE no incluye.
2. **Inserta `faceoff.adf`** (la versión de la tabla anterior) en DF0 y arranca. El juego carga solo.
3. **Espera al menú principal** y no toques nada más. Hazlo con el ratón quieto: el estado guardado también recoge la posición del ratón.
4. **Guarda el estado** desde la ventana de configuración de WinUAE (F12), en la pestaña *Savestates*, con el botón *Save state*. Llámalo `faceoff.uss`.
5. **Extrae la Chip RAM** con el script de este repositorio. Ponlo todo en la misma carpeta y ejecuta:

   ```
   python herramientas\extraer_cram.py faceoff.uss cram_limpia.bin
   ```

   Debe decir `Listo: cram_limpia.bin (524288 bytes)`.
6. **Copia `cram_limpia.bin`** junto a `faceoff.exe`.

Si el menú sale con la pantalla en negro, con el ratón descolocado o el juego no arranca, repite desde el paso 2 y guarda el estado cuando el menú esté completo.

### Controles

| | Teclas |
|---|---|
| Menús | Ratón (F1 alterna entre ratón y joystick) |
| Jugador 1 | Flechas + **M** para disparar (también Ctrl derecho o un mando) |
| Jugador 2 (solo en el partido) | **S** arriba, **X** abajo, **Z** izquierda, **C** derecha + **Ctrl izquierdo** |
| Pausa | P |
| Salir del partido | Esc (atajo del port, no existe en el original) |
| Soltar o capturar el ratón | F12 |

El resto del teclado funciona como el del Amiga, por ejemplo para escribir el nombre del entrenador.

### Grabar y cargar la liga

- **Grabar:** en la pantalla de la liga, pulsa el icono del disquete.
- **Cargar:** en el menú principal, pulsa el icono del disquete.

Cada ranura muestra el equipo, la fase de la liga y la fecha. Las partidas se guardan en `partidas\liga1.sav` … `liga5.sav`.

El original grababa en un disquete aparte. Esta parte es un diseño propio del port: guarda los mismos datos de la liga, pero en archivos de Windows.

## Cómo está hecho

El punto de partida es `cram_limpia.bin`, un volcado de los 512 KB de Chip RAM del Amiga hecho con WinUAE justo después de cargar el juego. Ese volcado ya contiene los gráficos, las fuentes, los datos y el código del menú. Lo demás (el motor del partido y las imágenes de la secuencia de campeón) se lee del disquete original, `faceoff.adf`, como hacía el juego.

El código se ha pasado a C de dos maneras:

- **A mano:** todos los menús, la liga, el texto, el dibujo de los jugadores, el marcador y las pantallas del partido. Cada función lleva en el nombre la dirección original; por ejemplo, `f_3da6_pantalla_liga` es la rutina de `0x3DA6`.
- **Con un traductor automático** del 68000 a C (`herramientas/traductor.py`): la lógica del partido (IA, físicas, porteros, estados), el reproductor de música y la secuencia de campeón. Genera `motor.inc`, `musica.inc` y `campeon.inc` a partir del desensamblado de Ghidra. El código generado imita los registros y los flags del 68000. Funciona igual que el original, pero no está pensado para leerse.

### Archivos

| Archivo | Qué es |
|---|---|
| `main.c` | Arranque |
| `amiga.c/h` | Ventana, entradas, sonido SDL, memoria del Amiga y espera de frame (50 Hz) |
| `video.c` | Pintado de la pantalla siguiendo la copper list, línea a línea |
| `blitter.c` | Emulación del Blitter |
| `audio.c` | Emulación de Paula (4 canales) |
| `texto.c` | Motor de texto del juego |
| `juego.c` | Menús, liga, modo entrenador (portado a mano) |
| `partido.c` | Motor del partido: partes portadas a mano y soporte del código traducido |
| `musica.c` | Música del menú (con `musica.inc`) |
| `campeon.c` | Secuencia de campeón (con `campeon.inc`) |
| `liga_disco.c` | Grabar y cargar la liga en ranuras |
| `disco.c` | Lectura del disquete (`faceoff.adf`) |
| `herramientas/` | El traductor del 68000 a C (los desensamblados de Ghidra de los que parte no se incluyen) |

## Compilar

Hace falta `gcc` (MinGW-w64, por ejemplo de MSYS2 o WinLibs) y SDL2 2.32.10 para MinGW. `build.bat` busca SDL2 en `..\SDL2-devel-2.32.10-mingw\`.

```
build.bat
```

Genera `faceoff.exe`. Para que funcione, `SDL2.dll` tiene que estar en la misma carpeta.

## Licencia

El código de este port se publica con licencia [MIT](LICENSE). La licencia solo cubre el código del port, no el juego original.

**Excepción:** `motor.inc`, `musica.inc` y `campeon.inc` los genera `traductor.py` traduciendo automáticamente el código 68000 del juego original. Son una obra derivada del código de Krisalis, así que la licencia MIT **no** los cubre. Se incluyen para que el port se pueda compilar sin pasos extra.

## Aviso

Face-Off es © 1991 Krisalis Software. Este proyecto es una reconstrucción hecha por afición. Los archivos `cram_limpia.bin` y `faceoff.adf` contienen el juego original y no deben distribuirse.
