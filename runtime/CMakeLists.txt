cmake_minimum_required(VERSION 3.20)
project(GTRuntime LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(GT_BUILD_TESTS "Build module test targets" ON)
# Native x64 host (runtime/native, Linux, non-PIE): opt-in so other runtime builds are unaffected.
option(GT_BUILD_NATIVE "Build the native x64 runtime host (runtime/native)" OFF)
if(GT_BUILD_TESTS)
  enable_testing()
endif()

# Module subdirectories are added in dependency order; each owns its own
# static library and tests.
# Missing modules during bring-up are skipped rather than failing configure.
foreach(_gt_mod vfpu core hle ge platform vfs app mod adhoc)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${_gt_mod}/CMakeLists.txt")
    add_subdirectory("${_gt_mod}")
  endif()
endforeach()
if(GT_BUILD_NATIVE)
  add_subdirectory(native)
endif()
