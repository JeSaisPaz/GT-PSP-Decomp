find_package(ZLIB REQUIRED)

add_library(vfs STATIC
  vfs.cpp
  vol.cpp
  iso.cpp
  dir.cpp
)
target_compile_features(vfs PUBLIC cxx_std_20)
target_include_directories(vfs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(vfs PRIVATE ZLIB::ZLIB)

add_executable(vfs_tests tests/vfs_tests.cpp)
target_link_libraries(vfs_tests PRIVATE vfs)
target_compile_definitions(vfs_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME vfs_tests COMMAND vfs_tests)
set_tests_properties(vfs_tests PROPERTIES SKIP_RETURN_CODE 77)
