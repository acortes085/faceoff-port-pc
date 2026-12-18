@echo off
setlocal
rem ============================================================
rem  Compila faceoff.exe con gcc (MinGW-w64: WinLibs / MSYS2) y SDL2 2.32.10 x64
rem
rem  Uso:
rem    build.bat                 compila con -O2
rem    build.bat debug           compila con -O0 -g (para depurar)
rem
rem  SDL2 (paquete "SDL2-devel-2.32.10-mingw.tar.gz"):
rem    https://github.com/libsdl-org/SDL/releases/tag/release-2.32.10
rem  Por defecto se busca en ..\SDL2-devel-2.32.10-mingw\SDL2-2.32.10\x86_64-w64-mingw32
rem  Si lo tienes en otro sitio, define la variable SDL antes de ejecutar:
rem    set SDL=C:\libs\SDL2-2.32.10\x86_64-w64-mingw32
rem ============================================================

cd /d "%~dp0"

if not defined SDL set "SDL=..\SDL2-devel-2.32.10-mingw\SDL2-2.32.10\x86_64-w64-mingw32"

where gcc >nul 2>nul
if errorlevel 1 (
    echo ERROR: no se encuentra gcc en el PATH. Instala MinGW-w64 ^(WinLibs o MSYS2^).
    exit /b 1
)

if not exist "%SDL%\include\SDL2\SDL.h" (
    echo ERROR: no se encuentra SDL2 en "%SDL%"
    echo Descargalo de https://github.com/libsdl-org/SDL/releases/tag/release-2.32.10
    echo y define la variable SDL con la ruta a x86_64-w64-mingw32.
    exit /b 1
)

set "OPT=-O2"
if /i "%~1"=="debug" set "OPT=-O0 -g"

echo Compilando con %OPT% ...
gcc %OPT% -Wall -Wextra -I"%SDL%\include\SDL2" ^
    main.c amiga.c video.c blitter.c juego.c texto.c disco.c partido.c audio.c musica.c campeon.c liga_disco.c ^
    -o faceoff.exe -L"%SDL%\lib" -lmingw32 -lSDL2main -lSDL2 -static-libgcc
if errorlevel 1 (
    echo ERROR de compilacion
    exit /b 1
)

rem SDL2.dll tiene que estar junto al .exe
if not exist SDL2.dll (
    if exist "%SDL%\bin\SDL2.dll" (
        copy /y "%SDL%\bin\SDL2.dll" . >nul
        echo Copiada SDL2.dll
    ) else (
        echo AVISO: falta SDL2.dll junto a faceoff.exe
    )
)

rem Archivos del juego original: no estan en el repositorio
if not exist faceoff.adf      echo AVISO: falta faceoff.adf ^(el disquete original^)
if not exist cram_limpia.bin  echo AVISO: falta cram_limpia.bin ^(volcado de Chip RAM hecho con WinUAE^)

echo OK: faceoff.exe
endlocal
