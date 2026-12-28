#!/usr/bin/env bash
# Build SDL3 from source for Linux into the gitignored work/sdl3 tree.
# SDL3 is zlib licensed (LICENSE.txt); sources/builds stay in work/sdl3/.
set -euo pipefail

repo=$(cd "$(dirname "$0")/.." && pwd)
version="${SDL3_VERSION:-3.4.22}"
root="${SDL3_ROOT:-$repo/work/sdl3}"
src="$root/SDL3-$version"
build="$root/build"
prefix="$root/install"
sha256="${SDL3_SHA256:-60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427}"
generator="${SDL3_CMAKE_GENERATOR:-Ninja}"

mkdir -p "$root"
if [[ ! -f "$src/CMakeLists.txt" ]]; then
    tarball="$root/SDL3-$version.tar.gz"
    if [[ ! -f "$tarball" ]]; then
        curl -fL --retry 3 -o "$tarball" \
            "https://github.com/libsdl-org/SDL/releases/download/release-$version/SDL3-$version.tar.gz"
    fi
    printf '%s  %s\n' "$sha256" "$tarball" | sha256sum -c -
    rm -rf "$src"
    tar -xzf "$tarball" -C "$root"
fi

# Without X11/Wayland development headers SDL still builds (offscreen/dummy video
# only); install libx11-dev/libwayland-dev to get desktop windows.
window_flags=()
if [[ "$(uname -s)" == Linux ]] &&
   ! pkg-config --exists x11 && ! pkg-config --exists wayland-client; then
    window_flags+=(-DSDL_UNIX_CONSOLE_BUILD=ON)
fi

# Sound on Linux and WSLg goes through PulseAudio, which SDL only supports when its headers are there at build time.
# Without root: apt-get download libpulse-dev, dpkg -x it somewhere and set CMAKE_PREFIX_PATH and PKG_CONFIG_PATH to it.
if [[ "$(uname -s)" == Linux ]] && ! pkg-config --exists libpulse; then
    echo "warning: no libpulse-dev: this SDL will not play sound through PulseAudio" >&2
fi

cmake -S "$src" -B "$build" -G "$generator" \
    -DCMAKE_BUILD_TYPE=Release \
    "${window_flags[@]}" \
    -DCMAKE_INSTALL_PREFIX="$prefix" \
    -DSDL_SHARED=OFF -DSDL_STATIC=ON \
    -DSDL_TESTS=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_EXAMPLES=OFF \
    -DSDL_VULKAN=ON -DSDL_GPU=ON -DSDL_GPU_OPENXR=OFF \
    -DSDL_RENDER=OFF -DSDL_OPENGL=OFF -DSDL_OPENGLES=OFF \
    -DSDL_CAMERA=OFF -DSDL_HAPTIC=OFF -DSDL_SENSOR=OFF -DSDL_DIALOG=OFF \
    -DSDL_X11_XTEST=OFF \
    -DSDL_DUMMYAUDIO=ON -DSDL_DISKAUDIO=ON

cmake --build "$build" -j "${JOBS:-$(nproc)}"
cmake --install "$build"
echo "SDL3 $version installed to $prefix"
