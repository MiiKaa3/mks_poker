#!/usr/bin/bash

for p in native-debug native-release wasm; do
    cmake --preset "$p" && cmake --build --preset "$p" || break
done

