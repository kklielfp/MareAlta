#!/bin/bash
set -eu
NDK=${NDK:-../sdk/android-ndk-r27c}
for target in arm64-v8a:aarch64-linux-android armeabi-v7a:armv7a-linux-androideabi x86_64:x86_64-linux-android; do
 abi=${target%:*}
 mkdir -p build/lib/$abi
 "$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/${target#*:}26-clang++" -shared -fPIC -O2 -std=c++17 -static-libstdc++ -Wl,-z,max-page-size=16384 -Wl,--gc-sections -fvisibility=hidden -ffunction-sections -fdata-sections -Wl,-s game/main.cpp -o build/lib/$abi/libmare.so -lGLESv3 -llog
done
