#!/bin/bash
# Собирает заглушку wintrust.dll для обеих разрядностей в каталог build/ рядом со скриптом.
set -euo pipefail
cd "$(dirname "$(readlink -f "$0")")"
mkdir -p build
for arch in x86_64 i686; do
    CC="${arch}-w64-mingw32-gcc"
    command -v "$CC" >/dev/null || { echo "нет компилятора $CC (dnf install mingw64-gcc / apt install gcc-mingw-w64)"; exit 1; }
    log=$(mktemp)
    if ! "$CC" -shared -o "build/wintrust-${arch}.dll" wintrust_stub.c wintrust.def \
            -Wl,--enable-stdcall-fixup -Wl,--kill-at -Wl,--subsystem,windows -s 2> "$log"; then
        cat "$log"; rm -f "$log"; exit 1
    fi
    grep -v '^Use ' "$log" || true
    rm -f "$log"
    echo "собрано build/wintrust-${arch}.dll ($(stat -c%s "build/wintrust-${arch}.dll") байт)"
done
