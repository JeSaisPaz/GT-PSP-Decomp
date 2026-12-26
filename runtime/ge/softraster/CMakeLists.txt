# runtime/ge/softraster: Exact-mode software GE renderer (GeBackend). GETexOpus.
find_package(Threads REQUIRED)
add_library(ge_softraster STATIC softraster.cpp)
target_link_libraries(ge_softraster PUBLIC ge PRIVATE Threads::Threads)
if(NOT MSVC)
    target_compile_options(ge_softraster PRIVATE -Wall -Wextra)
endif()
