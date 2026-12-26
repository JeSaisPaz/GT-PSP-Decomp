cmake_minimum_required(VERSION 3.20)
project(gt_hle_avc_tests LANGUAGES CXX)
enable_testing()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GT_FFMPEG_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../work/ffmpeg-lgpl/install"
    CACHE PATH "Minimal LGPL FFmpeg install (third_party/build_ffmpeg.sh)")
find_library(AVCODEC_LIBRARY NAMES avcodec HINTS "${GT_FFMPEG_ROOT}/lib" REQUIRED)
find_library(SWSCALE_LIBRARY NAMES swscale HINTS "${GT_FFMPEG_ROOT}/lib" REQUIRED)
find_library(AVUTIL_LIBRARY NAMES avutil HINTS "${GT_FFMPEG_ROOT}/lib" REQUIRED)

add_executable(avc_decode_tests
    "${CMAKE_CURRENT_SOURCE_DIR}/../avc_decode.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/avc_decode_tests.cpp")
target_include_directories(avc_decode_tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../.."
    "${GT_FFMPEG_ROOT}/include")
target_compile_definitions(avc_decode_tests PRIVATE
    GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../../..")
target_compile_options(avc_decode_tests PRIVATE -Wall -Wextra)
target_link_libraries(avc_decode_tests PRIVATE
    ${AVCODEC_LIBRARY} ${SWSCALE_LIBRARY} ${AVUTIL_LIBRARY} pthread m)
set_target_properties(avc_decode_tests PROPERTIES BUILD_RPATH "${GT_FFMPEG_ROOT}/lib")

add_test(NAME avc_decode_tests COMMAND avc_decode_tests)
set_tests_properties(avc_decode_tests PROPERTIES SKIP_RETURN_CODE 77)

find_program(PYTHON3 python3)
if(PYTHON3)
    add_test(NAME avc_decode_title_compare
        COMMAND ${PYTHON3} "${CMAKE_CURRENT_SOURCE_DIR}/avc_decode_compare.py"
                --bin $<TARGET_FILE:avc_decode_tests>)
    set_tests_properties(avc_decode_title_compare PROPERTIES SKIP_RETURN_CODE 77)
endif()

add_executable(savedata_sfo_tests
    "${CMAKE_CURRENT_SOURCE_DIR}/../savedata_sfo.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../savedata_crypto.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/savedata_sfo_tests.cpp")
target_include_directories(savedata_sfo_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../..")
target_link_libraries(savedata_sfo_tests PRIVATE crypto)
add_test(NAME savedata_sfo_tests COMMAND savedata_sfo_tests)

add_executable(savedata_list_tests "${CMAKE_CURRENT_SOURCE_DIR}/../savedata_list.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/savedata_list_tests.cpp")
target_include_directories(savedata_list_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../..")
target_compile_options(savedata_list_tests PRIVATE -Wall -Wextra)
add_test(NAME savedata_list_tests COMMAND savedata_list_tests)

add_executable(sas_tests "${CMAKE_CURRENT_SOURCE_DIR}/../sas.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/sas_tests.cpp")
target_include_directories(sas_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../..")
target_compile_options(sas_tests PRIVATE -Wall -Wextra)
add_test(NAME sas_tests COMMAND sas_tests)

add_executable(game_audio_tests
    "${CMAKE_CURRENT_SOURCE_DIR}/../sas.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../atrac3p.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/game_audio_tests.cpp")
target_include_directories(game_audio_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../.." "${GT_FFMPEG_ROOT}/include")
target_compile_definitions(game_audio_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../../..")
target_compile_options(game_audio_tests PRIVATE -Wall -Wextra)
target_link_libraries(game_audio_tests PRIVATE ${AVCODEC_LIBRARY} ${AVUTIL_LIBRARY} m)
set_target_properties(game_audio_tests PROPERTIES BUILD_RPATH "${GT_FFMPEG_ROOT}/lib")
add_test(NAME game_audio_tests COMMAND game_audio_tests)
set_tests_properties(game_audio_tests PROPERTIES SKIP_RETURN_CODE 77)
add_executable(ms_devctl_tests "${CMAKE_CURRENT_SOURCE_DIR}/ms_devctl_tests.cpp")
target_include_directories(ms_devctl_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../..")
add_test(NAME ms_devctl_tests COMMAND ms_devctl_tests)
