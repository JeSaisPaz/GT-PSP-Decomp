// Photos as files: written, read again, damaged, and what they are called.
#include "app/photo_file.hpp"

#include <cstdio>
#include <fstream>
#ifndef _WIN32
#include <csignal>
#include <sys/resource.h>
#endif

namespace fs = std::filesystem;
static int failed = 0;
#define CHECK(x) ((x) ? (void)0 : (void)(++failed, std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x)))

int main() {
    const fs::path folder = fs::temp_directory_path() / fs::path(u8"gt-photo-tests-é日");
    fs::remove_all(folder);
    const auto pixel = [](std::uint32_t x, std::uint32_t y) { return 0xFF000000u | (x * 7 & 255) | (y * 5 & 255) << 8 | (x * y & 255) << 16; };
    std::vector<std::uint32_t> px;
    for (std::uint32_t y = 0; y < 500; ++y)
        for (std::uint32_t x = 0; x < 700; ++x) px.push_back(pixel(x, y));

    const fs::path file = gt::app::photo_path(folder, "AC Cars 427 S/C '66", "suzuka:east?", "2026-12-27 14.05.33");
    CHECK(file.filename() == "AC Cars 427 S-C '66 - suzuka-east- - 2026-12-27 14.05.33.png");
    CHECK(gt::app::write_photo(file, px, 700, 500) == gt::platform::PhotoFault::None);
    CHECK(std::distance(fs::directory_iterator(folder), fs::directory_iterator()) == 1);  // nothing beside it
#ifndef _WIN32
    {   // A disk that is full in the middle: said, and nothing is left.
        rlimit before{};
        getrlimit(RLIMIT_FSIZE, &before);
        std::signal(SIGXFSZ, SIG_IGN);
        const rlimit little{4000, before.rlim_max};
        setrlimit(RLIMIT_FSIZE, &little);
        CHECK(gt::app::write_photo(folder / "full.png", px, 700, 500) == gt::platform::PhotoFault::Write);
        setrlimit(RLIMIT_FSIZE, &before);
        CHECK(std::distance(fs::directory_iterator(folder), fs::directory_iterator()) == 1);
    }
#endif
    CHECK(gt::app::photo_path(folder, "AC Cars 427 S/C '66", "suzuka:east?", "2026-12-27 14.05.33").filename() ==
          "AC Cars 427 S-C '66 - suzuka-east- - 2026-12-27 14.05.33 (2).png");
    CHECK(gt::app::photo_path(folder, "", "", "now").filename() == "now.png");

    const auto same = gt::app::read_photo(file, 1920);
    CHECK(same.width == 700 && same.height == 500 && same.rgba == px);
    const auto small = gt::app::read_photo(file, 350);  // each pixel is the average of four
    CHECK(small.width == 350 && small.height == 250);
    CHECK((small.rgba.at(0) & 255) == (0 + 7 + 0 + 7) / 4u && (small.rgba.at(0) >> 8 & 255) == (0 + 0 + 5 + 5) / 4u);

    const auto size = fs::file_size(file);
    fs::resize_file(file, size / 2);
    CHECK(gt::app::read_photo(file, 1920).rgba.empty());
    fs::resize_file(file, 20);
    CHECK(gt::app::read_photo(file, 1920).rgba.empty());
    CHECK(gt::app::read_photo(folder / "none.png", 1920).rgba.empty());
    std::ofstream(folder / "a file") << "x";
    CHECK(gt::app::write_photo(folder / "a file" / "p.png", px, 700, 500) == gt::platform::PhotoFault::Write);
    fs::create_directories(folder / "a folder.png");
    CHECK(gt::app::write_photo(folder / "a folder.png", px, 700, 500) == gt::platform::PhotoFault::Write);
    fs::remove_all(folder);
    return failed != 0;
}
