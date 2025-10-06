# 📚 Emscripten & WebAssembly – Guía Completa + Proyecto Canvas

Este README es un recorrido completo desde la teoría básica de WebAssembly hasta la práctica con **Emscripten** y un proyecto final animando círculos en un `<canvas>` del navegador.

---

## 🧠 Introducción a WebAssembly

En la sección anterior del curso aprendimos a usar un **módulo WebAssembly** en el navegador usando la API estándar de JavaScript. Eso está buenísimo para entender los fundamentos, pero en la práctica, **Emscripten** simplifica muchísimo el proceso.

* **WebAssembly** es un formato binario que corre en el navegador con performance casi nativa.
* Antes compilábamos C/C++ a WebAssembly usando compiladores online, pero ahora queremos hacerlo nosotros mismos para tener control total.

---

## 🔧 ¿Qué es Emscripten?

Emscripten es un compilador LLVM → JavaScript/WebAssembly. Originalmente se enfocaba en compilar C a JavaScript, pero con la llegada de WebAssembly su foco cambió a generar `.wasm` y glue code listo para usar en la web.

* **Bundled LLVM/Clang**: Incluye todas las herramientas necesarias.
* **Preamble JS**: Librería JavaScript para interactuar con C (strings, memoria, etc.).
* **Librería Emscripten en C**: Helpers para vincular C con eventos del navegador (HTML5 bindings).
* **Glue Code**: Automatiza la carga e instanciación del `.wasm`.

Hoy en día no hay otro toolset tan maduro como Emscripten.

---

## 🛠 Instalación de Emscripten (WSL/Linux/Windows/Mac)

En vez de usar compiladores online, instalamos Emscripten localmente. En WSL, por ejemplo:

```bash
sudo apt update && sudo apt install git dos2unix build-essential python3 curl

git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
dos2unix emsdk emsdk_env.sh
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

Con esto `emcc -v` ya te muestra la versión instalada.

---

## 🔨 Compilación básica con Emscripten

Emscripten puede generar tres tipos de salida:

1. **.html + .js + .wasm** – Página lista para probar.
2. **.js + .wasm** – Glue code JS + módulo WebAssembly.
3. **Solo .wasm** – Módulo suelto (con `-s SIDE_MODULE=1`).

Ejemplo:

```bash
# Compilar C → WASM + JS + HTML demo
encc demo.c -o public/demo.html

# Compilar C → WASM + JS
encc demo.c -o public/demo.js

# Compilar C → solo WASM
encc demo.c -s SIDE_MODULE=1 -o public/demo.wasm
```

---

## 🚀 Optimización con Emscripten

Podés optimizar con `-O`:

```bash
encc demo.c -O2 -o public/demo.js
```

Esto reduce significativamente el tamaño de `.js` y `.wasm`, acelerando la carga.

También podés **prepend/append** tu propio JS al generado por Emscripten:

```bash
encc demo.c -o public/demo.js --post-js ready.js
```

---

## 🏗 Exportar funciones de C a JS

Para llamar funciones C desde JavaScript, las exportás con `-s EXPORTED_FUNCTIONS`:

```bash
encc lib/hello.c -s WASM=1 -s EXPORTED_FUNCTIONS="['_getNum','_main','_getDoubleNum','_greet']" -o public/demo.js
```

Luego en JS podés usar:

```js
// Llamar función C directamente con guión bajo
_getNum()

// Usar helper ccall
cmp.cwrap('greet', 'string', ['string'])('John')
```

Emscripten incluye `ccall` y `cwrap`:

* **ccall**: Llama una función C inmediatamente.
* **cwrap**: Crea un wrapper JS reutilizable para llamar la función.

Esto simplifica el manejo de strings, punteros y argumentos.

---

## 🔄 Llamar funciones JS desde C

Podés ejecutar código JS desde C usando `emscripten_run_script`:

```c
#include <emscripten.h>

int main() {
  emscripten_run_script("console.log('Hola desde C')");
  emscripten_run_script_async("console.log('Hola async desde C')", 2000);
  int jsVal = emscripten_run_script_int("getNum()");
}
```

Esto te deja invocar JS y recibir valores enteros o strings.

---

## 🖌 Proyecto Canvas – Animación de Círculos

### 📁 Estructura del proyecto

```
canvas_proyect/
├── lib/
│   └── canvas.c       # Código C de la animación
├── public/
│   ├── canvas.js      # JS generado por Emscripten
│   ├── canvas.wasm    # WebAssembly generado por Emscripten
│   └── index.html     # Página HTML con canvas
└── server.js          # Servidor Express para servir /public
```

### 📝 Código C (`lib/canvas.c`)

* Define `NUM_CIRCLES` (500 círculos).
* Inicializa posiciones, colores y velocidades.
* Actualiza posiciones detectando colisiones con bordes.
* Expone `getCircles()` para que JS lea la memoria y renderice.
* Usa `EM_ASM` para iniciar el render en JS.

### 📝 Código HTML (`public/index.html`)

* Crea un `<canvas>` y carga `canvas.js`.
* Define la función `render()` en JS que:

  * Llama `_getCircles(canvas.width, canvas.height)`
  * Lee los datos en un `Int32Array` de `Module.buffer`
  * Dibuja cada círculo en el canvas
  * Llama `requestAnimationFrame` para animación continua.

### ⚙️ Compilación del proyecto

```bash
emcc lib/canvas.c -s WASM=1 -s EXPORTED_FUNCTIONS="['_main','_getCircles']" -o public/canvas.js
```

Esto genera `canvas.js` y `canvas.wasm` en `/public`.

### 🚀 Ejecución

Con el servidor Node incluido:

```bash
node server.js
```

Esto sirve `public/` en `http://localhost:2222` con MIME correcto para `.wasm`.

Abrí `http://localhost:2222` en tu navegador y vas a ver **500 círculos animándose** dentro del canvas.

### 🧠 Qué aprendemos con este proyecto

* Cómo Emscripten puede exportar estructuras C y que JS las lea como `TypedArray`.
* Cómo separar lógica pesada en C y la visualización en JS.
* Cómo manejar memoria compartida (punteros, arrays) entre WASM y JS.
* Cómo automatizar compilación (`build.sh`) y servir con Express.

---

## 📚 Resumen

* **Emscripten** simplifica la compilación de C/C++ a WebAssembly.
* Permite exportar funciones y estructuras a JavaScript fácilmente.
* Incluye helpers (`ccall`, `cwrap`) para trabajar con tipos complejos.
* Podés invocar JS desde C con `emscripten_run_script`.
* Proyecto final: Animación de círculos usando C para lógica y JS para render.