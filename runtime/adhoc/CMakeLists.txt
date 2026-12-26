# G2 runtime bridge between the C++ runtime/game natives and rust/gtts-vm-ffi.

set(GTTS_RUST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../rust")
set(GTTS_FFI_MANIFEST "${GTTS_RUST_DIR}/Cargo.toml")
set(GTTS_FFI_LIB "${GTTS_RUST_DIR}/target/debug/libgtts_vm_ffi.a")
file(GLOB GTTS_CORE_SOURCES "${GTTS_RUST_DIR}/gtts-vm/src/*.rs" "${GTTS_RUST_DIR}/gtts-vm/Cargo.toml")
set(GTTS_FFI_SOURCES
  "${GTTS_RUST_DIR}/Cargo.toml"
  "${GTTS_RUST_DIR}/gtts-vm-ffi/Cargo.toml"
  "${GTTS_RUST_DIR}/gtts-vm-ffi/src/lib.rs"
  "${GTTS_RUST_DIR}/gtts-vm-ffi/src/abi.rs"
  "${GTTS_RUST_DIR}/gtts-vm-ffi/src/objects.rs"
  "${GTTS_RUST_DIR}/gtts-vm-ffi/src/trace.rs"
  "${GTTS_RUST_DIR}/gtts-vm-ffi/include/gtts_vm.h"
  ${GTTS_CORE_SOURCES}
)

find_program(GT_CARGO cargo REQUIRED)
find_package(Threads REQUIRED)

add_custom_command(
  OUTPUT "${GTTS_FFI_LIB}"
  COMMAND "${GT_CARGO}" build --manifest-path "${GTTS_FFI_MANIFEST}" -p gtts-vm-ffi --lib
          --target-dir "${GTTS_RUST_DIR}/target"
  WORKING_DIRECTORY "${GTTS_RUST_DIR}/.."
  DEPENDS ${GTTS_FFI_SOURCES}
  COMMENT "Building gtts-vm-ffi Rust staticlib"
  VERBATIM
)
add_custom_target(gtts_vm_ffi_build DEPENDS "${GTTS_FFI_LIB}")


# Readable C VM core sources (rewrite/adhoc) for the standalone readable adapter.
file(GLOB GTTS_READABLE_C
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/load_string.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/reader_ctor.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/reader_ctor2.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/stream_read.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/read_*.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/codeframe_parse.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/hcode_ctor.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/hcode_copy.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/hcode_clear.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/hcode_set_scope.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/hinst_init.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/instr_factory.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/inst_push.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/vm_step.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/vm_call_code.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/thread_ctor.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/thread_new.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/thread_run.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/stack_*.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/vstack_*.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/jump.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/jump_index.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/frame_get_scope.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/frame_result_slot.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/frame_set_result.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/frame_set_state.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/construct_*.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/value_new_*.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/array_resize.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_int_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_set_state.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_string_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_nil_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_void_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_variable_push.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_variable_eval.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_assign.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_assign_pop.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_long_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_ulong_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_float_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_double_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_uint_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_array_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_array_push.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_map_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_map_insert.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_element_eval.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_binary_operator.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_pop.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_eval.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_function_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_call.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_jump.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_jump_if_true.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_jump_if_false.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_logical_and.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_logical_or.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_logical_and_old.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_logical_or_old.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_bool_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_nop.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_pop_old.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_try_catch.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_throw.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_array_const_old.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_attribute_push.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_unary_operator.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_unary_assign_operator.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_binary_assign_operator.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/vm_push_scope.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_leave.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_string_push.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_symbol_const.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_list_assign.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/h_attribute_eval.c
  ${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc/vm_push_try.c
)
add_library(gtts_readable_cvm STATIC ${GTTS_READABLE_C})
target_include_directories(gtts_readable_cvm PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/include"
  "${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc"
)
target_compile_options(gtts_readable_cvm PRIVATE -std=gnu89 -w)
if(UNIX AND NOT APPLE)
  target_link_libraries(gtts_readable_cvm PUBLIC m)
endif()

add_library(gtts_vm_ffi STATIC IMPORTED GLOBAL)
set_target_properties(gtts_vm_ffi PROPERTIES IMPORTED_LOCATION "${GTTS_FFI_LIB}")

add_library(gtts_adhoc_bridge STATIC
  gtts_bridge.cpp
  gtts_object_arena.cpp
  gtts_redirect.cpp
  gtts_native_policy.cpp
)
target_compile_features(gtts_adhoc_bridge PUBLIC cxx_std_20)
target_include_directories(gtts_adhoc_bridge PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/.."
  "${GTTS_RUST_DIR}/gtts-vm-ffi/include"
)
target_include_directories(gtts_adhoc_bridge PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/include"
  "${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc"
)
target_link_libraries(gtts_adhoc_bridge PUBLIC gtts_vm_ffi gtts_api Threads::Threads ${CMAKE_DL_LIBS})
if(UNIX)
  target_link_libraries(gtts_adhoc_bridge PUBLIC m)
endif()
add_dependencies(gtts_adhoc_bridge gtts_vm_ffi_build)

# Readable C VM adapter (guest-layout shim for rewrite/adhoc). Non-PIE: guest object
# vtables and function pointers live in its image's low 4 GiB, as the 32-bit slots require.
add_library(gtts_readable_adapter STATIC
  gtts_redirect_readable.cpp
)
target_compile_features(gtts_readable_adapter PUBLIC cxx_std_20)
target_include_directories(gtts_readable_adapter PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/.."
  "${GTTS_RUST_DIR}/gtts-vm-ffi/include"
)
target_include_directories(gtts_readable_adapter PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/include"
  "${CMAKE_CURRENT_SOURCE_DIR}/../../rewrite/adhoc"
)
if(UNIX AND NOT APPLE)
  target_compile_options(gtts_readable_adapter PRIVATE -fno-pie)
  target_link_libraries(gtts_readable_adapter PUBLIC m)
endif()
target_link_libraries(gtts_readable_adapter PUBLIC gtts_readable_cvm)

if(GT_BUILD_TESTS)
  add_executable(gtts_redirect_tests
    tests/gtts_redirect_tests.cpp
  )
  target_compile_features(gtts_redirect_tests PRIVATE cxx_std_20)
  target_include_directories(gtts_redirect_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")
  target_link_libraries(gtts_redirect_tests PRIVATE gtts_adhoc_bridge)
  add_dependencies(gtts_redirect_tests gtts_vm_ffi_build)
  add_test(NAME gtts_redirect COMMAND gtts_redirect_tests)

  set_target_properties(gtts_redirect_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/adhoc")
  add_executable(gtts_bridge_tests
    tests/gtts_bridge_tests.cpp
    tests/abi_fixtures.cpp
  )
  target_compile_features(gtts_bridge_tests PRIVATE cxx_std_20)
  target_link_libraries(gtts_bridge_tests PRIVATE gtts_adhoc_bridge)
  target_compile_definitions(gtts_bridge_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  add_dependencies(gtts_bridge_tests gtts_vm_ffi_build)
  add_test(NAME gtts_bridge COMMAND gtts_bridge_tests)
endif()

# Standalone script runner (G3): same gtts-vm engine via the C ABI; readable C VM
# through gtts_redirect_readable. No game runtime/PPSSPP dependency.
add_executable(gt_adhoc_run
  ../app/gt_adhoc_run.cpp
)
target_compile_features(gt_adhoc_run PRIVATE cxx_std_20)
target_include_directories(gt_adhoc_run PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/.."
  "${CMAKE_CURRENT_SOURCE_DIR}/../../rust/gtts-vm-ffi/include"
)
target_link_libraries(gt_adhoc_run PRIVATE gtts_readable_adapter gtts_adhoc_bridge gtts_readable_cvm gtts_api)
if(UNIX AND NOT APPLE)
  target_link_options(gt_adhoc_run PRIVATE -no-pie)
endif()
add_dependencies(gt_adhoc_run gtts_vm_ffi_build)
set_target_properties(gt_adhoc_run PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# G5 standalone benchmark CLI: gtts-bench-v1 through the C ABI (gtts) and the
# readable C VM adapter (readable, wall time only).
add_executable(gt_adhoc_bench
  ../app/gt_adhoc_bench.cpp
)
target_compile_features(gt_adhoc_bench PRIVATE cxx_std_20)
target_include_directories(gt_adhoc_bench PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/.."
  "${CMAKE_CURRENT_SOURCE_DIR}/../../rust/gtts-vm-ffi/include"
)
target_compile_definitions(gt_adhoc_bench PRIVATE
  GTTS_BENCH_DEFAULT_COST_MODEL="${CMAKE_CURRENT_SOURCE_DIR}/../../runtime/bench/cost_model.json"
)
target_link_libraries(gt_adhoc_bench PRIVATE gtts_readable_adapter gtts_adhoc_bridge gtts_readable_cvm gtts_api)
if(UNIX AND NOT APPLE)
  target_link_options(gt_adhoc_bench PRIVATE -no-pie)
endif()
add_dependencies(gt_adhoc_bench gtts_vm_ffi_build)
set_target_properties(gt_adhoc_bench PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
