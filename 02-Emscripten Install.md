# 🧠 Setup de Emscripten en WSL2 (Ubuntu) desde una carpeta compartida con Windows

Este proyecto documenta el proceso de instalación y configuración de **Emscripten SDK (`emsdk`)** sobre **WSL2 (Ubuntu)**, accediendo a los archivos desde una carpeta compartida con Windows (`/mnt/c/...`).

---

## ✅ Requisitos previos

* Tener **WSL2** instalado con una distro como **Ubuntu**.
* Tener acceso a la carpeta de Windows donde está el proyecto (ej: `C:\Users\<tu-usuario>\...`).
* Tener `git` y `dos2unix` instalados en WSL:

```bash
sudo apt update && sudo apt install git dos2unix build-essential python3 curl
```

---

## 📁 Estructura esperada

```bash
/mnt/c/Users/Josec/OneDrive/Escritorio/emscripten/emsdk
```

> ⚠️ Este proyecto se clonó o copió desde Windows, por lo tanto algunos archivos `.sh` vienen con formato de línea **CRLF**, lo que rompe la ejecución en Bash.

---

## ὒ7 Pasos para instalar Emscripten

1. Entrar al directorio donde está el `emsdk`:

```bash
cd /mnt/c/Users/Josec/OneDrive/Escritorio/emscripten/emsdk
```

2. Arreglar el formato de los scripts:

```bash
dos2unix emsdk
dos2unix emsdk_env.sh
```

> O convertir todos los `.sh` si hace falta:

```bash
find . -name "*.sh" -exec dos2unix {} +
```

3. Instalar Emscripten:

```bash
./emsdk install latest
```

4. Activar el SDK:

```bash
./emsdk activate latest
```

5. Cargar las variables de entorno en la terminal actual:

```bash
source ./emsdk_env.sh
```

6. Verificar instalación:

```bash
emcc -v
```

Deberías ver algo como:

```txt
emcc (Emscripten gcc/clang-like replacement) 4.0.15
Target: wasm32-unknown-emscripten
```

---

## 🚀 Compilar un hello world a WebAssembly

1. Crear un archivo `hello.c`:

```c
#include <stdio.h>

int main() {
    printf("\u00a1Hola desde WebAssembly!\n");
    return 0;
}
```

2. Compilarlo:

```bash
emcc hello.c -o hello.html
```

3. Servirlo localmente:

```bash
python3 -m http.server
```

Y abrir `http://localhost:8000/hello.html` en el navegador.

---

## ⚙️ Hacer que Emscripten esté siempre disponible

Agregá esto al final de tu `~/.bashrc` o `~/.zshrc`:

```bash
source /mnt/c/Users/Josec/OneDrive/Escritorio/emscripten/emsdk/emsdk_env.sh
```

Así cada vez que abras WSL, `emcc` y el entorno de Emscripten estarán listos.

---

## 🧬 Notas últiles

* **No uses `npm install emscripten`**: Emscripten no se instala por npm, es una toolchain de compilación en C/C++.
* Si trabajás sobre `/mnt/c/...`, vas a tener performance más baja que en el sistema de archivos de WSL (`/home/<user>`). Para builds grandes, considerá copiar el proyecto a WSL.
* OneDrive puede generar problemas si sincroniza archivos a medias. Asegurate de que los archivos estén disponibles localmente.

---

## 🧪 Referencias

* [https://emscripten.org/docs/getting_started/downloads.html](https://emscripten.org/docs/getting_started/downloads.html)
* [https://github.com/emscripten-core/emsdk](https://github.com/emscripten-core/emsdk)
