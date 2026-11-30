# Esbozo: guía de uso

Esbozo es un editor de texto que se maneja principalemente con el teclado. Se escribe el texto normalmente y, al final de una línea, un **comando** (por ejemplo `par;;`) para crear el siguiente bloque. Al final, se puede exportar el archivo a Markdown o PDF, con un formato preestablecido.

## La idea básica

- Un documento es una lista de **bloques**: título, subtítulo, párrafo, gráfico, imagen, ecuación y tabla.
- Siempre hay un **bloque activo**: el que está en el marco de edición. En la esquina superior derecha del marco se puede ver el tipo de bloque (se muestra el comando correspondiente `par;;`, `ttl;;`, ...).
- Para crear un bloque nuevo **después del activo**, se escribe un comando al final del texto y luego se presiona **Enter**.

## Comandos

| Comando | Función |
|---|---|
| `par;;` | Nuevo párrafo |
| `ttl;;` | Nuevo título |
| `sttl;;` | Nuevo subtítulo |
| `grf;;` | Nuevo gráfico (inicia un asistente guiado) |
| `ft;;` | Nueva imagen (abre el selector de archivos) |
| `eq;;` | Nueva ecuación (acepta formato LaTeX) |
| `tbl;;` | Nueva tabla (desde un CSV, con un asistente guiado) |
| `cpar;;` `cttl;;` `csttl;;` | Convierten el bloque activo en párrafo, título o subtítulo |
| `rst;;` | Vacía el bloque activo (en gráficos, imágenes y tablas vuelve a empezar el asistente) |
| `del;;` | Elimina el bloque activo |
| `can;;` | Cancela un asistente activo |

## Atajos de teclado

| Atajo | Función |
|---|---|
| `Ctrl+↑` o `Ctrl+,` | Bloque anterior |
| `Ctrl+↓` o `Ctrl+.` | Bloque siguiente |
| Doble clic en un bloque | Activación del bloque |
| `Tab` | Llevar el cursor al final del bloque |
| `Ctrl+B` | Negrita (toggle) |
| `Ctrl+K` | Cursiva (toggle) |
| `Ctrl+N` | Proyecto nuevo |
| `Ctrl+O` | Abrir proyecto |
| `Ctrl+S` | Guardar |
| `Ctrl+Shift+S` | Guardar como |
| `Ctrl+E` | Exportar (PDF o Markdown) |
| `Ctrl+M` | Activar o desactivar los sonidos |

Al cerrar la ventana, abrir o crear un proyecto el programa verifica que no haya cambios sin guardar en el proyecto actual, y sugiere guardarlos en caso de haberlos. En la barra de título aparece un `*` mientras haya cambios pendientes.

## Asistentes guiados

Mientras un asistente está activo, el marco se vuelve celeste y la esquina muestra el paso (por ejemplo `grf;; · 3/9`). Debe escribirse la respuesta deseada para cada paso y luego apretar Enter. Si el usuario se equivoca, suena el aviso de error y se borra lo que esté escrito. **No se puede cambiar de bloque hasta terminar o cancelar con `can;;`.**

**Gráfico (`grf;;`)**
1. `lin` (línea) o `sct` (dispersión).
2. `csv` (archivo) o `man` (entrada manual).
3. Con `csv`: se elige el archivo y se sigue en el paso de escalas. Con `man`: nombre de X, valores de X separados por comas, nombre de Y, valores de Y.
4. Escala del eje X y del eje Y: `lin` o `log`.
5. Descripción (el título del gráfico).

**Tabla (`tbl;;`)**
1. Se elige el archivo CSV.
2. ¿La primera fila tiene los nombres de las columnas? `s` o `n`.
3. ¿La primera columna tiene los nombres de las filas? `s` o `n`.
4. Título de la tabla.

**Exportar (`Ctrl+E`)**: `md` (Markdown) o `pdf`.

## Archivos CSV esperados

- **Gráficos**: la primera fila son los nombres, la primera columna es X y cada columna siguiente es una serie. Separadores admitidos: coma, punto y coma o tab. Se espera **punto decimal** (`3.14`).
- **Tablas**: se detecta solo el separador, se aceptan comillas y también la coma decimal cuando el separador es `;`. Funcionan los archivos UTF-8 y los guardados por Excel en Windows.

## Formato de texto

Los títulos, subtítulos y párrafos aceptan **negrita** y *cursiva* con `Ctrl+B` y `Ctrl+K`. Internamente se guardan como `**negrita**` y `*cursiva*`. Si se quiere escribir un asterisco literal, es necesario usar una barra de escape: `\*`.

## Ecuaciones

El bloque de ecuación se escribe en LaTeX y se dibuja dentro del programa (no hace falta instalar nada). Se admiten:

- Fracciones y raíces: `\frac{a}{b}`, `\dfrac`, `\binom{n}{k}`, `\sqrt{x}`, `\sqrt[3]{x}`.
- Subíndices y superíndices: `x_i`, `x^2`, `e^{-x^2}`.
- Sumas, productos, integrales y límites: `\sum_{n=1}^{\infty}`, `\prod`, `\int`, `\iint`, `\oint`, `\lim_{x \to 0}`, `\max`, `\min`.
- Paréntesis adaptativos: `\left( ... \right)`, con `[ ]`, `\{ \}`, `|`, `\langle \rangle`.
- Matrices y casos: `\begin{pmatrix} a & b \\ c & d \end{pmatrix}` (también `matrix`, `bmatrix`, `vmatrix`, `Vmatrix`, `Bmatrix`), `\begin{cases} ... \end{cases}` y `\begin{aligned} ... \end{aligned}`.
- Letras griegas (`\alpha`, `\Omega`, ...), símbolos (`\infty`, `\partial`, `\nabla`, `\pm`, `\cdot`, `\times`, `\leq`, `\neq`, `\to`, ...) y funciones (`\sin`, `\cos`, `\ln`, `\exp`, ...).
- Acentos: `\vec{a}`, `\hat{x}`, `\bar{x}`, `\overline{AB}`, `\underline{x}`, `\dot{x}`, `\tilde{x}`.
- Texto y fuentes: `\text{ si }`, `\mathrm{}`, `\mathbf{}`, `\mathbb{R}`.
- Espacios: `\,` `\;` `\quad` `\qquad`. Un `\\` fuera de un entorno apila líneas.

Los comandos que no se admiten se muestran en rojo, para poder ver el problema fácilmente. Las ecuaciones se numeran automáticamente en orden de ingreso.

## Imágenes

Formatos admitidos: PNG y JPG. En la exportación a PDF se guardan a 200 ppp sin recomprimir los archivos originales.

## Exportación

**PDF**: Hoja A4 con márgenes de una pulgada. Texto en Vollkorn 12 pt justificado, títulos centrados en negrita y subrayados (16 pt), subtítulos en cursiva (14 pt). Las imágenes ocupan el 50 % del ancho; los gráficos, tablas y ecuaciones, el 75 %. Las ecuaciones llevan número a la derecha; las imágenes, gráficos y tablas no se numeran. Las páginas se numeran abajo. El **primer título** es el título del documento. Las tablas largas se cortan entre filas de ser necesario (sin repetir el encabezado).

**Markdown**: Se genera un `.md` y una carpeta `images/` con las imágenes copiadas y los gráficos como PNG. Los títulos quedan como `#`, los subtítulos como `###`, las ecuaciones entre `$$ ... $$` y las tablas como tablas Markdown.

## Archivos de proyecto

Los proyectos se guardan como `.sbz`, un archivo de texto (JSON). Contiene todo el contenido, incluidos los datos de los gráficos y las tablas, por lo que no depende de los CSV originales. Las imágenes sí se guardan por su ruta; si se mueve una imagen de lugar, el proyecto no la va a encontrar.

## Sonidos

Hay cinco sonidos: crear bloque, eliminar bloque, cambiar de bloque, terminar o cancelar un asistente, y error. `Ctrl+M` los activa o desactiva.
