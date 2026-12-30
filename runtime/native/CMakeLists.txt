# runtime/native: native x64 runtime host.
# Builds standalone (cmake -S runtime/native -B build/native-g2) or from runtime/ with
# -DGT_BUILD_NATIVE=ON. Linux x64 with gcc or Zig, Windows x64 with Zig.
cmake_minimum_required(VERSION 3.20)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(gt_native LANGUAGES C CXX ASM)
  enable_testing()
  set(CMAKE_CXX_STANDARD 20)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  set(CMAKE_CXX_EXTENSIONS OFF)
endif()
if(NOT CMAKE_SYSTEM_NAME MATCHES "^(Linux|Windows)$" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "runtime/native: Linux and Windows x64 only")
endif()

enable_language(ASM) # recomp_bridge_x64.S; the parent project (runtime/) only enables C and C++
add_compile_options(-O2) # targets that need another level set it themselves (later flags win)

set(GT_REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." CACHE PATH "GT Beyond repository root")

# Every address the game sees must fit in 32 bits: native objects are non-PIE and executables
# link with -no-pie (low image base, below the guest arena at 0x08000000). On Windows the game is always an
# image of its own (gt_game_image.h) and the program sits high, out of its way.
function(gt_native_target target)
  if(WIN32)
    return()
  endif()
  target_compile_options(${target} PRIVATE -fno-pie)
  get_target_property(_type ${target} TYPE)
  if(_type STREQUAL "EXECUTABLE")
    target_link_options(${target} PRIVATE -no-pie)
  endif()
endfunction()

# ---- arena ----
add_library(gt_native_arena STATIC arena_common.c $<IF:$<BOOL:${WIN32}>,arena_win32.c,arena_posix.c>)
target_include_directories(gt_native_arena PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
gt_native_target(gt_native_arena)

add_executable(native_arena_tests tests/arena_tests.cpp)
target_link_libraries(native_arena_tests PRIVATE gt_native_arena)
gt_native_target(native_arena_tests)
add_test(NAME native_arena_tests COMMAND native_arena_tests)

# ---- lcs-recomp core (Runtime, GuestMemory, Elf32Image) ----
# Compiled from a copy of the shared patched checkout plus the native build's patches (0300: guest RAM and
# EDRAM backed by the arena mappings; 0310: Runtime::dispatch; 0320: recompiled code may read the program
# image, for the live check). A patch the checkout already carries is
# skipped (tools/recomp/build_gt.sh applies tools/recomp/patches there itself), so this build never
# modifies the shared checkout. The patched copy is staged and only changed files are updated: a
# reconfigure must not rebuild the generated units (minutes each).
set(GT_LCS_RECOMP_DIR "${GT_REPO_ROOT}/work/recomp/lcs-recomp" CACHE PATH
    "lcs-recomp checkout with tools/recomp/patches applied (third_party/fetch_lcs_recomp.sh)")
if(NOT EXISTS "${GT_LCS_RECOMP_DIR}/src/runtime.cpp")
  message(FATAL_ERROR "runtime/native: lcs-recomp not found at ${GT_LCS_RECOMP_DIR} (run third_party/fetch_lcs_recomp.sh once)")
endif()
set(_gt_lcs "${CMAKE_CURRENT_BINARY_DIR}/lcs-recomp")
set(_gt_stage "${CMAKE_CURRENT_BINARY_DIR}/lcs-recomp.stage")
file(REMOVE_RECURSE "${_gt_stage}")
file(COPY "${GT_LCS_RECOMP_DIR}/include" DESTINATION "${_gt_stage}")
set(_gt_psprecomp_sources "")
foreach(_f decoder deflate elf32 guest_memory nid_registry program_analysis runtime sha256)
  file(COPY "${GT_LCS_RECOMP_DIR}/src/${_f}.cpp" DESTINATION "${_gt_stage}/src")
  list(APPEND _gt_psprecomp_sources "${_gt_lcs}/src/${_f}.cpp")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${GT_LCS_RECOMP_DIR}/src/${_f}.cpp")
endforeach()
list(APPEND _gt_psprecomp_sources "${GT_REPO_ROOT}/runtime/vfpu/vfpu.cpp")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${GT_REPO_ROOT}/runtime/vfpu/vfpu.cpp")
file(GLOB _gt_lcs_headers "${GT_LCS_RECOMP_DIR}/include/psprecomp/*.hpp")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${_gt_lcs_headers})
find_program(GT_PATCH_EXE patch REQUIRED)
foreach(_p 0300-guest-memory-external-storage 0310-host-dispatch 0320-readable-host-image)
  set(_patch "${GT_REPO_ROOT}/tools/recomp/patches/${_p}.patch")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_patch}")
  execute_process(COMMAND "${GT_PATCH_EXE}" -p1 --reverse --dry-run --silent -i "${_patch}"
                  WORKING_DIRECTORY "${_gt_stage}" RESULT_VARIABLE _gt_contained OUTPUT_QUIET ERROR_QUIET)
  if(NOT _gt_contained EQUAL 0)
    execute_process(COMMAND "${GT_PATCH_EXE}" -p1 --forward --silent --no-backup-if-mismatch -i "${_patch}"
                    WORKING_DIRECTORY "${_gt_stage}" RESULT_VARIABLE _gt_applied)
    if(NOT _gt_applied EQUAL 0)
      message(FATAL_ERROR "runtime/native: ${_patch} neither applies to nor is contained in ${GT_LCS_RECOMP_DIR}")
    endif()
  endif()
endforeach()
file(GLOB_RECURSE _gt_staged RELATIVE "${_gt_stage}" "${_gt_stage}/*")
foreach(_f ${_gt_staged})
  get_filename_component(_dir "${_gt_lcs}/${_f}" DIRECTORY)
  file(MAKE_DIRECTORY "${_dir}")
  file(COPY_FILE "${_gt_stage}/${_f}" "${_gt_lcs}/${_f}" ONLY_IF_DIFFERENT)
endforeach()
add_library(gt_native_psprecomp STATIC ${_gt_psprecomp_sources})
target_include_directories(gt_native_psprecomp PUBLIC
  "${_gt_lcs}/include" "${GT_REPO_ROOT}/runtime/vfpu")
target_compile_options(gt_native_psprecomp PRIVATE -O2 -w)
gt_native_target(gt_native_psprecomp)

# ---- native core: guest->native table, arena-backed Runtime, EBOOT loader ----
add_library(gt_native_core STATIC
  native_fn_registry.cpp
  guest_ram.cpp
  eboot_loader.cpp)
target_include_directories(gt_native_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(gt_native_core PUBLIC gt_native_arena gt_native_psprecomp)
target_compile_options(gt_native_core PRIVATE -Wall -Wextra)
gt_native_target(gt_native_core)

add_executable(native_loader_tests tests/loader_tests.cpp)
target_link_libraries(native_loader_tests PRIVATE gt_native_core)
target_compile_definitions(native_loader_tests PRIVATE GT_REPO_ROOT="${GT_REPO_ROOT}")
gt_native_target(native_loader_tests)
add_test(NAME native_loader_tests COMMAND native_loader_tests)
set_tests_properties(native_loader_tests PROPERTIES SKIP_RETURN_CODE 77)

# ---- HLE (runtime/hle + core + vfs), compiled as the recompiled build compiles it ----
find_package(Python3 REQUIRED COMPONENTS Interpreter)
find_package(ZLIB REQUIRED)
if(WIN32)
  set(_gt_system_libs bcrypt)
else()
  find_package(OpenSSL REQUIRED COMPONENTS Crypto)
  set(_gt_system_libs OpenSSL::Crypto pthread dl m)
endif()
if(NOT TARGET vfs)
  add_subdirectory("${GT_REPO_ROOT}/runtime/vfs" "${CMAKE_CURRENT_BINARY_DIR}/vfs")
endif()
set(GT_FFMPEG_ROOT "${GT_REPO_ROOT}/work/ffmpeg-lgpl/install" CACHE PATH
    "Minimal LGPL FFmpeg install (third_party/build_ffmpeg.sh)")
find_library(GT_AVFORMAT_LIBRARY NAMES avformat HINTS "${GT_FFMPEG_ROOT}/lib" REQUIRED NO_DEFAULT_PATH)
find_library(GT_AVCODEC_LIBRARY NAMES avcodec HINTS "${GT_FFMPEG_ROOT}/lib" REQUIRED NO_DEFAULT_PATH)
find_library(GT_SWSCALE_LIBRARY NAMES swscale HINTS "${GT_FFMPEG_ROOT}/lib" REQUIRED NO_DEFAULT_PATH)
find_library(GT_AVUTIL_LIBRARY NAMES avutil HINTS "${GT_FFMPEG_ROOT}/lib" REQUIRED NO_DEFAULT_PATH)

set(GT_NATIVE_GEN "${CMAKE_CURRENT_BINARY_DIR}/generated")
add_custom_command(
  OUTPUT "${GT_NATIVE_GEN}/import_names.inc"
  COMMAND "${Python3_EXECUTABLE}" "${GT_REPO_ROOT}/tools/recomp/gen_import_names.py"
          "${GT_REPO_ROOT}/tools/trace/imports.json" "${GT_NATIVE_GEN}/import_names.inc"
  DEPENDS "${GT_REPO_ROOT}/tools/recomp/gen_import_names.py" "${GT_REPO_ROOT}/tools/trace/imports.json"
  COMMENT "Generating import_names.inc")
file(GLOB GT_NATIVE_HLE_SOURCES "${GT_REPO_ROOT}/runtime/hle/*.cpp")
file(GLOB GT_NATIVE_MOD_SOURCES CONFIGURE_DEPENDS "${GT_REPO_ROOT}/runtime/mod/tables/*.cpp"
  "${GT_REPO_ROOT}/runtime/mod/api/host_*.cpp")
add_library(gt_native_hle STATIC
  ${GT_NATIVE_HLE_SOURCES}
  # Launch contract 1 and the file mods / table patches (app/launch_options.hpp), as gt_play links them.
  ${GT_NATIVE_MOD_SOURCES}
  "${GT_REPO_ROOT}/runtime/app/launch_options.cpp"
  "${GT_REPO_ROOT}/runtime/app/game_lock.cpp"
  "${GT_REPO_ROOT}/runtime/app/car_portrait_page.cpp"
  "${GT_REPO_ROOT}/runtime/mod/mod_host.cpp"
  "${GT_REPO_ROOT}/runtime/mod/profile.cpp"
  "${GT_REPO_ROOT}/runtime/mod/sandbox.cpp"
  "${GT_REPO_ROOT}/runtime/mod/save_scope.cpp"
  "${GT_REPO_ROOT}/runtime/mod/save_store.cpp"
  "${GT_REPO_ROOT}/runtime/mod/track_records.cpp"
  "${GT_REPO_ROOT}/runtime/mod/sound_mixer.cpp"
  "${GT_REPO_ROOT}/runtime/mod/sound_files.cpp"
  "${GT_REPO_ROOT}/runtime/mod/engine_blend.cpp"
  "${GT_REPO_ROOT}/runtime/mod/engine_sound.cpp"
  "${GT_REPO_ROOT}/runtime/mod/car_models.cpp"
  "${GT_REPO_ROOT}/runtime/mod/track_scenery.cpp"
  "${GT_REPO_ROOT}/runtime/hle/font/font.cpp"
  "${GT_REPO_ROOT}/runtime/core/core.cpp"
  "${GT_REPO_ROOT}/runtime/mod/pc_natives.cpp"
  "${GT_REPO_ROOT}/runtime/mod/script_values.cpp"
  "${GT_REPO_ROOT}/runtime/mod/api/gtts_host.cpp"
  "${GT_REPO_ROOT}/runtime/mod/api/gtts_json.cpp"
  "${GT_REPO_ROOT}/runtime/mod/script_mods.cpp"
  "${GT_REPO_ROOT}/runtime/mod/menu_pages.cpp"
  "${GT_REPO_ROOT}/runtime/mod/pictures.cpp"
  "${GT_REPO_ROOT}/runtime/mod/replace.cpp"
  "${GT_REPO_ROOT}/runtime/mod/gtcar.cpp"
  "${GT_REPO_ROOT}/runtime/mod/page_files.cpp"
  "${GT_REPO_ROOT}/runtime/mod/page_model.cpp"
  "${GT_REPO_ROOT}/runtime/mod/mod_texts.cpp"
  "${GT_REPO_ROOT}/runtime/platform/pc_settings.cpp"
  "${GT_NATIVE_GEN}/import_names.inc")
target_include_directories(gt_native_hle PUBLIC
  "${GT_REPO_ROOT}" "${GT_REPO_ROOT}/runtime" "${GT_REPO_ROOT}/tools/trace" "${GT_NATIVE_GEN}"
  "${GT_FFMPEG_ROOT}/include")
target_link_libraries(gt_native_hle PUBLIC gt_native_psprecomp vfs ZLIB::ZLIB
  ${GT_AVFORMAT_LIBRARY} ${GT_AVCODEC_LIBRARY} ${GT_SWSCALE_LIBRARY} ${GT_AVUTIL_LIBRARY} ${_gt_system_libs})
target_compile_options(gt_native_hle PRIVATE -O2 -w)
file(STRINGS "${GT_REPO_ROOT}/rust/Cargo.toml" _gt_version REGEX "^version = " LIMIT_COUNT 1)
string(REGEX REPLACE "^version = \"(.*)\"$" "\\1" _gt_version "${_gt_version}")
target_compile_definitions(gt_native_hle PRIVATE GT_BEYOND_VERSION="${_gt_version}")
gt_native_target(gt_native_hle)

# ---- HLE shims (tools/native/imports.json -> gen_callee_<stub>) and the native host ----
add_custom_command(
  OUTPUT "${GT_NATIVE_GEN}/gt_native_imports.h" "${GT_NATIVE_GEN}/gt_native_shims.c"
  COMMAND "${Python3_EXECUTABLE}" "${GT_REPO_ROOT}/tools/native/gen_hle_shims.py" shims
          --json "${GT_REPO_ROOT}/tools/native/imports.json"
          --out-h "${GT_NATIVE_GEN}/gt_native_imports.h" --out-c "${GT_NATIVE_GEN}/gt_native_shims.c"
  DEPENDS "${GT_REPO_ROOT}/tools/native/gen_hle_shims.py" "${GT_REPO_ROOT}/tools/native/imports.json"
  COMMENT "Generating native HLE shims")
add_library(gt_native_host STATIC
  native_host.cpp
  recomp_bridge.cpp
  recomp_bridge_x64.S
  $<$<NOT:$<BOOL:${WIN32}>>:recomp_verify.cpp>
  game_image.cpp
  native_kernel.cpp
  fiber_x64.c
  "${GT_NATIVE_GEN}/gt_native_shims.c"
  "${GT_NATIVE_GEN}/gt_native_imports.h")
target_include_directories(gt_native_host PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}" "${GT_NATIVE_GEN}" "${GT_REPO_ROOT}/rewrite/include")
target_link_libraries(gt_native_host PUBLIC gt_native_core gt_native_hle)
target_compile_options(gt_native_host PRIVATE -Wall -Wextra -fno-strict-aliasing)
gt_native_target(gt_native_host)

add_executable(native_photo_file_tests tests/photo_file_tests.cpp "${GT_REPO_ROOT}/runtime/app/photo_file.cpp")
target_include_directories(native_photo_file_tests PRIVATE "${GT_REPO_ROOT}/runtime")
target_link_libraries(native_photo_file_tests PRIVATE ZLIB::ZLIB)
target_compile_features(native_photo_file_tests PRIVATE cxx_std_20)
add_test(NAME native_photo_file_tests COMMAND native_photo_file_tests)

add_executable(native_game_lock_tests tests/game_lock_tests.cpp "${GT_REPO_ROOT}/runtime/app/game_lock.cpp")
target_include_directories(native_game_lock_tests PRIVATE "${GT_REPO_ROOT}/runtime")
target_compile_features(native_game_lock_tests PRIVATE cxx_std_20)
gt_native_target(native_game_lock_tests)
add_test(NAME native_game_lock_tests COMMAND native_game_lock_tests)

add_executable(native_shim_tests tests/shim_tests.cpp tests/shim_caller.c)
target_include_directories(native_shim_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
target_link_libraries(native_shim_tests PRIVATE gt_native_host)
gt_native_target(native_shim_tests)
add_test(NAME native_shim_tests COMMAND native_shim_tests)

add_executable(native_control_tests tests/control_tests.cpp)
target_include_directories(native_control_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
target_link_libraries(native_control_tests PRIVATE gt_native_host)
gt_native_target(native_control_tests)
add_test(NAME native_control_tests COMMAND native_control_tests)

add_executable(native_fiber_tests tests/fiber_tests.cpp tests/fiber_threads.c)
target_include_directories(native_fiber_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
target_link_libraries(native_fiber_tests PRIVATE gt_native_host)
target_compile_options(native_fiber_tests PRIVATE -fno-strict-aliasing)
gt_native_target(native_fiber_tests)
add_test(NAME native_fiber_tests COMMAND native_fiber_tests)

if(NOT WIN32) # patches functions linked into the program
add_executable(native_bridge_tests tests/bridge_tests.cpp tests/bridge_natives.c tests/bridge_chosen.c crash_report.cpp)
target_include_directories(native_bridge_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
target_link_libraries(native_bridge_tests PRIVATE gt_native_host)
target_compile_options(native_bridge_tests PRIVATE -O2 -fno-strict-aliasing)
gt_native_target(native_bridge_tests)
add_test(NAME native_bridge_tests COMMAND native_bridge_tests)
endif()

# ---- recompiled EBOOT units for hybrid runs (recomp_bridge.hpp) ----
set(GT_RECOMP_GEN "${GT_REPO_ROOT}/work/recomp/generated" CACHE PATH
    "EBOOT generated units (tools/recomp/build_gt.sh)")
set(GT_RECOMP_OBJ "" CACHE PATH
    "unit_*.o already compiled by tools/recomp/build_gt.sh (<build>/obj): skips compiling the units here (minutes \
and up to 6 GB each). They must come from the same generated units and an lcs-recomp checkout with patch 0300")
if(GT_RECOMP_OBJ)
  file(GLOB GT_RECOMP_SOURCES CONFIGURE_DEPENDS "${GT_RECOMP_OBJ}/unit_*.o")
  set_source_files_properties(${GT_RECOMP_SOURCES} PROPERTIES EXTERNAL_OBJECT TRUE)
else()
  file(GLOB GT_RECOMP_SOURCES CONFIGURE_DEPENDS "${GT_RECOMP_GEN}/generated_unit_*.cpp")
endif()
option(GT_NATIVE_REWRITE_LINK
  "Link the rewrite (gt_native_fn_table + module_start) instead of the placeholder module_start" OFF)
option(GT_NATIVE_RECOMP "Link the recompiled EBOOT units for hybrid runs (always with GT_NATIVE_REWRITE_LINK)" OFF)
if(GT_RECOMP_SOURCES)
  add_library(gt_native_recomp STATIC EXCLUDE_FROM_ALL ${GT_RECOMP_SOURCES} "${GT_RECOMP_GEN}/generated_registry.cpp")
  target_include_directories(gt_native_recomp PRIVATE "${GT_RECOMP_GEN}")
  target_link_libraries(gt_native_recomp PUBLIC gt_native_psprecomp)
  target_compile_options(gt_native_recomp PRIVATE -O1 -g0 -w)
  gt_native_target(gt_native_recomp)
elseif(GT_NATIVE_REWRITE_LINK OR GT_NATIVE_RECOMP)
  message(FATAL_ERROR "runtime/native: no generated units at ${GT_RECOMP_GEN} (run tools/recomp/build_gt.sh once)")
endif()

# ---- gt_native boot harness ----
if(NOT TARGET ge)
  add_subdirectory("${GT_REPO_ROOT}/runtime/ge" "${CMAKE_CURRENT_BINARY_DIR}/ge")
endif()
add_executable(gt_native gt_native_main.cpp bench.cpp pc_natives_native.cpp "${GT_REPO_ROOT}/runtime/mod/api/race_physics.cpp"
  "${GT_REPO_ROOT}/runtime/mod/api/car_numbers.cpp"
  "${GT_REPO_ROOT}/runtime/mod/api/race_camera.cpp" "${GT_REPO_ROOT}/runtime/mod/api/race_scene.cpp" "${GT_REPO_ROOT}/runtime/mod/api/race_track.cpp" $<IF:$<BOOL:${WIN32}>,crash_report_win32.cpp,crash_report.cpp>
  "${GT_REPO_ROOT}/tools/ge/softraster.cpp")
target_link_libraries(gt_native PRIVATE gt_native_host ge ge_softraster)
target_compile_options(gt_native PRIVATE -Wall -Wextra)
target_compile_definitions(gt_native PRIVATE GT_BEYOND_VERSION="${_gt_version}")
set(GT_NATIVE_LINK_RSP "" CACHE FILEPATH
  "Linker response file of the rewrite link (tools/native/build_link.py): rewrite objects, gt_native_fn_table, alias script")
if(GT_NATIVE_REWRITE_LINK OR GT_NATIVE_RECOMP)
  target_compile_definitions(gt_native PRIVATE GT_NATIVE_RECOMP=1)
  target_link_libraries(gt_native PRIVATE gt_native_recomp)
  # The generated units make the program over 100 MB, too large for the space below EDRAM (0x04000000): it
  # sits above the arena and the uncached aliases (arenas up to 1.3 GB), and above a game image if there is one.
  if(NOT WIN32)
    target_link_options(gt_native PRIVATE "LINKER:-Ttext-segment=$<IF:$<BOOL:${GT_NATIVE_REWRITE_LINK}>,0x60000000,0x70000000>")
  endif()
endif()
if(GT_NATIVE_REWRITE_LINK)
  # tools/native/build_link.py compiles the rewrite and hands its objects (with gt_native_fn_table and
  # the guest-address/alias linker script) to this target through a response file.
  target_compile_definitions(gt_native PRIVATE GT_NATIVE_LINKED_GAME=1)
  # The PC natives' hooks in a linked game (a --code image wraps them itself).
  target_link_options(gt_native PRIVATE "LINKER:--wrap=fn_str_existpatch_002230ac" "LINKER:--wrap=FUN_0010a3a4"
    "LINKER:--wrap=FUN_001277e8" "LINKER:--wrap=FUN_00179118"
    "LINKER:--wrap=gen_callee_972eb5_0005c890" "LINKER:--wrap=gen_callee_43adab_000ddc04"
    "LINKER:--wrap=gen_tailcallee_0009d94c_00149d9c" "LINKER:--wrap=r3_fn_0013a0fc" "LINKER:--wrap=r3_fn_00146c4c" "LINKER:--wrap=r3_fn_00150ff8" "LINKER:--wrap=gen_tailcallee_0010a75c_0010a41c" "LINKER:--wrap=gen_callee_fad5a3_00149484" "LINKER:--wrap=FUN_00122ae0"
    "LINKER:--wrap=r6_scene_ext_002ee2a4" "LINKER:--wrap=gen_callee_444d1e_000982c0" "LINKER:--wrap=gen_callee_a2c222_00097394" "LINKER:--wrap=gen_callee_bad017_00097810" "LINKER:--wrap=gen_callee_3fe9a7_002f3de8" "LINKER:--wrap=gen_callee_4447e1_002f6170" "LINKER:--wrap=gen_callee_35fcfc_0011170c" "LINKER:--wrap=gen_callee_7cb217_000fb228" "LINKER:--wrap=gen_tailcallee_000d4764_000d41c4"
    "LINKER:--wrap=gen_func_00002fa0" "LINKER:--wrap=gen_func_0000314c" "LINKER:--wrap=gen_func_0000202c"
    "LINKER:--wrap=gen_func_00002c44" "LINKER:--wrap=gen_func_000028b0" "LINKER:--wrap=gen_func_00002408"
    "LINKER:--wrap=gen_func_00002558" "LINKER:--wrap=gen_func_00002628" "LINKER:--wrap=gen_func_00002730")
  target_sources(gt_native PRIVATE race_hooks.c record_hooks.c)
  if(GT_NATIVE_LINK_RSP)
    target_link_options(gt_native PRIVATE "@${GT_NATIVE_LINK_RSP}")
    set_property(TARGET gt_native APPEND PROPERTY LINK_DEPENDS "${GT_NATIVE_LINK_RSP}")
  endif()
elseif(NOT WIN32) # Windows: always --code
  target_sources(gt_native PRIVATE module_start_placeholder.c)
  target_compile_definitions(gt_native PRIVATE GT_NATIVE_PLACEHOLDER_MODULE_START=1)
endif()
# Windowed runs (gt_native --window) need SDL3 with X11 or Wayland (third_party/build_sdl3.sh).
set(_gt_sdl3 "${GT_REPO_ROOT}/work/sdl3/install")
if(EXISTS "${_gt_sdl3}-x11")
  string(APPEND _gt_sdl3 "-x11")
endif()
set(GT_SDL3_DIR "${_gt_sdl3}" CACHE PATH "Installed SDL3 prefix")
if(GT_SDL3_DIR AND EXISTS "${GT_SDL3_DIR}/lib/libSDL3.a")
  if(NOT TARGET platform)
    add_subdirectory("${GT_REPO_ROOT}/runtime/platform" "${CMAKE_CURRENT_BINARY_DIR}/platform" EXCLUDE_FROM_ALL)
  endif()
  # The game's drawings (assets/hdart): the library that draws them, and hdart.zip beside the program. The packer runs
  # on the building system and stops the build at a missing or broken drawing.
  find_program(GT_CARGO cargo HINTS "$ENV{HOME}/.cargo/bin" REQUIRED NO_CMAKE_FIND_ROOT_PATH)
  get_filename_component(_gt_root "${GT_REPO_ROOT}" ABSOLUTE)
  set(_gt_rust "${_gt_root}/rust")
  set(_gt_rust_out "${CMAKE_CURRENT_BINARY_DIR}/rust")
  set(_gt_rust_target $<IF:$<BOOL:${WIN32}>,x86_64-pc-windows-gnu,x86_64-unknown-linux-gnu>)
  # No folder of the building PC in the program.
  set(_gt_cargo "${CMAKE_COMMAND}" -E env --unset=CC --unset=CXX --unset=AR --unset=RANLIB
    CARGO_PROFILE_RELEASE_LTO=fat CARGO_PROFILE_RELEASE_CODEGEN_UNITS=1
    "RUSTFLAGS=--remap-path-prefix=$ENV{HOME}/.cargo=cargo --remap-path-prefix=${_gt_rust}=rust --remap-path-prefix=${_gt_root}=."
    "${GT_CARGO}" build --release --locked --quiet --manifest-path "${_gt_rust}/Cargo.toml" -p hdart --target-dir "${_gt_rust_out}")
  file(GLOB _gt_hdart_code CONFIGURE_DEPENDS "${_gt_rust}/hdart/src/*.rs" "${GT_REPO_ROOT}/third_party/resvg/src/*.rs"
    "${GT_REPO_ROOT}/third_party/resvg/src/filter/*.rs")
  file(GLOB_RECURSE _gt_hdart_art CONFIGURE_DEPENDS "${GT_REPO_ROOT}/assets/hdart/*.svg")
  add_custom_command(
    OUTPUT "${_gt_rust_out}/${_gt_rust_target}/release/${CMAKE_STATIC_LIBRARY_PREFIX}hdart.a"
    COMMAND ${_gt_cargo} --lib --target ${_gt_rust_target}
    DEPENDS ${_gt_hdart_code} "${_gt_rust}/hdart/Cargo.toml" "${_gt_rust}/Cargo.lock"
    COMMENT "Building the drawing library" VERBATIM)
  # Without the drawings the game shows its own pictures.
  if(EXISTS "${GT_REPO_ROOT}/assets/hdart")
    set(_gt_hdart_zip "${CMAKE_CURRENT_BINARY_DIR}/hdart.zip")
    add_custom_command(
      OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/hdart.zip"
      COMMAND ${_gt_cargo} --bin hdart-pack --features pack
      COMMAND "${_gt_rust_out}/release/hdart-pack${CMAKE_HOST_EXECUTABLE_SUFFIX}" "${GT_REPO_ROOT}/assets/hdart" "${CMAKE_CURRENT_BINARY_DIR}/hdart.zip"
      DEPENDS ${_gt_hdart_code} ${_gt_hdart_art} "${GT_REPO_ROOT}/assets/hdart/table.tsv" "${_gt_rust}/Cargo.lock"
      COMMENT "Checking and packing the drawings" VERBATIM)
  endif()
  add_custom_target(gt_hdart DEPENDS ${_gt_hdart_zip}
    "${_gt_rust_out}/${_gt_rust_target}/release/${CMAKE_STATIC_LIBRARY_PREFIX}hdart.a")
  add_dependencies(gt_native gt_hdart)
  # After it, what Rust's standard library uses of the system (rustc --print native-static-libs).
  target_link_libraries(gt_native PRIVATE "${_gt_rust_out}/${_gt_rust_target}/release/${CMAKE_STATIC_LIBRARY_PREFIX}hdart.a"
    $<$<BOOL:${WIN32}>:ws2_32 userenv ntdll dbghelp api-ms-win-core-synch-l1-2-0 kernel32>)
  target_sources(gt_native PRIVATE native_window.cpp "${GT_REPO_ROOT}/runtime/app/car_portrait.cpp"
    "${GT_REPO_ROOT}/runtime/app/photo_mode.cpp" "${GT_REPO_ROOT}/runtime/app/photo_file.cpp")
  target_link_libraries(gt_native PRIVATE platform)
  target_compile_definitions(gt_native PRIVATE GT_NATIVE_WINDOW=1)
else()
  message(WARNING "runtime/native: no SDL3 in ${GT_SDL3_DIR} (third_party/build_sdl3.sh): gt_native is built without a window")
endif()
# The save list screen the host draws (hle/savedata_list.hpp).
target_sources(gt_native PRIVATE "${GT_REPO_ROOT}/runtime/app/save_list_view.cpp")
gt_native_target(gt_native)
if(NOT GT_NATIVE_REWRITE_LINK)
  add_test(NAME native_boot_smoke
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/boot_smoke.py"
            --gt-native $<TARGET_FILE:gt_native> --repo "${GT_REPO_ROOT}")
  set_tests_properties(native_boot_smoke PROPERTIES SKIP_RETURN_CODE 77)
endif()

# UTF-8 as the process's code page (Windows 10 1903 on): argv, fopen and std::filesystem then take every name
# a folder or file can have, not only the letters of the system's code page. CMAKE_C_COMPILER is Zig there.
if(WIN32)
  set(_gt_utf8 "${CMAKE_CURRENT_BINARY_DIR}/utf8.res")
  add_custom_command(OUTPUT "${_gt_utf8}"
    COMMAND "${CMAKE_C_COMPILER}" rc /fo "${_gt_utf8}" "${CMAKE_CURRENT_SOURCE_DIR}/utf8.rc"
    DEPENDS utf8.rc utf8.manifest VERBATIM)
  add_custom_target(gt_utf8_res DEPENDS "${_gt_utf8}")
  add_dependencies(gt_native gt_utf8_res)
  target_link_options(gt_native PRIVATE "${_gt_utf8}")
  set_property(TARGET gt_native APPEND PROPERTY LINK_DEPENDS "${_gt_utf8}")
endif()
