emcc src/main.c -o public/main.wasm \
  -s EXPORTED_FUNCTIONS='["_getDoubleNumber", "_greet"]' \
  -s STANDALONE_WASM=1 \
  -Wl,--no-entry \
  -Wl,--allow-undefined