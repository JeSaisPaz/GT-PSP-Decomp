add_library(gt_vfpu STATIC vfpu.cpp)
target_include_directories(gt_vfpu PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

if(GT_BUILD_TESTS)
  add_executable(vfpu_psp_test tests/vfpu_psp_test.cpp)
  target_link_libraries(vfpu_psp_test PRIVATE gt_vfpu)
  target_compile_definitions(vfpu_psp_test PRIVATE
    GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  add_test(NAME vfpu_psp_sweeps COMMAND vfpu_psp_test)

  add_executable(vfpu_fpu_ops_test tests/fpu_ops_test.cpp tests/fpu_soft.cpp)
  target_include_directories(vfpu_fpu_ops_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  target_compile_definitions(vfpu_fpu_ops_test PRIVATE
    GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  add_test(NAME vfpu_fpu_probe COMMAND vfpu_fpu_ops_test)

  add_executable(vfpu_prefix_matrix_test tests/vfpu_prefix_matrix_test.cpp)
  target_link_libraries(vfpu_prefix_matrix_test PRIVATE gt_vfpu)
  target_compile_definitions(vfpu_prefix_matrix_test PRIVATE
    GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  add_test(NAME vfpu_prefix_matrix COMMAND vfpu_prefix_matrix_test)

  add_executable(vfpu_conv_fpu_test tests/vfpu_conv_fpu_test.cpp)
  target_link_libraries(vfpu_conv_fpu_test PRIVATE gt_vfpu)
  target_compile_definitions(vfpu_conv_fpu_test PRIVATE
    GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  add_test(NAME vfpu_conv_fpu COMMAND vfpu_conv_fpu_test)

  add_executable(vfpu_cov_test tests/vfpu_cov_test.cpp)
  target_link_libraries(vfpu_cov_test PRIVATE gt_vfpu)
  target_compile_definitions(vfpu_cov_test PRIVATE
    GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
  add_test(NAME vfpu_cov COMMAND vfpu_cov_test)
endif()
