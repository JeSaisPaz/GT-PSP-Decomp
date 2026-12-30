# runtime/platform: SDL3 window/input/audio + raw-Vulkan GeBackend.
if(NOT TARGET SDL3::SDL3)
    set(GT_SDL3_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../work/sdl3/install" CACHE PATH
        "Installed SDL3 prefix (libSDL3.a / lib/SDL3.lib + include)")
    if(WIN32 AND NOT EXISTS "${GT_SDL3_DIR}/lib/libSDL3.a") # MSVC's name; third_party/build_windows.sh has the other
        set(_sdl3_lib "${GT_SDL3_DIR}/lib/SDL3.lib")
    else()
        set(_sdl3_lib "${GT_SDL3_DIR}/lib/libSDL3.a")
    endif()
    add_library(SDL3::SDL3 STATIC IMPORTED GLOBAL)
    set_target_properties(SDL3::SDL3 PROPERTIES
        IMPORTED_LOCATION "${_sdl3_lib}"
        INTERFACE_INCLUDE_DIRECTORIES "${GT_SDL3_DIR}/include")
    if(WIN32) # what a static SDL3 uses of the system (SDL3's own sdl3.pc)
        set_target_properties(SDL3::SDL3 PROPERTIES INTERFACE_LINK_LIBRARIES
            "gdi32;user32;winmm;imm32;ole32;oleaut32;version;uuid;advapi32;setupapi;shell32")
    endif()
endif()

find_package(Threads REQUIRED)

# Vulkan headers are compile-time only (no libvulkan link: SDL loads it).
if(NOT GT_VULKAN_INCLUDE_DIR)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../work/vulkan/root/usr/include/vulkan/vulkan.h")
        set(GT_VULKAN_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../work/vulkan/root/usr/include" CACHE PATH
            "Vulkan header include dir (e.g. Vulkan-Headers include or Vulkan SDK Include)")
    else()
        set(GT_VULKAN_INCLUDE_DIR "" CACHE PATH
            "Vulkan header include dir (e.g. Vulkan-Headers include or Vulkan SDK Include)")
    endif()
endif()

# Shaders are compiled to SPIR-V at build time with glslangValidator (glslang
# 16.7.0 or a distro package; set GLSLANG_VALIDATOR or put it in PATH).
if(NOT GLSLANG_VALIDATOR)
    find_program(GLSLANG_VALIDATOR
        NAMES glslangValidator glslang
        HINTS
            "${CMAKE_CURRENT_SOURCE_DIR}/../../work/glslang/usr/bin"
            "$ENV{GT_GLSLANG_DIR}/usr/bin"
            "$ENV{GT_GLSLANG_DIR}/bin"
        )
endif()
if(NOT GLSLANG_VALIDATOR)
    message(FATAL_ERROR
        "glslangValidator not found. Build glslang 16.7.0 (ENABLE_OPT=OFF) or install "
        "glslang-tools, then pass -DGLSLANG_VALIDATOR=/path/to/glslangValidator")
endif()

set(_shader_dir "${CMAKE_CURRENT_SOURCE_DIR}/shaders")
set(_spv_dir "${CMAKE_CURRENT_BINARY_DIR}/shaders")
file(MAKE_DIRECTORY "${_spv_dir}")
set(_spv_files "")
set(_spv_list "")
foreach(_shader ge.vert ge.frag fullscreen.vert present.frag clear.frag)
    set(_in "${_shader_dir}/${_shader}")
    set(_out "${_spv_dir}/${_shader}.spv")
    add_custom_command(
        OUTPUT "${_out}"
        COMMAND "${GLSLANG_VALIDATOR}" -V --target-env vulkan1.0 -o "${_out}" "${_in}"
        DEPENDS "${_in}"
        COMMENT "Compiling ${_shader} to SPIR-V"
        VERBATIM)
    list(APPEND _spv_files "${_out}")
endforeach()
set(_ge_fetch_out "${_spv_dir}/ge_fetch.frag.spv")
add_custom_command(
    OUTPUT "${_ge_fetch_out}"
    COMMAND "${GLSLANG_VALIDATOR}" -V --target-env vulkan1.0 -DFRAMEBUFFER_FETCH=1
            -o "${_ge_fetch_out}" "${_shader_dir}/ge.frag"
    DEPENDS "${_shader_dir}/ge.frag"
    COMMENT "Compiling ge.frag (framebuffer fetch) to SPIR-V"
    VERBATIM)
list(APPEND _spv_files "${_ge_fetch_out}")
foreach(_variant "gpu_ge.vert" "gpu_ge.vert:READY" "gpu_ge.vert:CAR" "gpu_ge.frag" "gpu_ge.frag:CAR" "gpu_car.vert" "gpu_car.frag" "gpu_track.vert" "gpu_track.vert:SHADOW" "gpu_track.frag" "gpu_track.frag:SHADOW" "gpu_track_sky.vert" "gpu_track_sky.frag" "gpu_track_halo.vert" "gpu_track_halo.frag")
    string(REPLACE ":" ";" _parts "${_variant}")
    list(GET _parts 0 _file)
    string(REPLACE ":" "_" _name "${_variant}")
    set(_define "")
    if(_variant MATCHES ":")
        list(GET _parts 1 _define)
        set(_define "-D${_define}=1")
    endif()
    add_custom_command(
        OUTPUT "${_spv_dir}/${_name}.spv"
        COMMAND "${GLSLANG_VALIDATOR}" -V --target-env vulkan1.1 ${_define} -o "${_spv_dir}/${_name}.spv" "${_shader_dir}/${_file}"
        DEPENDS "${_shader_dir}/${_file}" "${_shader_dir}/gpu_ge_draw.glsl" "${_shader_dir}/gpu_car_light.glsl" "${_shader_dir}/gpu_track.glsl"
        COMMENT "Compiling ${_name} to SPIR-V"
        VERBATIM)
    list(APPEND _spv_files "${_spv_dir}/${_name}.spv")
endforeach()
foreach(_pass EDGES WEIGHTS BRIGHT BLUR FINAL)
    set(_out "${_spv_dir}/post_${_pass}.spv")
    add_custom_command(
        OUTPUT "${_out}"
        COMMAND "${GLSLANG_VALIDATOR}" -V --target-env vulkan1.1 -D${_pass}=1 -o "${_out}" "${_shader_dir}/post.frag"
        DEPENDS "${_shader_dir}/post.frag"
        COMMENT "Compiling post.frag (${_pass}) to SPIR-V"
        VERBATIM)
    list(APPEND _spv_files "${_out}")
    list(APPEND _post_spv "Post_${_pass}=${_out}")
endforeach()
set(_gpu_ge_spv "GpuGeVertex=${_spv_dir}/gpu_ge.vert.spv;GpuGeReadyVertex=${_spv_dir}/gpu_ge.vert_READY.spv;GpuGeFragment=${_spv_dir}/gpu_ge.frag.spv;GpuGeCarVertex=${_spv_dir}/gpu_ge.vert_CAR.spv;GpuGeCarFragment=${_spv_dir}/gpu_ge.frag_CAR.spv;GpuCarVertex=${_spv_dir}/gpu_car.vert.spv;GpuCarFragment=${_spv_dir}/gpu_car.frag.spv")
list(APPEND _gpu_ge_spv "GpuTrackVertex=${_spv_dir}/gpu_track.vert.spv" "GpuTrackShadowVertex=${_spv_dir}/gpu_track.vert_SHADOW.spv" "GpuTrackFragment=${_spv_dir}/gpu_track.frag.spv"
    "GpuTrackShadowFragment=${_spv_dir}/gpu_track.frag_SHADOW.spv" "GpuTrackSkyVertex=${_spv_dir}/gpu_track_sky.vert.spv" "GpuTrackSkyFragment=${_spv_dir}/gpu_track_sky.frag.spv"
    "GpuTrackHaloVertex=${_spv_dir}/gpu_track_halo.vert.spv" "GpuTrackHaloFragment=${_spv_dir}/gpu_track_halo.frag.spv")
set(_ge_vert_spv "GeVertex=${_spv_dir}/ge.vert.spv")
set(_ge_frag_spv "GeFragment=${_spv_dir}/ge.frag.spv")
set(_ge_fetch_frag_spv "GeFetchFragment=${_spv_dir}/ge_fetch.frag.spv")
set(_fs_vert_spv "FullscreenVertex=${_spv_dir}/fullscreen.vert.spv")
set(_present_frag_spv "PresentFragment=${_spv_dir}/present.frag.spv")
set(_clear_frag_spv "ClearFragment=${_spv_dir}/clear.frag.spv")
set(_shader_header "${CMAKE_CURRENT_BINARY_DIR}/platform_shaders.hpp")
add_custom_command(
    OUTPUT "${_shader_header}"
    COMMAND "${CMAKE_COMMAND}"
        "-DSPV_LIST=${_ge_vert_spv};${_ge_frag_spv};${_ge_fetch_frag_spv};${_fs_vert_spv};${_present_frag_spv};${_clear_frag_spv};${_gpu_ge_spv};${_post_spv}"
        "-DOUT=${_shader_header}"
        -P "${_shader_dir}/embed_spirv.cmake"
    DEPENDS ${_spv_files} "${_shader_dir}/embed_spirv.cmake"
    COMMENT "Embedding SPIR-V shaders"
    VERBATIM)
add_custom_target(platform_shaders DEPENDS "${_shader_header}")

add_library(platform STATIC
    window.cpp
    input.cpp
    audio.cpp
    backend.cpp
    gpu_ge.cpp
    gpu_ge_motion.cpp
    gpu_track.cpp
    track_model.cpp
    car_model.cpp
    ../mod/gtcar.cpp
    ../mod/gttrack.cpp
    pc_settings.cpp
    "${_shader_header}"
)
add_dependencies(platform platform_shaders)
target_include_directories(platform
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/.."
    PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
if(GT_VULKAN_INCLUDE_DIR)
    target_include_directories(platform PRIVATE "${GT_VULKAN_INCLUDE_DIR}")
endif()
target_compile_features(platform PUBLIC cxx_std_20)
target_link_libraries(platform PUBLIC SDL3::SDL3 Threads::Threads ge)
if(UNIX AND NOT APPLE)
    target_link_libraries(platform PUBLIC ${CMAKE_DL_LIBS} m)
endif()
set_source_files_properties(backend.cpp gpu_ge.cpp gpu_track.cpp PROPERTIES OBJECT_DEPENDS "${_shader_header}")

add_executable(platform_smoke platform_smoke.cpp)
target_link_libraries(platform_smoke PRIVATE platform)

add_executable(platform_tests platform_tests.cpp)
target_compile_definitions(platform_tests PRIVATE GT_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/../..")
target_link_libraries(platform_tests PRIVATE platform)

add_executable(track_tests track_tests.cpp ../mod/track_scenery.cpp)
target_link_libraries(track_tests PRIVATE platform)

# No SDL: gt_headless and gt_native's HLE compile pc_settings.cpp themselves.
add_executable(pc_settings_tests pc_settings_tests.cpp pc_settings.cpp)
target_include_directories(pc_settings_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_compile_features(pc_settings_tests PRIVATE cxx_std_20)
if(BUILD_TESTING OR GT_ALWAYS_ADD_TESTS)
    add_test(NAME pc_settings COMMAND pc_settings_tests)
endif()

if(TARGET ge_softraster)
    # Plays GE recordings through the GPU backend and the exact renderer.
    add_executable(gpu_compare "${CMAKE_CURRENT_SOURCE_DIR}/../../tools/ge/gpu_compare.cpp"
                               "${CMAKE_CURRENT_SOURCE_DIR}/../../tools/ge/softraster.cpp")
    target_include_directories(gpu_compare PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../..")
    target_link_libraries(gpu_compare PRIVATE platform ge_softraster)

    add_executable(platform_ge_equality_tests platform_ge_equality_tests.cpp)
    target_link_libraries(platform_ge_equality_tests PRIVATE platform ge_softraster)
    if(BUILD_TESTING OR GT_ALWAYS_ADD_TESTS)
        add_test(NAME platform_ge_equality_tests COMMAND platform_ge_equality_tests)
        set_tests_properties(platform_ge_equality_tests PROPERTIES
            ENVIRONMENT "SDL_AUDIO_DRIVER=dummy;SDL_VIDEODRIVER=offscreen")
    endif()
endif()

if(BUILD_TESTING OR GT_ALWAYS_ADD_TESTS)
    include(CTest)
    add_test(NAME platform_tests COMMAND platform_tests)
    set_tests_properties(platform_tests PROPERTIES
        ENVIRONMENT "SDL_AUDIO_DRIVER=dummy;SDL_VIDEODRIVER=offscreen")
    add_test(NAME track_tests COMMAND track_tests)
    set_tests_properties(track_tests PROPERTIES SKIP_RETURN_CODE 77
        ENVIRONMENT "SDL_AUDIO_DRIVER=dummy;SDL_VIDEODRIVER=offscreen")
    add_test(NAME platform_smoke_headless COMMAND platform_smoke --headless)
    set_tests_properties(platform_smoke_headless PROPERTIES
        ENVIRONMENT "SDL_AUDIO_DRIVER=dummy;SDL_VIDEODRIVER=offscreen")
    if(TARGET platform_ge_equality_tests)
        add_test(NAME platform_ge_equality_tests_fallback
                 COMMAND platform_ge_equality_tests --fallback)
        set_tests_properties(platform_ge_equality_tests_fallback PROPERTIES
            ENVIRONMENT "SDL_AUDIO_DRIVER=dummy;SDL_VIDEODRIVER=offscreen")
    endif()
endif()
