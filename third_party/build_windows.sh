#!/usr/bin/env bash
# Cross-builds the Windows libraries of gt_native with the bundled Zig into the gitignored work/windows tree:
# zlib and SDL3 (static), FFmpeg (LGPL, DLLs, as build_ffmpeg.sh). AES comes from Windows itself (bcrypt.dll).
# Usage: GT_ZIG=<zig executable> third_party/build_windows.sh
set -euo pipefail

repo=$(cd "$(dirname "$0")/.." && pwd)
root="${GT_WINDOWS_ROOT:-$repo/work/windows}"
prefix="$root/install"
jobs="${JOBS:-4}"
export GT_ZIG GT_ZIG_TARGET=x86_64-windows-gnu
toolchain=(-G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_TOOLCHAIN_FILE="$repo/tools/native/zig-toolchain.cmake")

fetch() { # url sha256 -> unpacked in $root
    local file="$root/${1##*/}"
    [[ -f "$file" ]] || curl -fL --retry 3 -o "$file" "$1"
    printf '%s  %s\n' "$2" "$file" | sha256sum -c -
    tar -xf "$file" -C "$root"
}

mkdir -p "$root"
zlib=1.3.1
[[ -d "$root/zlib-$zlib" ]] || fetch "https://github.com/madler/zlib/releases/download/v$zlib/zlib-$zlib.tar.gz" \
    9a93b2b7dfdac77ceba5a558a580e74667dd6fede4585b91eefb60f03b72df23
mkdir -p "$prefix/lib" "$prefix/include" "$root/build-zlib"
(cd "$root/build-zlib" && for f in adler32 crc32 inflate inftrees inffast zutil deflate trees compress uncompr; do
    "$GT_ZIG" cc -target "$GT_ZIG_TARGET" -O2 -fno-sanitize=undefined -c "../zlib-$zlib/$f.c" -o "$f.o"
done && rm -f "$prefix/lib/libz.a" && "$GT_ZIG" ar rcs "$prefix/lib/libz.a" ./*.o)
cp "$root/zlib-$zlib/zlib.h" "$root/zlib-$zlib/zconf.h" "$prefix/include/"

sdl="${SDL3_VERSION:-3.4.22}"
[[ -d "$repo/work/sdl3/SDL3-$sdl" ]] || { echo "run third_party/build_sdl3.sh first: it fetches SDL3 $sdl" >&2; exit 1; }
cmake -S "$repo/work/sdl3/SDL3-$sdl" -B "$root/build-sdl3" "${toolchain[@]}" \
    -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TESTS=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_EXAMPLES=OFF \
    -DSDL_VULKAN=ON -DSDL_GPU=OFF -DSDL_RENDER=OFF -DSDL_OPENGL=OFF -DSDL_OPENGLES=OFF -DSDL_DIRECTX=OFF \
    -DSDL_CAMERA=OFF -DSDL_HAPTIC=OFF -DSDL_SENSOR=OFF -DSDL_DIALOG=OFF
cmake --build "$root/build-sdl3" -j "$jobs"
cmake --install "$root/build-sdl3"

ffmpeg=7.1.6
[[ -d "$root/ffmpeg-$ffmpeg" ]] || fetch "https://ffmpeg.org/releases/ffmpeg-$ffmpeg.tar.xz" \
    d1406dea139dba8b99409d78222272fe25fe30cc5dad7e11c70874f45e4ed17f
# aom_film_grain.o: see build_ffmpeg.sh.
sed -i 's/^OBJS-$(CONFIG_H264_SEI)                += h264_sei.o h2645_sei.o$/& aom_film_grain.o/' "$root/ffmpeg-$ffmpeg/libavcodec/Makefile"
# configure and make want one program per tool.
mkdir -p "$root/bin" "$root/build-ffmpeg"
cat > "$root/bin/gt-cc" <<EOF
#!/bin/bash
# Linker options for GNU ld that Zig does not know.
for a; do shift; case "\$a" in -Wl,--pic-executable*|-Wl,--disable-auto-image-base) ;; *) set -- "\$@" "\$a" ;; esac; done
exec "$GT_ZIG" cc -target $GT_ZIG_TARGET "\$@"
EOF
for tool in ar ranlib dlltool; do printf '#!/bin/sh\nexec "%s" %s "$@"\n' "$GT_ZIG" "$tool" > "$root/bin/gt-$tool"; done
chmod +x "$root"/bin/*
cd "$root/build-ffmpeg"
"../ffmpeg-$ffmpeg/configure" --prefix="$prefix" \
    --arch=x86_64 --target-os=mingw32 --enable-cross-compile --cc="$root/bin/gt-cc" --ar="$root/bin/gt-ar" \
    --ranlib="$root/bin/gt-ranlib" --cross-prefix="$root/bin/gt-" --nm=nm --strip=true --pkg-config=false \
    --disable-everything --disable-programs --disable-doc \
    --disable-avfilter --disable-avdevice --disable-swresample --disable-postproc --disable-network \
    --disable-autodetect --disable-x86asm --disable-debug \
    --enable-shared --disable-static --enable-avcodec --enable-avformat --enable-avutil --enable-swscale \
    --enable-decoder=h264,atrac3p,vorbis,flac,pcm_u8,pcm_s16le,pcm_s24le,pcm_s32le,pcm_f32le \
    --enable-demuxer=ogg,wav,flac --enable-parser=h264,flac \
    --disable-gpl --disable-version3 --disable-nonfree \
    --extra-cflags='-O2 -fno-sanitize=undefined'
# FFmpeg keeps its configure line in the DLLs: no folder of the building PC may travel in them.
sed -i "s#$root#.#g; s#$repo#.#g; s#$(dirname "$GT_ZIG")#zig#g" config.h
make -j "$jobs"
make install
# The launcher's decoder of the menu music, beside the DLLs it loads.
# It takes paths of any letters, as gt_native does (runtime/native/utf8.manifest).
"$GT_ZIG" rc /fo "$root/utf8.res" "$repo/runtime/native/utf8.rc"
"$root/bin/gt-cc" -O2 -std=c11 -Wall -Wextra -Werror -s -I"$prefix/include" "$repo/tools/audio/gt-at3wav.c" "$root/utf8.res" \
    -o "$prefix/bin/gt-at3wav.exe" -L"$prefix/bin" -lavcodec -lavutil
echo "Windows libraries installed to $prefix"
