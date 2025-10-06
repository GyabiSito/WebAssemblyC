# 🚀 Proyecto WASM + Express: Starter Kit desde C a WebAssembly

Este proyecto es una guía paso a paso para compilar código C a WebAssembly (WASM), servirlo con Express en Node.js y consumirlo desde el navegador usando memoria personalizada.

---

## 📦 Estructura del proyecto

```
wasm/
├── server.js              # Servidor Express para servir archivos estáticos y .wasm
├── public/
│   ├── index.html         # Frontend que carga y usa el módulo WASM
│   └── main.wasm          # Archivo .wasm compilado desde C
├── src/
│   └── main.c             # Código fuente en C
├── build.sh               # Script para compilar C a WASM
└── README.md
```

---

## 🧠 ¿Qué hace este proyecto?

* Compila C a WebAssembly usando `emcc`.
* Expone funciones de C al navegador.
* Llama funciones JavaScript desde C usando `imports`.
* Usa memoria personalizada (`WebAssembly.Memory`) compartida entre C y JS.
* Decodifica `char*` desde C como strings en JS.

---

## 🛠️ Requisitos

* Node.js (v16+)
* Emscripten SDK

---

## ⚙️ Instalación de Emscripten

```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

---

## ⚙️ Código fuente en C (`src/main.c`)

```c
#include <string.h>

extern void consoleLog(int);
extern void strLog(const char*, int);

int getDoubleNumber(int x) {
    int result = x * 2;
    consoleLog(result);
    return result;
}

void greet() {
    const char* message = "Hola desde C via WASM";
    strLog(message, strlen(message));
}
```

---

## 🧱 Compilación a `.wasm` (`build.sh`)

```bash
#!/bin/bash
emcc src/main.c -o public/main.wasm \
  -s EXPORTED_FUNCTIONS='["_getDoubleNumber", "_greet"]' \
  -s STANDALONE_WASM=1 \
  -Wl,--no-entry \
  -Wl,--allow-undefined
```

## 📊 build.sh explicado paso a paso

Este script compila el código C ubicado en `src/main.c` hacia un archivo WebAssembly (`main.wasm`) ubicado en `public/`. A continuación se explica línea por línea:


```bash
emcc src/main.c -o public/main.wasm \
```

* `emcc`: compilador de Emscripten.
* `src/main.c`: archivo fuente en C.
* `-o public/main.wasm`: genera el binario `.wasm` en la carpeta `public/`.

---

```bash
  -s EXPORTED_FUNCTIONS='["_getDoubleNumber", "_greet"]' \
```

* Exporta funciones para que puedan ser accedidas desde JS.
* El guion bajo (`_`) es necesario por convención de Emscripten.

---

```bash
  -s STANDALONE_WASM=1 \
```

* Genera un `.wasm` completamente independiente.
* No requiere `main.js` ni glue code.
* Ideal para usar con `WebAssembly.instantiateStreaming()` en JS moderno.

---

```bash
  -Wl,--no-entry \
```

* Informa al linker que **no existe una función `main()`**.
* Esto evita errores al no tener punto de entrada como en apps C tradicionales.

---

```bash
  -Wl,--allow-undefined
```

* Permite referencias a funciones que **no están implementadas en C**, porque las vas a importar desde JS (como `consoleLog` o `strLog`).

---

## 🧰 En resumen:

| Flag                    | Qué hace                                   |
| ----------------------- | ------------------------------------------ |
| `-o public/main.wasm`   | Salida del binario wasm                    |
| `-s EXPORTED_FUNCTIONS` | Expone funciones al entorno JS             |
| `-s STANDALONE_WASM=1`  | Crea un `.wasm` puro sin dependencias      |
| `-Wl,--no-entry`        | No requiere `main()` como punto de entrada |
| `-Wl,--allow-undefined` | Permite importar funciones desde JS        |


---

## 🌐 Servidor Express (`server.js`)

```js
const express = require('express');
const app = express();

app.use(express.static('public', {
  setHeaders: (res, path) => {
    if (path.endsWith('.wasm')) {
      res.set('Content-Type', 'application/wasm');
    }
  }
}));

app.listen(3000, () => {
  console.log('Servidor corriendo en http://localhost:3000');
});
```

---

## 🖥️ HTML + JS (`public/index.html`)

```html
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>WASM + Express</title>
</head>
<body>
  <h1>WASM Demo</h1>
  <script>
    const wasmMemory = new WebAssembly.Memory({ initial: 2, maximum: 10 });

    const readMemStr = (offset, length) => {
      const buffer = new Uint8Array(wasmMemory.buffer, offset, length);
      const str = new TextDecoder('utf8').decode(buffer);
      window.dispatchEvent(new CustomEvent('wasmValue', { detail: str }));
    };

    window.addEventListener('wasmValue', (e) => {
      console.log('WASM dijo:', e.detail);
    });

    const imports = {
      env: {
        consoleLog: console.log,
        strLog: readMemStr,
        memory: wasmMemory
      }
    };

    WebAssembly.instantiateStreaming(fetch('./main.wasm'), imports)
      .then(({ instance }) => {
        console.log('WASM listo');
        window.wasm = instance;
        instance.exports.getDoubleNumber(100);
        instance.exports.greet();
      });
  </script>
</body>
</html>
```

## 📂 WASM desde JS: lectura de memoria, imports y ejecución

---

### 🔎 Lectura de strings desde memoria

```js
const readMemStr = (offset, length) => {
  const buffer = new Uint8Array(wasmMemory.buffer, offset, length);
  const str = new TextDecoder('utf8').decode(buffer);
  window.dispatchEvent(new CustomEvent('wasmValue', { detail: str }));
};

window.addEventListener('wasmValue', (e) => {
  console.log('WASM dijo:', e.detail);
});
```

#### ¿Por qué es necesario esto?

En C, cuando usamos:

```c
strLog("Hola desde C via WASM");
```

...lo que en realidad pasa es que se le pasa a JS un **puntero a memoria** (ej. `ptr = 1024`) que apunta al inicio de esa string. Pero JS **no sabe cuándo termina** esa cadena.

Por eso, en C usamos:

```c
strLog(message, strlen(message));
```

Entonces desde JS recibimos:

* `offset`: inicio del string en memoria WASM
* `length`: cantidad de bytes a leer

Y lo leemos con:

```js
new Uint8Array(memory.buffer, offset, length)
```

Luego lo decodificamos como UTF-8 con:

```js
new TextDecoder('utf8').decode(buffer)
```

Y para comunicarlo al resto de la app, disparamos un evento custom:

```js
window.dispatchEvent(new CustomEvent('wasmValue', { detail: str }))
```

---

### 🪧 Imports desde JS a C

```js
const imports = {
  env: {
    consoleLog: console.log,
    strLog: readMemStr,
    memory: wasmMemory
  }
};
```

Este objeto `imports` define todas las funciones y valores **que el módulo WASM espera recibir** desde afuera. Lo que declaraste como:

```c
extern void consoleLog(int);
extern void strLog(const char*, int);
```

Acá se resuelve con:

* `consoleLog`: mapeado directamente a `console.log` de JS.
* `strLog`: mapeado a la función `readMemStr()` que decodifica el string.
* `memory`: le pasamos nuestra instancia personalizada de `WebAssembly.Memory` (64KB por página).

> 🔗 Esto conecta C con JS. Todo lo que declaraste como `extern` en C debe estar presente en `imports.env`.

---

### 🚀 Carga del módulo WASM

```js
WebAssembly.instantiateStreaming(fetch('./main.wasm'), imports)
  .then(({ instance }) => {
    console.log('WASM listo');
    window.wasm = instance;
    instance.exports.getDoubleNumber(100);
    instance.exports.greet();
  });
```

#### ¿Qué pasa acá?

1. `fetch('./main.wasm')` descarga el binario desde el servidor.
2. `instantiateStreaming(...)` lo compila y lo instancia en una sola pasada (más eficiente).
3. `imports` se le pasa como contexto para resolver funciones externas.
4. Cuando está listo, obtenemos:

   * `instance`: la instancia del módulo WASM compilado.

#### ¿Qué hay en `instance`?

```js
instance.exports
```

Contiene todo lo que **exportaste en tu C** mediante `-s EXPORTED_FUNCTIONS`, por ejemplo:

```js
instance.exports.getDoubleNumber(100) // ejecuta esa función en C
instance.exports.greet()              // llama a strLog con puntero y len
```

Si querés ver todas las exports del módulo:

```js
console.log(WebAssembly.Module.exports(wasm.module));
```

Y si querés ver imports esperados:

```js
console.log(WebAssembly.Module.imports(wasm.module));
```

#### También podés acceder a la memoria:

```js
instance.exports.memory.buffer
```

Pero en este caso **ya se la pasamos** desde JS con `wasmMemory`, así que siempre que quieras leer algo desde C, lo hacés desde:

```js
wasmMemory.buffer
```

---

## 🧠 Resumen

* Desde C exportás funciones con `EXPORTED_FUNCTIONS` y declarás imports como `extern`.
* Desde JS le das esos imports, memoria, y funciones que necesitás que llame.
* El string en C es solo un puntero; en JS necesitás saber el `offset` y el `length`.
* `instantiateStreaming()` es la forma moderna de cargar y usar WASM.
* Los datos se comunican entre C y JS vía memoria compartida.



---

# 🚀 Correr el proyecto

### 1. Compilar el `.wasm`

```bash
chmod +x build.sh
./build.sh
```

### 2. Iniciar el servidor Express

```bash
node server.js
```

### 3. Abrir en el navegador

```
http://localhost:3000
```

Deberías ver:

* `getDoubleNumber(100)` loguea `200`
* `greet()` dispara un evento con el string leído desde memoria WASM

---

## 📚 Recursos

* [WebAssembly.org](https://webassembly.org/)
* [Emscripten Docs](https://emscripten.org/docs/)
* [Mozilla WebAssembly Guide](https://developer.mozilla.org/en-US/docs/WebAssembly)

---

## 🧠 Bonus: Explorar exports/imports

```js
console.log(WebAssembly.Module.exports(wasm.module));
console.log(WebAssembly.Module.imports(wasm.module));
```

Te muestra todas las funciones y memorias exportadas/importadas por el módulo.

---

## 🧨 Errores comunes

* `Incorrect MIME type` → asegurate que `.wasm` tenga `application/wasm`
* `undefined symbol` → olvidaste `--allow-undefined` o no importaste bien desde JS
* `memory mismatch` → asegurate de importar la misma instancia `WebAssembly.Memory`

---

## ✅ Listo para jugar

Ya tenés un entorno completo para:

* Compilar C a WebAssembly
* Servirlo con Node.js + Express
* Usarlo desde JS moderno con eventos, memoria y funciones import/export