# GTTS standard library native modules and per-module test doubles.
add_library(gtts_api STATIC
  api/gtts.cpp
  api/gtts_events.cpp
  api/gtts_cars.cpp
  api/gtts_gameplay.cpp
  api/gtts_career.cpp
  api/gtts_data.cpp
  api/gtts_ui.cpp
  api/gtts_devtools.cpp
  api/gtts_unsafe_fs.cpp
  api/gtts_unsafe_json.cpp
  api/gtts_unsafe_mem.cpp
  api/gtts_unsafe_net.cpp
  api/gtts_save.cpp
)
target_compile_features(gtts_api PUBLIC cxx_std_20)
target_include_directories(gtts_api PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(gtts_test_doubles STATIC
  api/gtts_test_doubles.cpp
  api/gtts_data_build_double.cpp
)
target_compile_features(gtts_test_doubles PUBLIC cxx_std_20)
target_link_libraries(gtts_test_doubles PUBLIC gtts_api)

add_executable(pc_natives_tests tests/pc_natives_tests.cpp pc_natives.cpp)
target_compile_features(pc_natives_tests PRIVATE cxx_std_20)
target_include_directories(pc_natives_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
add_test(NAME pc_natives COMMAND pc_natives_tests)

add_executable(gtts_events_tests tests/gtts_events_tests.cpp)
target_link_libraries(gtts_events_tests PRIVATE gtts_api)
target_compile_definitions(gtts_events_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME gtts_events COMMAND gtts_events_tests)

add_executable(gtts_events_contract_tests tests/gtts_events_contract_tests.cpp)
target_link_libraries(gtts_events_contract_tests PRIVATE gtts_api gtts_test_doubles)
add_test(NAME gtts_events_contract COMMAND gtts_events_contract_tests)

add_library(gtts_ui_double STATIC
  api/gtts_ui_double.cpp
)
target_compile_features(gtts_ui_double PUBLIC cxx_std_20)
target_link_libraries(gtts_ui_double PUBLIC gtts_api)

add_executable(gtts_ui_tests tests/gtts_ui_tests.cpp)
target_link_libraries(gtts_ui_tests PRIVATE gtts_api)
target_compile_definitions(gtts_ui_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME gtts_ui COMMAND gtts_ui_tests)

add_executable(gtts_ui_contract_tests tests/gtts_ui_contract_tests.cpp)
target_link_libraries(gtts_ui_contract_tests PRIVATE gtts_api gtts_ui_double)
add_test(NAME gtts_ui_contract COMMAND gtts_ui_contract_tests)

add_library(gtts_unsafe_double STATIC
  api/gtts_unsafe_double.cpp
)
target_compile_features(gtts_unsafe_double PUBLIC cxx_std_20)
target_link_libraries(gtts_unsafe_double PUBLIC gtts_api)

add_executable(gtts_unsafe_tests tests/gtts_unsafe_tests.cpp)
target_link_libraries(gtts_unsafe_tests PRIVATE gtts_api)
add_test(NAME gtts_unsafe COMMAND gtts_unsafe_tests)

add_executable(gtts_unsafe_no_host_pointer_tests tests/gtts_unsafe_no_host_pointer_tests.cpp)
target_link_libraries(gtts_unsafe_no_host_pointer_tests PRIVATE gtts_api)
target_compile_definitions(gtts_unsafe_no_host_pointer_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME gtts_unsafe_no_host_pointer COMMAND gtts_unsafe_no_host_pointer_tests)

add_executable(gtts_unsafe_contract_tests tests/gtts_unsafe_contract_tests.cpp)
target_link_libraries(gtts_unsafe_contract_tests PRIVATE gtts_api gtts_unsafe_double)
add_test(NAME gtts_unsafe_contract COMMAND gtts_unsafe_contract_tests)

add_library(gtts_unsafe_net_double STATIC
  api/gtts_unsafe_net_double.cpp
)
target_compile_features(gtts_unsafe_net_double PUBLIC cxx_std_20)
target_link_libraries(gtts_unsafe_net_double PUBLIC gtts_api)

add_executable(gtts_unsafe_net_tests tests/gtts_unsafe_net_tests.cpp)
target_link_libraries(gtts_unsafe_net_tests PRIVATE gtts_api)
add_test(NAME gtts_unsafe_net COMMAND gtts_unsafe_net_tests)

add_executable(gtts_unsafe_net_no_raw_socket_tests tests/gtts_unsafe_net_no_raw_socket_tests.cpp)
target_link_libraries(gtts_unsafe_net_no_raw_socket_tests PRIVATE gtts_api)
target_compile_definitions(gtts_unsafe_net_no_raw_socket_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME gtts_unsafe_net_no_raw_socket COMMAND gtts_unsafe_net_no_raw_socket_tests)

add_executable(gtts_unsafe_net_no_host_memory_tests tests/gtts_unsafe_net_no_host_memory_tests.cpp)
target_link_libraries(gtts_unsafe_net_no_host_memory_tests PRIVATE gtts_api)
target_compile_definitions(gtts_unsafe_net_no_host_memory_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME gtts_unsafe_net_no_host_memory COMMAND gtts_unsafe_net_no_host_memory_tests)

add_executable(gtts_unsafe_net_contract_tests tests/gtts_unsafe_net_contract_tests.cpp)
target_link_libraries(gtts_unsafe_net_contract_tests PRIVATE gtts_api gtts_unsafe_net_double)
add_test(NAME gtts_unsafe_net_contract COMMAND gtts_unsafe_net_contract_tests)

add_executable(gtts_data_tests tests/gtts_data_tests.cpp)
target_link_libraries(gtts_data_tests PRIVATE gtts_api)
target_compile_definitions(gtts_data_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME gtts_data COMMAND gtts_data_tests)

add_executable(gtts_data_contract_tests tests/gtts_data_contract_tests.cpp)
target_link_libraries(gtts_data_contract_tests PRIVATE gtts_api gtts_test_doubles)
target_compile_definitions(gtts_data_contract_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME gtts_data_contract COMMAND gtts_data_contract_tests)

add_executable(gtts_cars_tests tests/gtts_cars_tests.cpp)
target_link_libraries(gtts_cars_tests PRIVATE gtts_api)
add_test(NAME gtts_cars COMMAND gtts_cars_tests)

add_executable(gtts_gameplay_tests tests/gtts_gameplay_tests.cpp)
target_link_libraries(gtts_gameplay_tests PRIVATE gtts_api)
add_test(NAME gtts_gameplay COMMAND gtts_gameplay_tests)

add_executable(gtts_gameplay_contract_tests tests/gtts_gameplay_contract_tests.cpp)
target_link_libraries(gtts_gameplay_contract_tests PRIVATE gtts_api gtts_test_doubles)
add_test(NAME gtts_gameplay_contract COMMAND gtts_gameplay_contract_tests)

add_executable(gtts_career_tests tests/gtts_career_tests.cpp)
target_link_libraries(gtts_career_tests PRIVATE gtts_api)
add_test(NAME gtts_career COMMAND gtts_career_tests)

add_executable(gtts_career_contract_tests tests/gtts_career_contract_tests.cpp)
target_link_libraries(gtts_career_contract_tests PRIVATE gtts_api gtts_test_doubles)
add_test(NAME gtts_career_contract COMMAND gtts_career_contract_tests)

add_executable(gtts_save_tests tests/gtts_save_tests.cpp)
target_link_libraries(gtts_save_tests PRIVATE gtts_api)
add_test(NAME gtts_save COMMAND gtts_save_tests)

add_executable(gtts_save_contract_tests tests/gtts_save_contract_tests.cpp)
target_link_libraries(gtts_save_contract_tests PRIVATE gtts_api)
add_test(NAME gtts_save_contract COMMAND gtts_save_contract_tests)

# C1-C4 table codecs, patch merge and local round-trip checks.
add_library(gtmod_tables STATIC
  tables/specdb.cpp
  tables/strdb.cpp
  tables/xml_list.cpp
  tables/merge.cpp
)
target_compile_features(gtmod_tables PUBLIC cxx_std_20)
target_include_directories(gtmod_tables PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

foreach(_tbl_test specdb_codec xml_codec strdb_codec)
  add_executable(${_tbl_test}_tests tests/${_tbl_test}_tests.cpp)
  target_link_libraries(${_tbl_test}_tests PRIVATE gtmod_tables)
  target_compile_definitions(${_tbl_test}_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  add_test(NAME ${_tbl_test} COMMAND ${_tbl_test}_tests)
endforeach()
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
find_program(GT_BUDGET_CARGO cargo REQUIRED)
set(GTTS_BUDGET_FFI_LIB "${CMAKE_CURRENT_SOURCE_DIR}/../../rust/target/debug/libgtts_vm_ffi.a")
add_executable(gtts_budget_tests tests/gtts_budget_tests.cpp)
target_compile_features(gtts_budget_tests PRIVATE cxx_std_20)
target_include_directories(gtts_budget_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../rust/gtts-vm-ffi/include")
target_compile_definitions(gtts_budget_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_custom_command(TARGET gtts_budget_tests PRE_BUILD
  COMMAND ${GT_BUDGET_CARGO} build --manifest-path "${CMAKE_CURRENT_SOURCE_DIR}/../../rust/Cargo.toml"
          -p gtts-vm-ffi --lib --target-dir "${CMAKE_CURRENT_SOURCE_DIR}/../../rust/target"
  WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../.."
  VERBATIM)
target_link_libraries(gtts_budget_tests PRIVATE Threads::Threads ${CMAKE_DL_LIBS} "${GTTS_BUDGET_FFI_LIB}")
target_link_libraries(gtts_budget_tests PRIVATE m)
add_test(NAME gtts_budget COMMAND gtts_budget_tests)

# C5/C6: profile-scoped save isolation and extended-save sidecar codec.
add_library(gt_save STATIC
  save_scope.cpp
  extended_save.cpp
  save_adapter.cpp
)
target_compile_features(gt_save PUBLIC cxx_std_20)
target_include_directories(gt_save PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_executable(save_scope_tests tests/save_scope_tests.cpp)
target_link_libraries(save_scope_tests PRIVATE gt_save vfs)
target_compile_definitions(save_scope_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME save_scope COMMAND save_scope_tests)

add_executable(extended_save_tests tests/extended_save_tests.cpp)
target_link_libraries(extended_save_tests PRIVATE gt_save)
target_compile_definitions(extended_save_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME extended_save COMMAND extended_save_tests)

add_executable(save_adapter_tests tests/save_adapter_tests.cpp)
target_link_libraries(save_adapter_tests PRIVATE gt_save gtts_api)
add_test(NAME save_adapter COMMAND save_adapter_tests)

# B2: resolved profile loader + per-mod sandbox (runtime mod host tests).
add_library(gt_mod_host STATIC
  profile.cpp
  sandbox.cpp
  mod_host.cpp
  script_mods.cpp
  pictures.cpp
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
