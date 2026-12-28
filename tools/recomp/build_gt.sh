#!/usr/bin/env bash
# Build the GT headless recompilation: clone lcs-recomp @ pin, apply our patches,
# translate build/EBOOT.dec.BIN, compile generated units + runtime + host.
set -euo pipefail
cd "$(dirname "$0")/../.."
ROOT=$PWD
RU=${GT_LCS:-$ROOT/work/recomp/lcs-recomp}  # GT_LCS=<dir>: private lcs-recomp checkout
OF=${GT_OUT:-work/recomp/build}  # GT_OUT=<dir>: private build directory
GEN=${GT_GEN:-work/recomp/generated}  # GT_GEN=<dir>: private translation
CXX=${CXX:-g++}
CXXFLAGS="-std=c++20 -I runtime/vfpu"
JOBS=${JOBS:-8}
UNIT_OPT=${UNIT_OPT:--O1}
# GT_CAPTURE=1: link the r9 entry-context probe (runtime/app/capture_probe.cpp)
# into a private work/recomp/build-capture/gt_headless_capture (or $GT_OUT), reusing the
# shared generated sources without regenerating them; work/recomp/build stays untouched.
CAPTURE=${GT_CAPTURE:-0}
EXE=gt_headless
CAPTURE_DEF=
if [ "$CAPTURE" = 1 ]; then
  OF=${GT_OUT:-work/recomp/build-capture}
  EXE=gt_headless_capture
  CAPTURE_DEF=-DGT_CAPTURE
fi

mkdir -p "$OF" "$OF/core" "$OF/obj" work/recomp/logs

GT_LCS=$RU "$ROOT/third_party/fetch_lcs_recomp.sh"

CORE=("$RU/src/decoder.cpp" "$RU/src/deflate.cpp" "$RU/src/elf32.cpp" "$RU/src/guest_memory.cpp"
      "$RU/src/nid_registry.cpp" "$RU/src/program_analysis.cpp" "$RU/src/runtime.cpp" "$RU/src/sha256.cpp")

if { [ "${GT_SKIP_CODEGEN:-0}" = 1 ] || [ "$CAPTURE" = 1 ]; } && [ -f "$GEN/generated_registry.cpp" ]; then
  echo "[1-2/6] skipping codegen (GT_SKIP_CODEGEN=1 or GT_CAPTURE=1)"
else
  echo "[1/6] building psp_recomp / psp_analyze"
  $CXX $CXXFLAGS -O2 -I "$RU/include" "${CORE[@]}" "$RU/tools/codegen_main.cpp" -o "$OF/psp_recomp"
  $CXX $CXXFLAGS -O2 -I "$RU/include" "${CORE[@]}" "$RU/tools/analyzer_main.cpp" -o "$OF/psp_analyze"

  python3 tools/recomp/gen_import_names.py tools/trace/imports.json "$GEN/import_names.inc"

  echo "[2/6] translating $ROOT/build/EBOOT.dec.BIN"
  PSPRECOMP_EXTRA_SEEDS="$ROOT/tools/recomp/gt_extra_seeds.txt" timeout 300 "$OF/psp_recomp" build/EBOOT.dec.BIN --auto "$GEN" 0x08804000 0x20000 | tee work/recomp/logs/codegen.log
fi

echo "[3/6] compiling runtime core + host"
for f in decoder deflate elf32 guest_memory nid_registry program_analysis runtime sha256; do
  $CXX $CXXFLAGS -O2 -I "$RU/include" -c "$RU/src/$f.cpp" -o "$OF/core/$f.o"
done
$CXX $CXXFLAGS -O1 -I "$RU/include" -I "$GEN" -c "$GEN/generated_registry.cpp" -o "$OF/registry.o"
mkdir -p "$OF/vfs"
for f in vfs vol iso dir; do
  src="$ROOT/runtime/vfs/$f.cpp"; obj="$OF/vfs/vfs_$f.o"
  if [ ! -f "$obj" ] || [ "$src" -nt "$obj" ]; then
    $CXX $CXXFLAGS -O2 -I "$ROOT/runtime" -c "$src" -o "$obj"
  fi
done
FFMPEG_PREFIX="$ROOT/work/ffmpeg-lgpl/install"
FFMPEG_CFLAGS=""
FFMPEG_LIBS=""
if [ -d "$FFMPEG_PREFIX/include/libavcodec" ]; then
  FFMPEG_CFLAGS="-I $FFMPEG_PREFIX/include"
  FFMPEG_LIBS="-L $FFMPEG_PREFIX/lib -Wl,-rpath,$FFMPEG_PREFIX/lib -lavformat -lavcodec -lswscale -lavutil"
fi
mkdir -p "$OF/runtime"
printf '%s\n' runtime/vfpu/vfpu.cpp runtime/core/core.cpp runtime/hle/*.cpp runtime/hle/font/font.cpp runtime/mod/save_scope.cpp runtime/mod/save_store.cpp runtime/mod/sound_mixer.cpp runtime/mod/sound_files.cpp runtime/mod/mod_host.cpp runtime/mod/profile.cpp runtime/mod/sandbox.cpp runtime/mod/script_mods.cpp runtime/mod/pictures.cpp runtime/mod/replace.cpp runtime/mod/page_files.cpp runtime/mod/page_model.cpp runtime/mod/mod_texts.cpp runtime/mod/pc_natives.cpp runtime/mod/pc_natives_recompiled.cpp runtime/mod/script_values.cpp runtime/mod/api/gtts_host.cpp runtime/mod/api/gtts_json.cpp $(ls runtime/mod/api/host_*.cpp | grep -vE '/host_(physics|camera|scene|drive)\.cpp') runtime/mod/api/race_recompiled.cpp runtime/platform/pc_settings.cpp runtime/mod/tables/*.cpp runtime/app/launch_options.cpp runtime/app/car_portrait_page.cpp runtime/app/gt_headless.cpp |
  xargs -P "$JOBS" -I{} sh -c '"$0" -c "$1" -o "'"$OF"'/runtime/$(basename "$1" .cpp).o" '"$CXXFLAGS $CAPTURE_DEF -O2 $FFMPEG_CFLAGS -I $RU/include -I $GEN -I $ROOT/tools/trace -I $ROOT -I $ROOT/runtime -I $ROOT/runtime/vfpu"  "$CXX" {}
$CXX $CXXFLAGS -O2 -I "$ROOT" -I "$ROOT/runtime" -c tools/ge/softraster.cpp -o "$OF/runtime/png.o"
mkdir -p "$OF/play_ge"
for f in engine state vertex gemath texture hdtex; do
  src="$ROOT/runtime/ge/$f.cpp"; obj="$OF/play_ge/$f.o"
  if [ ! -f "$obj" ] || [ "$src" -nt "$obj" ]; then
    $CXX $CXXFLAGS -O2 -I "$ROOT/runtime" -DGT_GE_HAVE_TEXTURE=1 -c "$src" -o "$obj"
  fi
done
src="$ROOT/runtime/ge/softraster/softraster.cpp"; obj="$OF/play_ge/softraster.o"
if [ ! -f "$obj" ] || [ "$src" -nt "$obj" ]; then
  $CXX $CXXFLAGS -O2 -I "$ROOT/runtime" -DGT_GE_HAVE_TEXTURE=1 -c "$src" -o "$obj"
fi

echo "[4/6] compiling ${UNIT_OPT} generated units (jobs=$JOBS)"
mkdir -p "$OF/obj"
if [ ! -f "$OF/obj/.opt" ] || [ "$(cat "$OF/obj/.opt")" != "$UNIT_OPT" ]; then
  rm -f "$OF/obj/"*.o
  printf '%s' "$UNIT_OPT" > "$OF/obj/.opt"
fi
ls "$GEN"/generated_unit_*.cpp | xargs -P "$JOBS" -I{} sh -c '
  n=$(basename "{}" .cpp); out="'"$OF"'/obj/${n#generated_}.o"
  if [ -f "$out" ] && [ "$out" -nt "{}" ]; then exit 0; fi
  '"$CXX"' '"$CXXFLAGS"' '"$UNIT_OPT"' -I "'"$RU"'/include" -I "'"$GEN"'" -c "{}" -o "$out"
  echo "compiled $out"'

ORACLE_OBJS=""
if [ -f "$ROOT/runtime/adhoc/recompiled_oracle.cpp" ]; then
  mkdir -p "$OF/oracle"
  for f in "$ROOT"/runtime/adhoc/recompiled_oracle*.cpp "$ROOT"/runtime/adhoc/route_trace.cpp; do
    [ -f "$f" ] || continue
    n=$(basename "$f" .cpp); obj="$OF/oracle/$n.o"
    $CXX $CXXFLAGS -O2 -I "$RU/include" -I "$GEN" -I "$ROOT" -I "$ROOT/runtime" -I "$ROOT/runtime/vfpu" -I "$ROOT/tools/trace" -c "$f" -o "$obj"
    ORACLE_OBJS="$ORACLE_OBJS $obj"
  done
fi
GTTS_OBJS=""
GTTS_LINK=""
if [ -f "$ROOT/runtime/adhoc/gtts_runtime_dispatch.cpp" ]; then
  mkdir -p "$OF/gtts"
  for f in gtts_runtime_dispatch.cpp gtts_bridge.cpp gtts_object_arena.cpp gtts_redirect.cpp; do
    src="$ROOT/runtime/adhoc/$f"; [ -f "$src" ] || continue
    n=$(basename "$f" .cpp); obj="$OF/gtts/$n.o"
    $CXX $CXXFLAGS -O2 -I "$RU/include" -I "$GEN" -I "$ROOT/tools/trace" -I "$ROOT" -I "$ROOT/runtime" -I "$ROOT/runtime/vfpu" -I "$ROOT/rust/gtts-vm-ffi/include" -c "$src" -o "$obj"
    GTTS_OBJS="$GTTS_OBJS $obj"
  done
  GTTS_LINK="$ROOT/rust/target/debug/libgtts_vm_ffi.a"
fi
CAPTURE_OBJS=""
if [ "$CAPTURE" = 1 ]; then
  mkdir -p "$OF/capture"
  for f in runtime/app/capture_probe.cpp tools/diff/capture_runtime.cpp tools/diff/ctx_io.cpp; do
    n=$(basename "$f" .cpp); obj="$OF/capture/$n.o"
    $CXX $CXXFLAGS -O2 -I "$RU/include" -I "$ROOT/tools/diff" -c "$f" -o "$obj"
    CAPTURE_OBJS="$CAPTURE_OBJS $obj"
  done
fi
echo "[5/6] linking $EXE"
$CXX $CXXFLAGS -O2 -o "$OF/$EXE" \
  "$OF"/runtime/*.o "$OF"/play_ge/*.o "$OF"/registry.o "$OF"/obj/*.o "$OF"/core/*.o "$OF"/vfs/*.o $ORACLE_OBJS $GTTS_OBJS $GTTS_LINK $CAPTURE_OBJS $FFMPEG_LIBS -lz -lcrypto -lpthread -ldl -lm

PLATFORM_LIB="$ROOT/build/runtime/platform/libplatform.a"
SDL_PREFIX="$ROOT/work/sdl3/install"
if [ -f "$ROOT/build/runtime-x11/platform/libplatform.a" ] && [ -f "$ROOT/work/sdl3/install-x11/lib/libSDL3.a" ]; then
  PLATFORM_LIB="$ROOT/build/runtime-x11/platform/libplatform.a"
  SDL_PREFIX="$ROOT/work/sdl3/install-x11"
fi
PLATFORM_LIB=${GT_PLATFORM_LIB:-$PLATFORM_LIB}  # GT_PLATFORM_LIB=<file>: a private build of runtime/platform
if [ "$CAPTURE" = 1 ]; then
  echo "[5b/6] capture build: skipping gt_play"
elif [ -f "$PLATFORM_LIB" ]; then
  echo "[5b/6] building gt_play (GE + platform)"
  mkdir -p "$OF/play_runtime"
  src="$ROOT/runtime/app/gt_play.cpp"; obj="$OF/play_runtime/gt_play.o"
  $CXX $CXXFLAGS -O2 -I "$RU/include" -I "$GEN" -I "$ROOT/tools/trace" -I "$ROOT" -I "$ROOT/runtime" -I "$ROOT/runtime/vfpu" -I "$SDL_PREFIX/include" -c "$src" -o "$obj"
  $CXX $CXXFLAGS -O2 -I "$ROOT" -I "$ROOT/runtime" -I "$SDL_PREFIX/include" -c "$ROOT/runtime/app/car_portrait.cpp" -o "$OF/play_runtime/car_portrait.o"
  PLAY_OBJS=""
  for o in "$OF"/runtime/*.o; do
    [ "$(basename "$o")" = gt_headless.o ] || PLAY_OBJS="$PLAY_OBJS $o"
  done
  $CXX $CXXFLAGS -O2 -o "$OF/gt_play" $PLAY_OBJS "$OF"/play_runtime/*.o "$OF"/play_ge/*.o "$OF"/registry.o "$OF"/obj/*.o "$OF"/core/*.o "$OF"/vfs/*.o $ORACLE_OBJS $GTTS_OBJS $GTTS_LINK $FFMPEG_LIBS "$PLATFORM_LIB" "$SDL_PREFIX/lib/libSDL3.a" -lz -lcrypto -lpthread -ldl -lm
else
  echo "warning: $PLATFORM_LIB missing; build gt_play through runtime CMake first"
fi

echo "[6/6] done: $OF/$EXE (and gt_play when platform is built)"
