#include "app/photo_file.hpp"

#include <zlib.h>

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <string_view>

namespace gt::app {
namespace fs = std::filesystem;

platform::PhotoFault write_photo(const fs::path &path, const std::vector<std::uint32_t> &rgba, std::uint32_t width, std::uint32_t height) {
    std::error_code error;
    fs::create_directories(path.parent_path(), error);
    if (error) return platform::PhotoFault::Write;
    fs::path part = path;  // a program that ends in the middle leaves no half picture among the photos
    part += ".part";
    std::ofstream file(part, std::ios::binary | std::ios::trunc);
    const auto big = [](std::uint8_t *to, std::uint32_t v) { for (int i = 0; i < 4; ++i) to[i] = static_cast<std::uint8_t>(v >> (24 - 8 * i)); };
    const auto chunk = [&](const char *type, const std::uint8_t *data, std::uint32_t size) {
        std::uint8_t length[4], sum[4];
        big(length, size);
        uLong crc = crc32(0, reinterpret_cast<const Bytef *>(type), 4);
        if (size != 0) crc = crc32(crc, data, size);
        big(sum, static_cast<std::uint32_t>(crc));
        file.write(reinterpret_cast<const char *>(length), 4).write(type, 4);
        if (size != 0) file.write(reinterpret_cast<const char *>(data), size);
        file.write(reinterpret_cast<const char *>(sum), 4);
    };
    file.write("\x89PNG\r\n\x1a\n", 8);
    std::uint8_t header[13] = {};
    big(header, width);
    big(header + 4, height);
    header[8] = 8;  // bits, then the kind: colour without alpha
    header[9] = 2;
    chunk("IHDR", header, sizeof header);
    z_stream z{};
    if (deflateInit(&z, 3) != Z_OK) return platform::PhotoFault::Memory;
    const std::size_t line = std::size_t{width} * 3;
    std::vector<std::uint8_t> row(line + 1), above(line), now(line), out(1u << 20);
    int state = Z_OK;
    for (std::uint32_t y = 0; y < height && file; ++y) {
        for (std::size_t x = 0; x < width; ++x)
            for (std::size_t c = 0; c < 3; ++c) now[x * 3 + c] = static_cast<std::uint8_t>(rgba[std::size_t{y} * width + x] >> (8 * c));
        row[0] = 2;  // each byte as the difference to the one above
        for (std::size_t i = 0; i < line; ++i) row[i + 1] = static_cast<std::uint8_t>(now[i] - above[i]);
        above.swap(now);
        z.next_in = row.data();
        z.avail_in = static_cast<uInt>(row.size());
        do {
            z.next_out = out.data();
            z.avail_out = static_cast<uInt>(out.size());
            state = deflate(&z, y + 1 == height ? Z_FINISH : Z_NO_FLUSH);
            if (const auto made = static_cast<std::uint32_t>(out.size() - z.avail_out); made != 0) chunk("IDAT", out.data(), made);
        } while (z.avail_out == 0 && state != Z_STREAM_END);
    }
    deflateEnd(&z);
    chunk("IEND", nullptr, 0);
    file.close();
    if (state == Z_STREAM_END && file) {
        fs::rename(part, path, error);
        if (!error) return platform::PhotoFault::None;
    }
    fs::remove(part, error);
    return platform::PhotoFault::Write;
}

SmallPhoto read_photo(const fs::path &path, std::uint32_t most_across) {
    std::ifstream file(path, std::ios::binary);
    const auto word = [](const std::uint8_t *b) { return static_cast<std::uint32_t>(b[0]) << 24 | static_cast<std::uint32_t>(b[1]) << 16 | static_cast<std::uint32_t>(b[2]) << 8 | b[3]; };
    std::uint8_t b[33];
    if (!file.read(reinterpret_cast<char *>(b), sizeof b) || b[1] != 'P' || word(b + 8) != 13) return {};
    const std::uint32_t width = word(b + 16), height = word(b + 20);
    if (b[24] != 8 || b[25] != 2 || b[28] != 0 || width == 0 || height == 0 || width > 32768 || height > 32768) return {};
    const std::uint32_t step = (width + most_across - 1) / most_across;
    SmallPhoto out{{}, width / step, height / step};
    if (out.width == 0 || out.height == 0) return {};
    out.rgba.reserve(std::size_t{out.width} * out.height);
    z_stream z{};
    if (inflateInit(&z) != Z_OK) return {};
    std::vector<std::uint8_t> row(std::size_t{width} * 3 + 1), above(row.size()), in;
    std::vector<std::uint32_t> sum(std::size_t{out.width} * 3);
    std::uint32_t y = 0;
    z.next_out = row.data();
    z.avail_out = static_cast<uInt>(row.size());
    while (y < out.height * step && file.read(reinterpret_cast<char *>(b), 8)) {
        const std::uint32_t size = word(b);
        if (std::string_view(reinterpret_cast<char *>(b) + 4, 4) != "IDAT") {
            file.seekg(static_cast<std::streamoff>(size) + 4, std::ios::cur);
            continue;
        }
        if (size > 1u << 26) break;
        in.resize(size);
        if (!file.read(reinterpret_cast<char *>(in.data()), size)) break;
        file.seekg(4, std::ios::cur);
        z.next_in = in.data();
        z.avail_in = size;
        while (y < out.height * step) {
            const int state = inflate(&z, Z_NO_FLUSH);
            if (z.avail_out != 0) {
                if (state != Z_OK && state != Z_BUF_ERROR) y = ~0u;  // damaged or cut off
                break;
            }
            for (std::size_t i = 1; i < row.size(); ++i) {  // each byte is the difference to others, by the row's first one
                const int left = i > 3 ? row[i - 3] : 0, up = above[i], corner = i > 3 ? above[i - 3] : 0, p = left + up - corner;
                const int near = std::abs(p - left) <= std::abs(p - up) && std::abs(p - left) <= std::abs(p - corner) ? left : std::abs(p - up) <= std::abs(p - corner) ? up : corner;
                const int add[5] = {0, left, up, (left + up) / 2, near};
                row[i] = static_cast<std::uint8_t>(row[i] + add[std::min<int>(row[0], 4)]);
            }
            for (std::size_t x = 0; x < std::size_t{out.width} * step; ++x)
                for (std::size_t c = 0; c < 3; ++c) sum[x / step * 3 + c] += row[x * 3 + c + 1];
            if (++y % step == 0) {
                for (std::size_t x = 0; x < out.width; ++x)
                    out.rgba.push_back(0xFF000000u | sum[x * 3] / (step * step) | sum[x * 3 + 1] / (step * step) << 8 | sum[x * 3 + 2] / (step * step) << 16);
                std::fill(sum.begin(), sum.end(), 0u);
            }
            above.swap(row);
            z.next_out = row.data();
            z.avail_out = static_cast<uInt>(row.size());
        }
    }
    inflateEnd(&z);
    if (out.rgba.size() != std::size_t{out.width} * out.height) return {};
    return out;
}

fs::path photo_path(const fs::path &folder, const std::string &car, const std::string &course, const std::string &when) {
    std::string name;
    for (const std::string &part : {car, course, when})
        if (!part.empty()) name += (name.empty() ? "" : " - ") + part;
    for (char &c : name)
        if (static_cast<unsigned char>(c) < 32 || std::string_view("<>:\"/\\|?*").find(c) != std::string_view::npos) c = '-';
    const auto path = [&](const std::string &n) { return folder / fs::path(std::u8string(n.begin(), n.end())); };
    std::error_code error;
    fs::path at = path(name + ".png");
    for (int i = 2; fs::exists(at, error); ++i) at = path(name + " (" + std::to_string(i) + ").png");
    return at;
}

} // namespace gt::app
