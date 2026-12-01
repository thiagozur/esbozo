# Esbozo

Un editor de texto basado en bloques y comandos, desarrollado en C++17 con Qt 6 para Windows. El usuario escribe texto, termina una línea con un comando como `par;;` y continúa escribiendo. El documento puede exportarse como PDF o como archivo Markdown.

Documentación de usuario: [docs/guia.md](docs/guia.md)

## Requisitos

- Windows 10 u 11 (64 bits).
- Qt 6.12 para MSVC 2022 (`msvc2022_64`), con el complemento **Qt Multimedia** (opcional, pero necesario para los efectos de sonido).
- Visual Studio 2022 Build Tools (MSVC).
- CMake 3.16 o superior.

## Estructura del proyecto

```text
src/core/    modelo del documento, procesador de comandos, renderizadores (gráficos, ecuaciones y tablas), exportación a PDF
src/io/      archivos de proyecto (.sbz), exportación a Markdown, herramientas para CSV
src/ui/      ventana principal, widgets de bloques, asistentes, tema visual, fondo, sonidos, diálogos nativos
resources/   tipografías (y sus licencias), sonidos, ícono, plantilla de recursos de Windows
docs/        guía de usuario
```

## Características que se pueden modificar

- **Apariencia visual**: `src/ui/Theme.hpp`. Incluye colores, tamaños de fuente, `pageMarginInches`, `maxContentWidth`, `pageMarginVerticalInches`, `verticalMarginStartHeight`, `maxContentHeight`, `fadeHeight`, `transitionMs` y `toastMs`.
- **Fondo**: `src/main.cpp`, en la línea `Backdrop::preset ("subtle")`. Los estilos disponibles son `flat`, `dots`, `beams`, `grain` y `subtle`, o se puede dejar el estilo por defecto.
- **Sonidos**: se pueden reemplazar los cinco archivos WAV de `resources/sounds/` (manteniendo sus nombres). Deben utilizar PCM sin comprimir, preferentemente de 16 bits.
- **Fuentes**: la interfaz utiliza Titillium Web y Chakra Petch; los PDF utilizan Vollkorn. Todas están incluidas en `resources/fonts/` (archivos TTF estáticos, con licencia SIL OFL). Si se quiere se puede usar otra fuente; una vez agregados los archivos, incluirlos en `resources/resources.qrc` y en `Theme::loadBundledFonts`.

## Licencia

Licencia MIT. Los componentes de terceros se detallan en `THIRD_PARTY_NOTICES.txt`.
