# Auto Decorate (Geode v6.1.0 / GD 2.2091, Windows)

Mod de editor: botón "Deco" -> popup con estilo, capas, densidad y semilla.
Aplica fondo, efectos, partículas y decoración con objetos/triggers nativos.

## Compilar en local (Windows 11)
Requisitos: Visual Studio 2022 (carga "Desarrollo para el escritorio con C++"), CMake, Geode CLI.

    geode sdk install            # solo la primera vez
    geode sdk update             # asegúrate de tener v6.x
    geode sdk install-binaries
    cd auto-decorate
    geode build                  # genera build/tuusuario.auto-decorate.geode

Copia el .geode a `Geometry Dash/geode/mods/` y reinicia el juego.

## Publicar versiones (GitHub Actions)
    git tag v1.0.0 && git push --tags
El workflow compila, empaqueta y adjunta el .geode a un Release.

## Antes de subir un nivel decorado
1. Aplica el estilo, juega el nivel completo en el editor y comprueba que todo es atravesable.
2. Usa "Log obj." sobre un trigger puesto a mano y compara sus keys con src/core/NativeIds.hpp (marcadas [VERIFY]).
3. Reaplicar siempre limpia lo anterior; "Limpiar" elimina solo lo creado por el mod.
