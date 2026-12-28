#!/usr/bin/env bash
# Build a minimal LGPL FFmpeg (libavcodec H.264, ATRAC3plus, Vorbis and PCM decoders, libavformat with the Ogg
# and WAV demuxers, libswscale) as shared libraries into the gitignored work/ffmpeg-lgpl tree. Used dynamically
# by runtime/hle/avc_decode.cpp and runtime/hle/atrac.cpp (EX-45), by runtime/mod/sound_mixer.cpp (mods' own
# sounds) and by gt-at3wav (tools/audio, the launcher's menu music), which is built into install/bin.
# gt-at3wav reads the RIFF file itself and does not link libavformat.
#
# No GPL components: --disable-gpl --disable-version3 and no external codecs.
# FFmpeg 7.1 has a Makefile bug with only H264_SEI enabled (h2645_sei.o calls
# ff_aom_uninit_film_grain_params but aom_film_grain.o is only listed under
# HEVC_SEI); the sed below links it in.
set -euo pipefail

repo=$(cd "$(dirname "$0")/.." && pwd)
version="${FFMPEG_VERSION:-7.1.6}"
root="${FFMPEG_ROOT:-$repo/work/ffmpeg-lgpl}"
src="$root/ffmpeg-$version"
build="$root/build"
prefix="$root/install"
tarball="$root/ffmpeg-$version.tar.xz"
sha256="${FFMPEG_SHA256:-d1406dea139dba8b99409d78222272fe25fe30cc5dad7e11c70874f45e4ed17f}"

mkdir -p "$root"
if [[ ! -f "$src/configure" ]]; then
    if [[ ! -f "$tarball" ]]; then
        curl -fL --retry 5 --retry-all-errors -o "$tarball.part" "https://ffmpeg.org/releases/ffmpeg-$version.tar.xz"
        mv "$tarball.part" "$tarball"  # a broken download is not kept
    fi
    printf '%s  %s\n' "$sha256" "$tarball" | sha256sum -c -
    rm -rf "$src"
    tar -xJf "$tarball" -C "$root"
fi

# Link aom_film_grain.o for H.264 SEI (FFmpeg 7.1 Makefile bug).
if grep -q '^OBJS-$(CONFIG_H264_SEI)                += h264_sei.o h2645_sei.o$' "$src/libavcodec/Makefile"; then
    sed -i 's/^OBJS-$(CONFIG_H264_SEI)                += h264_sei.o h2645_sei.o$/OBJS-$(CONFIG_H264_SEI)                += h264_sei.o h2645_sei.o aom_film_grain.o/' \
        "$src/libavcodec/Makefile"
fi

mkdir -p "$build"
cd "$build"
# CC, AR and RANLIB as given (tools/release/build_host.sh: Zig for an older glibc). Configure is named from here,
# and there are no debug symbols, so that no folder of the building PC travels in the libraries.
"../ffmpeg-$version/configure" \
    ${CC:+--cc="$CC"} ${AR:+--ar="$AR"} ${RANLIB:+--ranlib="$RANLIB"} \
    --prefix="$prefix" \
    --disable-everything --disable-programs --disable-doc \
    --disable-avfilter --disable-avdevice \
    --disable-swresample --disable-postproc --disable-network \
    --disable-autodetect --disable-x86asm --disable-debug \
    --enable-shared --enable-avcodec --enable-avformat --enable-avutil --enable-swscale \
    --enable-decoder=h264,atrac3p,vorbis,flac,pcm_u8,pcm_s16le,pcm_s24le,pcm_s32le,pcm_f32le \
    --enable-demuxer=ogg,wav,flac --enable-parser=h264,flac \
    --disable-gpl --disable-version3 --disable-nonfree \
    --extra-cflags='-O2 -fPIC'
# Zig's old glibc targets link sysctl but carry no sys/sysctl.h, which configure does not check.
if [[ -n "${CC:-}" ]] && ! echo '#include <sys/sysctl.h>' | "$CC" -E - >/dev/null 2>&1; then
    sed -i 's/^#define HAVE_SYSCTL 1$/#define HAVE_SYSCTL 0/' config.h
fi

# FFmpeg keeps its configure line in the libraries: no folder of the building PC may travel in them.
sed -i "s#$root#.#g; s#$repo#.#g" config.h
# The compiler's folder may be outside both (build_host.sh with an OUT elsewhere).
[[ ${CC:-} != /* ]] || sed -i "s#${CC%/*}/##g" config.h

make -j "${JOBS:-4}"
make install
mkdir -p "$prefix/bin"
# It looks for the libraries beside itself (packaged) and in ../lib (this tree).
"${CC:-cc}" -O2 -std=c11 -Wall -Wextra -Werror -s -I"$prefix/include" "$repo/tools/audio/gt-at3wav.c" \
    -o "$prefix/bin/gt-at3wav" -L"$prefix/lib" -lavcodec -lavutil -lm -Wl,-rpath,'$ORIGIN:$ORIGIN/../lib'
echo "FFmpeg $version (LGPL, H.264 + ATRAC3plus + Vorbis/PCM + Ogg/WAV + swscale, shared) and gt-at3wav installed to $prefix"
