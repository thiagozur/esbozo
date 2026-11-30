# Esbozo

Un editor de texto basado en bloques y comandos, desarrollado en C++17 con Qt 6 para Windows. El usuario escribe texto, termina una línea con un comando como `par;;` y continúa escribiendo. El documento puede exportarse como PDF o como archivo Markdown.

Documentación de usuario: [docs/guia.md](docs/guia.md)

## Requisitos

- Windows 10 u 11 (64 bits).
- Qt 6.12 para MSVC 2022 (`msvc2022_64`), con el complemento **Qt Multimedia** (opcional, pero necesario para los efectos de sonido).
- Visual Studio 2022 Build Tools (MSVC).
- CMake 3.16 o superior.

## Compilación

La ubicación por defecto de Qt está configurada en el inicio de `CMakeLists.txt`. Para cambiarla sin modificar el archivo se puede usar:

```bash
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH=E:/E/Qt/6.12.0/msvc2022_64
cmake --build build --config Debug
```

En VS Code, con la extensión CMake Tools, seleccioná el kit "Visual Studio Community 2022 Release - amd64" y la variante Debug o Release antes de compilar.

Si no se encuentra Qt Multimedia, CMake muestra el mensaje "Failed to find optional Qt component" y el programa se compila sin sonido. En ese caso, `Ctrl+M` informa que los sonidos no están disponibles.

## Estructura del proyecto

```text
src/core/    modelo del documento, procesador de comandos, renderizadores (gráficos, ecuaciones y tablas), exportación a PDF
src/io/      archivos de proyecto (.sbz), exportación a Markdown, herramientas para CSV
src/ui/      ventana principal, widgets de bloques, asistentes, tema visual, fondo, sonidos, diálogos nativos
resources/   tipografías (y sus licencias), sonidos, ícono, plantilla de recursos de Windows
docs/        guía de usuario
installer/   script de Inno Setup
```

## Características que se pueden modificar

- **Apariencia visual**: `src/ui/Theme.hpp`. Incluye colores, tamaños de fuente, `pageMarginInches`, `maxContentWidth`, `pageMarginVerticalInches`, `verticalMarginStartHeight`, `maxContentHeight`, `fadeHeight`, `transitionMs` y `toastMs`.
- **Fondo**: `src/main.cpp`, en la línea `Backdrop::preset ("subtle")`. Los estilos disponibles son `flat`, `dots`, `beams`, `grain` y `subtle`, o se puede dejar el estilo por defecto.
- **Sonidos**: se pueden reemplazar los cinco archivos WAV de `resources/sounds/` (manteniendo sus nombres). Deben utilizar PCM sin comprimir, preferentemente de 16 bits.
- **Fuentes**: la interfaz utiliza Titillium Web y Chakra Petch; los PDF utilizan Vollkorn. Todas están incluidas en `resources/fonts/` (archivos TTF estáticos, con licencia SIL OFL). Si se quiere se puede usar otra fuente; una vez agregados los archivos, incluirlos en `resources/resources.qrc` y en `Theme::loadBundledFonts`.

## Licencia

Licencia MIT. Los componentes de terceros se detallan en `THIRD_PARTY_NOTICES.txt`.