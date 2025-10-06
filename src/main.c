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