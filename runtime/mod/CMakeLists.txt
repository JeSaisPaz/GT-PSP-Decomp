# The events of the script engine that hooks of unsafe mods run in (hook_loader.cpp).
add_library(gtts_api STATIC
  api/gtts.cpp
  api/gtts_events.cpp
)
target_compile_features(gtts_api PUBLIC cxx_std_20)
target_include_directories(gtts_api PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_executable(pc_natives_tests tests/pc_natives_tests.cpp pc_natives.cpp script_values.cpp api/gtts_host.cpp api/gtts_json.cpp)
target_compile_features(pc_natives_tests PRIVATE cxx_std_20)
target_include_directories(pc_natives_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
add_test(NAME pc_natives COMMAND pc_natives_tests)

add_executable(gtts_host_tests tests/gtts_host_tests.cpp script_values.cpp api/gtts_host.cpp api/gtts_json.cpp)
target_compile_features(gtts_host_tests PRIVATE cxx_std_20)
target_include_directories(gtts_host_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
add_test(NAME gtts_host COMMAND gtts_host_tests)

add_executable(gtts_events_tests tests/gtts_events_tests.cpp)
target_link_libraries(gtts_events_tests PRIVATE gtts_api)
target_compile_definitions(gtts_events_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME gtts_events COMMAND gtts_events_tests)

add_library(gtmod_tables STATIC
  tables/specdb.cpp
  tables/strdb.cpp
  tables/xml_list.cpp
  tables/merge.cpp
  tables/content.cpp
  tables/courses.cpp
  tables/course_park.cpp
  tables/engine_files.cpp
  tables/garage_park.cpp
  tables/maker_names.cpp
)
target_compile_features(gtmod_tables PUBLIC cxx_std_20)
target_include_directories(gtmod_tables PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

foreach(_tbl_test specdb_codec xml_codec strdb_codec)
  add_executable(${_tbl_test}_tests tests/${_tbl_test}_tests.cpp)
  target_link_libraries(${_tbl_test}_tests PRIVATE gtmod_tables)
  target_compile_definitions(${_tbl_test}_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  add_test(NAME ${_tbl_test} COMMAND ${_tbl_test}_tests)
endforeach()
add_executable(course_tests tests/course_tests.cpp)
target_link_libraries(course_tests PRIVATE gtmod_tables)
add_test(NAME course_tests COMMAND course_tests)
add_executable(track_rules_tests tests/track_rules_tests.cpp)
target_include_directories(track_rules_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
add_test(NAME track_rules_tests COMMAND track_rules_tests)
add_executable(garage_park_tests tests/garage_park_tests.cpp)
target_link_libraries(garage_park_tests PRIVATE gtmod_tables)
add_test(NAME garage_park_tests COMMAND garage_park_tests)
add_executable(merge_tests_tests tests/merge_tests.cpp)
target_link_libraries(merge_tests_tests PRIVATE gtmod_tables)
target_compile_definitions(merge_tests_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME merge_tests COMMAND merge_tests_tests)

add_executable(tables_local_roundtrip_tests tests/tables_local_roundtrip_tests.cpp)
target_link_libraries(tables_local_roundtrip_tests PRIVATE gtmod_tables vfs)
target_compile_definitions(tables_local_roundtrip_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME tables_local_roundtrip COMMAND tables_local_roundtrip_tests)

# G5: cost model budget ABI (shares runtime/bench/cost_model.json with gtmod).
find_package(Threads REQUIRED)
set(GTTS_BUDGET_FFI_LIB "${CMAKE_CURRENT_SOURCE_DIR}/../../rust/target/debug/libgtts_vm_ffi.a")
add_executable(gtts_budget_tests tests/gtts_budget_tests.cpp)
target_compile_features(gtts_budget_tests PRIVATE cxx_std_20)
target_include_directories(gtts_budget_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../rust/gtts-vm-ffi/include")
target_compile_definitions(gtts_budget_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_dependencies(gtts_budget_tests gtts_vm_ffi_build)  # the one rule that builds the library (adhoc/CMakeLists.txt)
target_link_libraries(gtts_budget_tests PRIVATE Threads::Threads ${CMAKE_DL_LIBS} "${GTTS_BUDGET_FFI_LIB}")
target_link_libraries(gtts_budget_tests PRIVATE m)
add_test(NAME gtts_budget COMMAND gtts_budget_tests)

# C5/C6: profile-scoped save isolation and what gtts:save keeps.
add_library(gt_save STATIC
  save_scope.cpp
  save_store.cpp
)
target_compile_features(gt_save PUBLIC cxx_std_20)
target_include_directories(gt_save PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
find_package(ZLIB REQUIRED)
target_link_libraries(gt_save PUBLIC ZLIB::ZLIB)

add_executable(save_scope_tests tests/save_scope_tests.cpp)
target_link_libraries(save_scope_tests PRIVATE gt_save vfs)
target_compile_definitions(save_scope_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME save_scope COMMAND save_scope_tests)

if(NOT WIN32)
  add_executable(save_store_tests tests/save_store_tests.cpp)  # kills itself with fork()
  target_link_libraries(save_store_tests PRIVATE gt_save)
  add_test(NAME save_store COMMAND save_store_tests)

  add_executable(host_identity_tests tests/host_identity_tests.cpp script_values.cpp api/gtts_host.cpp api/gtts_json.cpp
    api/host_core.cpp api/host_save.cpp api/host_physics.cpp api/host_drive.cpp api/car_numbers.cpp
    api/race_scene.cpp)  # weak functions stand for the others
  target_compile_features(host_identity_tests PRIVATE cxx_std_20)
  target_include_directories(host_identity_tests BEFORE PRIVATE tests/stubs)
  target_link_libraries(host_identity_tests PRIVATE gt_save)
  add_test(NAME host_identity COMMAND host_identity_tests)
endif()

# Mods' own sounds, where the minimal FFmpeg is built (third_party/build_ffmpeg.sh).
set(GT_FFMPEG_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../work/ffmpeg-lgpl/install" CACHE PATH "Minimal LGPL FFmpeg install")
find_library(GT_AVFORMAT_LIBRARY NAMES avformat HINTS "${GT_FFMPEG_ROOT}/lib" NO_DEFAULT_PATH)
if(GT_AVFORMAT_LIBRARY)
  add_executable(sound_mixer_tests tests/sound_mixer_tests.cpp sound_mixer.cpp)
  target_compile_features(sound_mixer_tests PRIVATE cxx_std_20)
  target_include_directories(sound_mixer_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/.. "${GT_FFMPEG_ROOT}/include")
  target_compile_definitions(sound_mixer_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  target_link_libraries(sound_mixer_tests PRIVATE ${GT_AVFORMAT_LIBRARY} "${GT_FFMPEG_ROOT}/lib/libavcodec.so"
    "${GT_FFMPEG_ROOT}/lib/libavutil.so")
  add_test(NAME sound_mixer COMMAND sound_mixer_tests)

  add_executable(engine_blend_tests tests/engine_blend_tests.cpp engine_blend.cpp)
  target_compile_features(engine_blend_tests PRIVATE cxx_std_20)
  target_include_directories(engine_blend_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
  add_test(NAME engine_blend COMMAND engine_blend_tests)

  add_executable(music_fuzz_tests tests/music_fuzz_tests.cpp sound_mixer.cpp sound_files.cpp)
  target_compile_features(music_fuzz_tests PRIVATE cxx_std_20)
  target_include_directories(music_fuzz_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/.. "${GT_FFMPEG_ROOT}/include")
  target_compile_definitions(music_fuzz_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  target_link_libraries(music_fuzz_tests PRIVATE ${GT_AVFORMAT_LIBRARY} "${GT_FFMPEG_ROOT}/lib/libavcodec.so"
    "${GT_FFMPEG_ROOT}/lib/libavutil.so")
  add_test(NAME music_fuzz COMMAND music_fuzz_tests)
  set_tests_properties(music_fuzz PROPERTIES TIMEOUT 20)
endif()

# What mods read and change of a car's numbers.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")  # memory below 4 GiB
  add_executable(car_numbers_tests tests/car_numbers_tests.cpp api/car_numbers.cpp)
  target_compile_features(car_numbers_tests PRIVATE cxx_std_20)
  target_include_directories(car_numbers_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
  add_test(NAME car_numbers COMMAND car_numbers_tests)
endif()

# The models of mods' cars (docs/gtcar-v1.md).
add_executable(gtcar_tests tests/gtcar_tests.cpp gtcar.cpp)
target_compile_features(gtcar_tests PRIVATE cxx_std_20)
target_include_directories(gtcar_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_compile_definitions(gtcar_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
target_link_libraries(gtcar_tests PRIVATE ZLIB::ZLIB)
add_test(NAME gtcar COMMAND gtcar_tests)

# The race tracks of mods (docs/gttrack-v1.md).
# The record boards of mods' tracks (runtime/mod/track_records.hpp).
add_executable(track_records_tests tests/track_records_tests.cpp track_records.cpp)
target_compile_features(track_records_tests PRIVATE cxx_std_20)
target_include_directories(track_records_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_compile_definitions(track_records_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
target_link_libraries(track_records_tests PRIVATE ZLIB::ZLIB)
add_test(NAME track_records COMMAND track_records_tests)

add_executable(gttrack_tests tests/gttrack_tests.cpp gttrack.cpp)
target_compile_features(gttrack_tests PRIVATE cxx_std_20)
target_include_directories(gttrack_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_compile_definitions(gttrack_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME gttrack COMMAND gttrack_tests)

# B2: resolved profile loader + per-mod sandbox (runtime mod host tests).
add_library(gt_mod_host STATIC
  profile.cpp
  sandbox.cpp
  mod_host.cpp
  script_mods.cpp
  script_values.cpp
  api/gtts_host.cpp
  api/gtts_json.cpp
  menu_pages.cpp
  pictures.cpp
  page_files.cpp
  page_model.cpp
  mod_texts.cpp
)
target_compile_features(gt_mod_host PUBLIC cxx_std_20)
target_include_directories(gt_mod_host PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(gt_mod_host PUBLIC gtmod_tables vfs ge)

add_executable(script_mods_tests tests/script_mods_tests.cpp)
target_link_libraries(script_mods_tests PRIVATE gt_mod_host)
target_compile_definitions(script_mods_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME script_mods COMMAND script_mods_tests)

# The script guard with the game's own run loop, which keeps pointers in 32 bits: a program at a low address.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")
  set(_gt_adhoc ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc)
  add_executable(script_guard_tests tests/script_guard_tests.c ${_gt_adhoc}/vm_call_code.c ${_gt_adhoc}/vm_step.c
    ${_gt_adhoc}/jump.c ${_gt_adhoc}/stack_push.c ${_gt_adhoc}/stack_pop.c ${_gt_adhoc}/vstack_pop.c
    ${_gt_adhoc}/vstack_define_var.c ${_gt_adhoc}/frame_set_result.c ${_gt_adhoc}/frame_set_state.c)
  target_compile_options(script_guard_tests PRIVATE -std=gnu11 -fno-pie -fno-strict-aliasing -fwrapv
    -fno-delete-null-pointer-checks -w)
  target_link_options(script_guard_tests PRIVATE -no-pie)
  add_test(NAME script_guard COMMAND script_guard_tests)
endif()

# The test connection's transport, a socket here and a named pipe on Windows.
find_package(Threads REQUIRED)
add_executable(control_link_tests tests/control_link_tests.cpp)
target_compile_features(control_link_tests PRIVATE cxx_std_20)
target_include_directories(control_link_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(control_link_tests PRIVATE Threads::Threads)
add_test(NAME control_link COMMAND control_link_tests)

# What `find` of that connection says about a place of the screen.
add_executable(picture_probe_tests tests/picture_probe_tests.cpp)
target_link_libraries(picture_probe_tests PRIVATE gt_mod_host ge_softraster)
add_test(NAME picture_probe COMMAND picture_probe_tests)

add_executable(pages_tests tests/pages_tests.cpp)
target_link_libraries(pages_tests PRIVATE gt_mod_host)
add_test(NAME pages COMMAND pages_tests)

add_executable(mod_host_tests tests/profile_tests.cpp)
target_link_libraries(mod_host_tests PRIVATE gt_mod_host vfs)
target_compile_definitions(mod_host_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME mod_host COMMAND mod_host_tests)
add_executable(mod_host_integration_tests tests/mod_host_integration_tests.cpp)
target_compile_features(mod_host_integration_tests PRIVATE cxx_std_20)
target_link_libraries(mod_host_integration_tests PRIVATE gt_mod_host gtmod_tables vfs gt_save)
target_compile_definitions(mod_host_integration_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME mod_host_integration COMMAND mod_host_integration_tests)

# B5: hook loader, script patches, hot reload and core events.
add_library(gt_mod_hooks STATIC
  hook_loader.cpp
  script_patches.cpp
  events.cpp
)
target_compile_features(gt_mod_hooks PUBLIC cxx_std_20)
target_include_directories(gt_mod_hooks PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(gt_mod_hooks PUBLIC gtts_adhoc_bridge gtts_api)
add_executable(hook_tests tests/hook_tests.cpp)
target_compile_features(hook_tests PRIVATE cxx_std_20)
target_link_libraries(hook_tests PRIVATE gt_mod_hooks gtts_adhoc_bridge gtts_api gt_mod_host)
target_compile_definitions(hook_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_dependencies(hook_tests gtts_vm_ffi_build)
add_test(NAME hook COMMAND hook_tests)

# B7: typed raw hook dispatcher and registry.
add_library(gt_mod_raw_hooks STATIC raw_hooks.cpp)
target_compile_features(gt_mod_raw_hooks PUBLIC cxx_std_20)
target_include_directories(gt_mod_raw_hooks PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
add_executable(raw_hooks_tests tests/raw_hooks_tests.cpp)
target_compile_features(raw_hooks_tests PRIVATE cxx_std_20)
target_link_libraries(raw_hooks_tests PRIVATE gt_mod_raw_hooks)
target_compile_definitions(raw_hooks_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME raw_hooks COMMAND raw_hooks_tests)
