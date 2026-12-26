#pragma once
#include "core/core.hpp"

#include <filesystem>
#include <functional>
#include <string>
#include <string_view>
namespace gt::hle {
namespace font {
class Library;
}
inline bool g_movie_finished = false;
inline bool g_movie_eos = false;
inline bool g_movie_title_ready = false;
void register_sysmem(psprecomp::Runtime &rt);
void register_threadman(psprecomp::Runtime &rt);
void register_kernel_library(psprecomp::Runtime &rt);
void register_interruptmanager(psprecomp::Runtime &rt);
void register_iofilemgr(psprecomp::Runtime &rt);
void register_umd(psprecomp::Runtime &rt);
void register_audio(psprecomp::Runtime &rt);
void register_atrac(psprecomp::Runtime &rt);
void register_display(psprecomp::Runtime &rt);
void register_ge_user(psprecomp::Runtime &rt);
void register_utility(psprecomp::Runtime &rt);
void register_savedata(psprecomp::Runtime &rt);
void register_rtc(psprecomp::Runtime &rt);
void register_ctrl(psprecomp::Runtime &rt);
void register_misc(psprecomp::Runtime &rt);
void register_mpeg(psprecomp::Runtime &rt);
void register_libfont(psprecomp::Runtime &rt);
std::filesystem::path program_dir(); // where the running program lies, with what is shipped beside it
void set_font_dir(const char *dir); // where libfont reads its PGF files, before the game asks
// A letter libfont wrote alone into an empty 4-bit buffer: the buffer, the letter, and its bitmap's place in pixels.
struct LetterWritten {
    std::uint32_t stride, height;
    std::string_view font; // file name without ".pgf"
    std::uint16_t code;
    float x, y;
    std::uint32_t width, rows;
};
extern std::function<void(const LetterWritten &, const std::uint8_t *buffer)> g_letter_written; // for a renderer that redraws text
std::string fonts_missing_from();   // loads them now; the folder searched when there is none, else empty
const font::Library *host_fonts();  // those fonts for the host's own screens; null when none can be read
void register_psmf(psprecomp::Runtime &rt);
bool psmf_load_module(psprecomp::Runtime &rt, const std::string &name);
void register_all(psprecomp::Runtime &rt);
}
