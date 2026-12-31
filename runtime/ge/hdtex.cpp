// GT native runtime: HD texture packs (hdtex.hpp). The pack is a file the player brought: everything read from it
// is bounded before it is allocated, and nothing is ever written under a name from it. MIT licensed; own code.
#include "ge/hdtex.hpp"

#include <zlib.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <fstream>
#include <list>
#include <mutex>
#include <set>
#include <sstream>
#include <thread>
#include <unordered_map>

#include "ge/texture.hpp"

namespace gt::ge {
namespace {

namespace fs = std::filesystem;

constexpr uint32_t kMaxSide = 2048;               // the largest in Hanz0's pack; 22 MiB with its mip levels
constexpr size_t kMaxFile = size_t{32} << 20;     // one PNG, packed or not
constexpr size_t kMaxDirectory = size_t{64} << 20;
constexpr size_t kMaxFiles = 100000;
constexpr size_t kMaxWaiting = size_t{192} << 20;  // decoded, not yet handed to the backend
constexpr uint32_t kKeep = 8;                      // frames a drawn texture is not thrown out for another
constexpr uint32_t kForget = 60;                   // frames a decoded picture not drawn waits for its upload to end
constexpr size_t kMaxResident = 2000;              // the larger have a memory allocation of their own; drivers allow 4096
constexpr size_t kSlice = size_t{4} << 20;         // a picture is handed over in parts of about this size
constexpr size_t kMaxTrackFile = size_t{32} << 20;  // one .gtt: 2048 squared with every size is about 5.6 MiB
constexpr size_t kMaxTrackIndex = size_t{16} << 20;
constexpr uint64_t kSmallCardBytes = uint64_t{4} << 30;  // below: the largest size of each texture is left out
// The game shows a letter's edge pixels a little darker than their true coverage (its fonts round to 16 levels);
// outlines grown by this much, in pixels of the font, have the same weight.
constexpr float kGrow = 0.033f;
constexpr uint8_t kSignature[8] = {0x89, 'P', 'N', 'G', 13, 10, 26, 10};

uint32_t le16(const uint8_t* p) { return static_cast<uint32_t>(p[0] | p[1] << 8); }
uint32_t le32(const uint8_t* p) { return le16(p) | le16(p + 2) << 16; }
uint32_t be32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) << 24 | static_cast<uint32_t>(p[1]) << 16 | static_cast<uint32_t>(p[2]) << 8 | p[3];
}

bool fail(std::string* error, std::string why) {
    if (error) *error = std::move(why);
    return false;
}

bool read_at(std::ifstream& f, uint64_t offset, void* out, size_t n) {
    f.seekg(static_cast<std::streamoff>(offset));
    return static_cast<bool>(f.read(static_cast<char*>(out), static_cast<std::streamsize>(n)));
}

// ---- the pack ---------------------------------------------------------------------------------------------------

struct File {
    fs::path path;  // of a folder's picture; empty in a zip
    uint32_t offset = 0, packed = 0, size = 0, crc = 0, method = 0;
};
using Files = std::unordered_map<std::string, File>;  // by the name without folders and ".png"

// "a/b/name.png" -> "name", the pictures of a pack; "a/b/name.svg" stays, a drawing. Empty for anything else.
std::string picture_name(std::string_view path) {
    if (path.ends_with(".svg") || path == "table.tsv") return std::string(path);
    if (!path.ends_with(".png") || path.starts_with('/') || path.find('\\') != path.npos || path.find(':') != path.npos) return {};
    for (size_t at = 0; at < path.size();) {
        size_t end = path.find('/', at);
        if (end == path.npos) end = path.size();
        if (path.substr(at, end - at) == "..") return {};
        at = end + 1;
    }
    const size_t slash = path.rfind('/');
    const size_t from = slash == path.npos ? 0 : slash + 1;
    return std::string(path.substr(from, path.size() - from - 4));
}

bool list_zip(const fs::path& path, Files& files, std::string* error) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) return fail(error, "cannot open the file");
    const uint64_t length = static_cast<uint64_t>(f.tellg());
    std::vector<uint8_t> tail(static_cast<size_t>(std::min<uint64_t>(length, 65535 + 22)));
    if (tail.size() < 22 || !read_at(f, length - tail.size(), tail.data(), tail.size())) return fail(error, "not a zip file");
    size_t end = tail.size() - 22;
    while (le32(&tail[end]) != 0x06054B50u)
        if (end-- == 0) return fail(error, "not a zip file, or cut off");
    const uint32_t count = le16(&tail[end + 10]), bytes = le32(&tail[end + 12]), offset = le32(&tail[end + 16]);
    // shortcut: no zip64 (packs over 4 GiB or 65535 files must be unpacked into a folder).
    if (count == 0xFFFF || bytes == 0xFFFFFFFFu || offset == 0xFFFFFFFFu) return fail(error, "zip64 is not supported: unpack it into a folder");
    if (bytes > kMaxDirectory || uint64_t{offset} + bytes > length) return fail(error, "damaged zip directory");
    std::vector<uint8_t> dir(bytes);
    if (!read_at(f, offset, dir.data(), dir.size())) return fail(error, "damaged zip directory");
    size_t at = 0;
    for (uint32_t i = 0; i < count; ++i) {
        if (dir.size() - at < 46 || le32(&dir[at]) != 0x02014B50u) return fail(error, "damaged zip directory");
        const uint8_t* e = &dir[at];
        const size_t name = le16(e + 28), next = 46 + name + le16(e + 30) + le16(e + 32);
        if (dir.size() - at < next) return fail(error, "damaged zip directory");
        File file;
        file.method = le16(e + 10);
        file.crc = le32(e + 16);
        file.packed = le32(e + 20);
        file.size = le32(e + 24);
        file.offset = le32(e + 42);
        const std::string picture = picture_name({reinterpret_cast<const char*>(e + 46), name});
        if (!picture.empty() && (file.method == 0 || file.method == 8) && file.size <= kMaxFile && file.packed <= kMaxFile)
            files.emplace(picture, std::move(file));
        at += next;
    }
    return true;
}

bool list_folder(const fs::path& path, Files& files, std::string* error) {
    std::error_code ec;
    size_t seen = 0;
    for (fs::recursive_directory_iterator it(path, fs::directory_options::skip_permission_denied, ec), end; !ec && it != end; it.increment(ec)) {
        if (++seen > kMaxFiles) return fail(error, "too many files in the folder");
        std::error_code type;
        if (!it->is_regular_file(type)) continue;
        const std::u8string name = it->path().filename().u8string();
        const std::string picture = picture_name({reinterpret_cast<const char*>(name.data()), name.size()});
        if (!picture.empty()) files.emplace(picture, File{.path = it->path()});
    }
    if (ec) return fail(error, "cannot read the folder: " + ec.message());
    return true;
}

bool read_picture(const fs::path& zip, const File& file, std::vector<uint8_t>& out, std::string* error) {
    if (!file.path.empty()) {
        std::ifstream f(file.path, std::ios::binary | std::ios::ate);
        if (!f) return fail(error, "cannot open the file");
        const auto size = static_cast<uint64_t>(f.tellg());
        if (size > kMaxFile) return fail(error, "file too large");
        out.resize(static_cast<size_t>(size));
        return read_at(f, 0, out.data(), out.size()) || fail(error, "cannot read the file");
    }
    std::ifstream f(zip, std::ios::binary);
    uint8_t head[30];
    if (!f || !read_at(f, file.offset, head, sizeof head) || le32(head) != 0x04034B50u) return fail(error, "damaged zip entry");
    std::vector<uint8_t> packed(file.packed);
    if (!read_at(f, uint64_t{file.offset} + 30 + le16(head + 26) + le16(head + 28), packed.data(), packed.size()))
        return fail(error, "zip entry cut off");
    if (file.method == 0) {
        out = std::move(packed);
    } else {
        out.resize(file.size);  // at most kMaxFile: a bomb ends here
        z_stream z{};
        if (inflateInit2(&z, -15) != Z_OK) return fail(error, "out of memory");
        z.next_in = packed.data();
        z.avail_in = static_cast<uInt>(packed.size());
        z.next_out = out.data();
        z.avail_out = static_cast<uInt>(out.size());
        const int r = inflate(&z, Z_FINISH);
        const size_t made = z.total_out;
        inflateEnd(&z);
        if (r != Z_STREAM_END || made != out.size()) return fail(error, "damaged zip entry");
    }
    if (crc32(0, out.data(), static_cast<uInt>(out.size())) != file.crc) return fail(error, "damaged zip entry (checksum)");
    return true;
}

// Each level half the one above, down to 1x1. Colour counts by its alpha, so that what is transparent does not
// darken edges; where a whole block is transparent the colour stays (some textures the game draws opaque have none).
std::vector<Picture> mip_chain(Picture base) {
    std::vector<Picture> chain;
    chain.push_back(std::move(base));
    while (chain.back().width > 1 || chain.back().height > 1) {
        const Picture& from = chain.back();
        Picture to{std::max(from.width / 2, 1u), std::max(from.height / 2, 1u), {}};
        to.rgba.resize(size_t{to.width} * to.height);
        for (uint32_t y = 0; y < to.height; ++y) {
            const uint32_t* r0 = &from.rgba[size_t{std::min(2 * y, from.height - 1)} * from.width];
            const uint32_t* r1 = &from.rgba[size_t{std::min(2 * y + 1, from.height - 1)} * from.width];
            for (uint32_t x = 0; x < to.width; ++x) {
                const uint32_t x0 = std::min(2 * x, from.width - 1), x1 = std::min(2 * x + 1, from.width - 1);
                const uint32_t t[4] = {r0[x0], r0[x1], r1[x0], r1[x1]};
                uint32_t alpha = 0, weighted[3] = {}, plain[3] = {};
                for (const uint32_t p : t) {
                    alpha += p >> 24;
                    for (int c = 0; c < 3; ++c) {
                        plain[c] += p >> (8 * c) & 255u;
                        weighted[c] += (p >> (8 * c) & 255u) * (p >> 24);
                    }
                }
                uint32_t v = ((alpha + 2) / 4) << 24;
                for (int c = 0; c < 3; ++c) v |= (alpha ? (weighted[c] + alpha / 2) / alpha : (plain[c] + 2) / 4) << (8 * c);
                to.rgba[size_t{y} * to.width + x] = v;
            }
        }
        chain.push_back(std::move(to));
    }
    return chain;
}

void put_chunk(std::string& out, const char* tag, const uint8_t* data, size_t n) {
    const auto big = [&](uint32_t v) {
        for (int shift = 24; shift >= 0; shift -= 8) out.push_back(static_cast<char>(v >> shift & 255u));
    };
    big(static_cast<uint32_t>(n));
    const size_t from = out.size();
    out.append(tag, 4);
    out.append(reinterpret_cast<const char*>(data), n);
    big(static_cast<uint32_t>(crc32(0, reinterpret_cast<const uint8_t*>(out.data() + from), static_cast<uInt>(n + 4))));
}

constexpr const char* kTable =
#include "ge/hdtex_uces01245.inc"
    ;

} // namespace

std::string texture_key(const uint32_t* rgba, uint32_t width, uint32_t height) {
    char name[48];
    std::snprintf(name, sizeof name, "%ux%u-%016llx", width, height,
                  static_cast<unsigned long long>(hash_bytes(reinterpret_cast<const uint8_t*>(rgba), size_t{width} * height * 4)));
    return name;
}

bool write_png(const fs::path& path, const uint32_t* rgba, uint32_t width, uint32_t height) {
    std::vector<uint8_t> raw;
    raw.reserve((size_t{width} * 4 + 1) * height);
    for (uint32_t y = 0; y < height; ++y) {
        raw.push_back(0);
        const auto* row = reinterpret_cast<const uint8_t*>(rgba + size_t{y} * width);
        raw.insert(raw.end(), row, row + size_t{width} * 4);
    }
    uLongf n = compressBound(static_cast<uLong>(raw.size()));
    std::vector<uint8_t> packed(n);
    if (compress2(packed.data(), &n, raw.data(), static_cast<uLong>(raw.size()), Z_BEST_SPEED) != Z_OK) return false;
    uint8_t header[13] = {};
    for (int i = 0; i < 4; ++i) {
        header[i] = static_cast<uint8_t>(width >> (24 - 8 * i));
        header[4 + i] = static_cast<uint8_t>(height >> (24 - 8 * i));
    }
    header[8] = 8;
    header[9] = 6;
    std::string out(reinterpret_cast<const char*>(kSignature), 8);
    put_chunk(out, "IHDR", header, sizeof header);
    put_chunk(out, "IDAT", packed.data(), n);
    put_chunk(out, "IEND", nullptr, 0);
    std::ofstream f(path, std::ios::binary);
    return static_cast<bool>(f.write(out.data(), static_cast<std::streamsize>(out.size())));
}

std::string palette_key(const uint8_t* clut, size_t bytes, uint32_t clut_word) {
    char name[32];
    std::snprintf(name, sizeof name, "p-%016llx-%06x", static_cast<unsigned long long>(hash_bytes(clut, bytes)), clut_word & 0xFFFFFFu);
    return name;
}

void write_palette(const fs::path& path, uint32_t clut_word, uint32_t format, const uint8_t* clut, uint32_t bytes) {
    std::error_code ec;
    if (fs::exists(path, ec)) return;
    const uint32_t head[3] = {clut_word, format, bytes};  // shortcut: host order, little endian on every target
    std::ofstream f(path, std::ios::binary);
    f.write(reinterpret_cast<const char*>(head), sizeof head);
    f.write(reinterpret_cast<const char*>(clut), bytes);
}

struct PictureDump::Impl {
    static constexpr size_t kMostWaiting = 64;
    fs::path folder;
    std::set<std::string> known, palettes;  // the names in the list, of both kinds
    std::mutex lock;
    std::condition_variable_any more;
    std::deque<Job> waiting;
    std::jthread writer;  // last: it uses all of the above

    void write(const Job& job) {
        const std::string name = texture_key(job.rgba.data(), job.width, job.height);
        std::string palette = "-";
        if (!job.clut.empty()) {
            palette = palette_key(job.clut.data(), job.clut.size(), job.clut_word);
            palette += '-' + std::to_string(job.width) + 'x' + std::to_string(job.height);
        }
        if (known.contains(name) || (job.changing && palettes.contains(palette))) return;
        // Renamed when it is whole, listed after that: a game that is ended in between leaves no broken picture behind.
        const fs::path file = folder / (name + ".png"), part = folder / (name + ".part");
        std::error_code ec;
        if (!write_png(part, job.rgba.data(), job.width, job.height)) {  // a full disk
            fs::remove(part, ec);
            return;
        }
        fs::rename(part, file, ec);
        if (ec) return;
        if (!job.clut.empty()) {
            const std::string own = palette_key(job.clut.data(), job.clut.size(), job.clut_word);
            write_palette(folder / (own + ".clut"), job.clut_word, job.format, job.clut.data(), static_cast<uint32_t>(job.clut.size()));
        }
        const std::string line = name + '\t' + palette + '\n';
        std::ofstream list(folder / "pictures.tsv", std::ios::app | std::ios::binary);
        if (list.write(line.data(), static_cast<std::streamsize>(line.size())).flush()) known.insert(name), palettes.insert(palette);
    }

    void run(const std::stop_token& stop) {
        std::error_code ec;
        fs::create_directories(folder, ec);
        std::ifstream list(folder / "pictures.tsv", std::ios::binary);
        for (std::string line; std::getline(list, line);) {
            const size_t tab = line.find('\t');
            if (tab != line.npos) known.insert(line.substr(0, tab)), palettes.insert(line.substr(tab + 1));
        }
        list.close();
        for (;;) {
            std::unique_lock held(lock);
            if (!more.wait(held, stop, [&] { return !waiting.empty(); })) return;  // told to stop, and nothing waits
            const Job job = std::move(waiting.front());
            waiting.pop_front();
            held.unlock();
            write(job);
        }
    }
};

PictureDump::PictureDump(fs::path folder) : d_(std::make_unique<Impl>()) {
    d_->folder = std::move(folder);
    d_->writer = std::jthread([d = d_.get()](const std::stop_token& stop) { d->run(stop); });
}

PictureDump::~PictureDump() = default;

bool PictureDump::add(Job job) {
    {
        const std::lock_guard held(d_->lock);
        if (d_->waiting.size() >= Impl::kMostWaiting) return false;
        d_->waiting.push_back(std::move(job));
    }
    d_->more.notify_one();
    return true;
}

bool png_header(std::span<const uint8_t> file, uint32_t& width, uint32_t& height, std::string* error, bool power_of_two) {
    if (file.size() < 8 || std::memcmp(file.data(), kSignature, 8) != 0) return fail(error, "not a PNG file");
    if (file.size() < 33 || be32(&file[8]) != 13 || std::memcmp(&file[12], "IHDR", 4) != 0) return fail(error, "PNG without a header");
    const uint8_t* d = &file[16];
    const uint32_t w = be32(d), h = be32(d + 4), depth = d[8], type = d[9];
    if (w == 0 || h == 0 || w > kMaxSide || h > kMaxSide || (power_of_two && ((w & (w - 1)) != 0 || (h & (h - 1)) != 0)))
        return fail(error, "picture sides must be powers of two up to 2048");
    const bool depth_ok = depth == 8 || (depth == 16 && type != 3) || ((depth == 1 || depth == 2 || depth == 4) && (type == 0 || type == 3));
    if (!depth_ok || !(type == 0 || type == 2 || type == 3 || type == 4 || type == 6) || d[10] != 0 || d[11] != 0)
        return fail(error, "unsupported PNG");
    if (d[12] != 0) return fail(error, "interlaced PNG is not supported");
    width = w;
    height = h;
    return true;
}

bool decode_png(std::span<const uint8_t> file, Picture& out, std::string* error, bool power_of_two) {
    if (file.size() < 8 || std::memcmp(file.data(), kSignature, 8) != 0) return fail(error, "not a PNG file");
    uint32_t w = 0, h = 0, depth = 0, type = 0, colours = 0;
    std::vector<uint8_t> data;
    std::array<uint32_t, 256> palette{};
    int clear_colour[3] = {-1, -1, -1};  // tRNS of a grey or RGB picture
    for (size_t at = 8;;) {
        if (file.size() - at < 12) return fail(error, "PNG cut off");
        const size_t n = be32(&file[at]);
        if (n > file.size() - at - 12) return fail(error, "PNG cut off");
        const std::string_view tag(reinterpret_cast<const char*>(&file[at + 4]), 4);
        const uint8_t* d = &file[at + 8];
        at += 12 + n;
        if (tag == "IHDR") {
            if (w != 0 || n != 13 || at != 33) return fail(error, "bad PNG header");
            if (!png_header(file, w, h, error, power_of_two)) return false;
            depth = d[8];
            type = d[9];
        } else if (w == 0) {
            return fail(error, "PNG without a header");
        } else if (tag == "PLTE") {
            if (n % 3 != 0 || n > 768) return fail(error, "bad PNG palette");
            colours = static_cast<uint32_t>(n / 3);
            for (uint32_t i = 0; i < colours; ++i)
                palette[i] = d[3 * i] | static_cast<uint32_t>(d[3 * i + 1]) << 8 | static_cast<uint32_t>(d[3 * i + 2]) << 16 | 0xFF000000u;
        } else if (tag == "tRNS") {
            if (type == 3) {
                for (size_t i = 0; i < std::min<size_t>(n, colours); ++i)
                    palette[i] = (palette[i] & 0x00FFFFFFu) | static_cast<uint32_t>(d[i]) << 24;
            } else if ((type == 0 && n == 2) || (type == 2 && n == 6)) {
                for (size_t c = 0; c < n / 2; ++c) clear_colour[c] = d[2 * c] << 8 | d[2 * c + 1];
            }
        } else if (tag == "IDAT") {
            data.insert(data.end(), d, d + n);
        } else if (tag == "IEND") {
            break;
        }
    }
    if (w == 0 || (type == 3 && colours == 0)) return fail(error, "PNG without picture");

    const uint32_t channels = type == 2 ? 3 : type == 4 ? 2 : type == 6 ? 4 : 1;
    const size_t row = (size_t{w} * channels * depth + 7) / 8, step = std::max<size_t>(channels * depth / 8, 1);
    std::vector<uint8_t> raw((row + 1) * h);  // bounded by kMaxSide: what the data holds beyond it is refused
    {
        z_stream z{};
        if (inflateInit(&z) != Z_OK) return fail(error, "out of memory");
        z.next_in = data.data();
        z.avail_in = static_cast<uInt>(data.size());
        z.next_out = raw.data();
        z.avail_out = static_cast<uInt>(raw.size());
        const int r = inflate(&z, Z_FINISH);
        const size_t made = z.total_out;
        inflateEnd(&z);
        if (r != Z_STREAM_END || made != raw.size()) return fail(error, "damaged PNG data");
    }
    for (uint32_t y = 0; y < h; ++y) {
        uint8_t* line = &raw[y * (row + 1) + 1];
        const uint8_t* above = y ? line - (row + 1) : nullptr;
        const uint8_t filter = line[-1];
        if (filter > 4) return fail(error, "damaged PNG data");
        for (size_t i = 0; i < row && filter != 0; ++i) {
            const int a = i >= step ? line[i - step] : 0, b = above ? above[i] : 0, c = above && i >= step ? above[i - step] : 0;
            int guess = filter == 1 ? a : filter == 2 ? b : (a + b) / 2;
            if (filter == 4) {
                const int p = a + b - c, pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
                guess = pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
            }
            line[i] = static_cast<uint8_t>(line[i] + guess);
        }
    }
    out.width = w;
    out.height = h;
    out.rgba.resize(size_t{w} * h);
    for (uint32_t y = 0; y < h; ++y) {
        const uint8_t* line = &raw[y * (row + 1) + 1];
        uint32_t* to = &out.rgba[size_t{y} * w];
        if (type == 6 && depth == 8) {
            std::memcpy(to, line, row);
            continue;
        }
        for (uint32_t x = 0; x < w; ++x) {
            uint32_t s[4];  // the pixel's samples, as stored
            for (uint32_t c = 0; c < channels; ++c) {
                const size_t i = size_t{x} * channels + c;
                s[c] = depth == 8    ? line[i]
                       : depth == 16 ? static_cast<uint32_t>(line[2 * i] << 8 | line[2 * i + 1])
                                     : (line[i * depth / 8] >> (8 - depth - i * depth % 8)) & ((1u << depth) - 1u);
            }
            if (type == 3) {
                if (s[0] >= colours) return fail(error, "damaged PNG data");
                to[x] = palette[s[0]];
                continue;
            }
            const auto byte = [&](uint32_t v) { return depth == 16 ? v >> 8 : v * (255u / ((1u << depth) - 1u)); };
            const bool grey = channels < 3;
            const uint32_t r = byte(s[0]), g = grey ? r : byte(s[1]), b = grey ? r : byte(s[2]);
            uint32_t a = channels == 2 ? byte(s[1]) : channels == 4 ? byte(s[3]) : 255u;
            if (static_cast<int>(s[0]) == clear_colour[0] && (grey || (static_cast<int>(s[1]) == clear_colour[1] && static_cast<int>(s[2]) == clear_colour[2])))
                a = 0;
            to[x] = r | g << 8 | b << 16 | a << 24;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------

// One BC7 size of a track texture: width x height pixels as 16-byte blocks, top row first.
struct BlockLevel {
    uint32_t width = 0, height = 0;
    std::vector<uint8_t> data;
};
struct TrackEntry {
    std::string hex;
    std::vector<std::string> files;
};
// Loading state of one .gtt, shared between the render thread, the expectation thread and any thread that calls expect().
struct TrackLoad {
    std::mutex lock;  // `error`, blocks and the sizes while done
    std::atomic<bool> done{false}, failed{false};
    bool queued = false;  // under HdTextures::Impl::track_lock
    std::string error;
    std::vector<BlockLevel> blocks;
    uint32_t width = 0, height = 0;
    size_t bytes = 0;
    fs::path file;
    bool small_card = false;
};

struct HdTextures::Item {
    enum class State : uint8_t { Idle, Waiting, Ready, Resident, Failed };
    enum class Kind : uint8_t { Pack, Drawing, Letter, Own, Track };
    // Fixed: the loading threads read them.
    const File* file = nullptr;
    const std::string* name = nullptr;
    std::shared_ptr<const std::vector<uint8_t>> png;  // of an own picture, which has no File
    fs::path own_file;                                // its PNG when it is not held
    Kind kind = Kind::Pack;
    bool mod = false;                    // a mod's picture for the game's
    bool pad = false;                    // OwnPicture::pad
    uint32_t width = 0, height = 0;      // of a drawing, as drawn; of an own picture, the game's size at our scale
    float share_u = 1, share_v = 1;      // of the game's texture it covers
    std::vector<std::array<uint32_t, 4>> parts;  // x, y, width, height: only these are drawn, when there are any;
    std::vector<uint32_t> original;              // around them stays the game's own picture
    WrittenLetter letter{};              // of a letter: its place in the cell
    std::array<uint32_t, 16> colours{};  // and the texture's palette
    std::shared_ptr<TrackLoad> track_load;  // of a texture of the HD tracks store
    // From here on the render thread's.
    State state = State::Idle;
    bool opaque = true;
    uint32_t used_frame = 0, asked_frame = 0;
    uint32_t level = 0, row = 0;  // while Ready and partly handed over (handle is set)
    TextureHandle handle = kNoTexture;
    size_t bytes = 0;  // of its levels, while Ready or Resident
    std::vector<Picture> levels;  // while Ready
};

struct HdTextures::Impl {
    struct Done {
        Item* item;
        std::vector<Picture> levels;  // empty: failed
        bool opaque = true;
        double ms = 0;
        std::string error;
    };
    Options options;
    fs::path pack;
    Files files, art, replace;
    std::unordered_map<std::string, Item> items, mods, drawings;  // by key; the nodes of these maps do not move
    // Mods' pictures that replace() set aside: a loading thread may still hold one.
    std::list<std::pair<Files, std::unordered_map<std::string, Item>>> old;
    std::unordered_map<uint32_t, Item*> marked;                   // own pictures known by their mark
    std::unordered_map<uint64_t, std::vector<std::pair<uint32_t, uint32_t>>> sizes;  // of drawings, by the texture's
    struct Cell {
        WrittenLetter letter;
        const std::pair<const std::string, File>* outline;
    };
    std::unordered_map<uint64_t, Cell> cells;  // letters written, by the bytes of their buffer
    std::vector<std::pair<uint32_t, uint32_t>> shapes;  // stride and height of these buffers
    std::unordered_map<uint64_t, Item> letters;  // by those bytes, the palette and the texture's size
    std::vector<uint32_t> scratch;
    std::vector<Item*> ready, resident;
    GeBackend* backend = nullptr;  // the one that holds the pictures handed over in part
    Stats stats;
    uint32_t frame = 1;
    size_t frame_bytes = 0;
    double frame_ms = 0;

    std::mutex lock;  // for what follows
    std::condition_variable wake;
    std::vector<Item*> wanted;  // the last asked for is loaded first
    std::vector<Done> done;
    size_t waiting = 0;  // bytes decoded and not yet handed to the backend
    bool stop = false;
    std::vector<std::thread> threads;

    // The joined HD tracks store (index.tsv, t/<hex>.gtt). The maps stay as open_tracks() made them, so any thread may
    // look a key up while the expectation thread fills its TrackLoad.
    bool has_tracks = false;
    std::unordered_map<std::string, TrackEntry> track_index;
    std::unordered_map<std::string, Item> tracks;  // by texture key; the nodes of this map do not move
    std::unordered_map<std::string, std::shared_ptr<TrackLoad>> track_loads;
    std::mutex track_lock;  // for what follows
    std::condition_variable track_wake;
    std::deque<std::shared_ptr<TrackLoad>> track_queue;
    std::atomic<size_t> track_pending{0};
    bool track_stop = false;
    std::jthread track_thread;

    ~Impl() {
        {
            const std::scoped_lock held(lock);
            stop = true;
        }
        wake.notify_all();
        {
            const std::scoped_lock held(track_lock);
            track_stop = true;
        }
        track_wake.notify_all();
        if (track_thread.joinable()) track_thread.join();
        for (std::thread& t : threads) t.join();
    }

    // index.tsv: "1\t<n>", then "<key>\t<hex>\t<file,file,...>". A broken index leaves the store unused, with one line.
    void open_tracks() {
        const fs::path index = options.tracks / "index.tsv";
        std::string why;
        std::ifstream f(index, std::ios::binary | std::ios::ate);
        if (!f) why = "cannot read " + index.string();
        std::vector<char> text;
        if (why.empty()) {
            const auto size = static_cast<uint64_t>(f.tellg());
            if (size == 0) why = "index is empty";
            else if (size > kMaxTrackIndex) why = "index is too large";
            else {
                text.resize(static_cast<size_t>(size));
                if (!read_at(f, 0, text.data(), text.size())) why = "cannot read " + index.string();
            }
        }
        const auto hex_digit = [](char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); };
        if (why.empty()) {
            std::istringstream lines(std::string(text.data(), text.size()));
            std::string line;
            if (!std::getline(lines, line)) why = "index is empty";
            else {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                const size_t tab = line.find('\t');
                if (tab == line.npos || line.substr(0, tab) != "1") why = "index is not version 1";
            }
            while (why.empty() && std::getline(lines, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (line.empty()) continue;
                const size_t first = line.find('\t');
                const size_t second = first == line.npos ? line.npos : line.find('\t', first + 1);
                if (first == line.npos || second == line.npos) { why = "a line of the index is damaged"; break; }
                TrackEntry entry;
                entry.hex = line.substr(first + 1, second - first - 1);
                if (entry.hex.size() != 32 || !std::all_of(entry.hex.begin(), entry.hex.end(), hex_digit)) { why = "a line of the index has a bad name"; break; }
                for (char& c : entry.hex) if (c >= 'A' && c <= 'F') c = static_cast<char>(c - 'A' + 'a');
                const std::string key = line.substr(0, first);
                if (key.empty() || key.find('\\') != key.npos || key.find(':') != key.npos) { why = "a line of the index has a bad key"; break; }
                for (size_t at = second + 1; at <= line.size();) {
                    size_t end = line.find(',', at);
                    if (end == line.npos) end = line.size();
                    const std::string name = line.substr(at, end - at);
                    if (!name.empty()) entry.files.push_back(name);
                    at = end + 1;
                }
                track_index.emplace(key, std::move(entry));
                if (track_index.size() > kMaxFiles) { why = "too many lines in the index"; break; }
            }
        }
        if (!why.empty()) {
            std::fprintf(stderr, "[hdtex] tracks %s: %s\n", options.tracks.string().c_str(), why.c_str());
            track_index.clear();
            return;
        }
        for (const auto& [key, entry] : track_index) {
            auto [it, added] = tracks.try_emplace(key);
            Item& item = it->second;
            item.kind = Item::Kind::Track;
            item.name = &it->first;
            auto load = std::make_shared<TrackLoad>();
            load->file = options.tracks / "t" / (entry.hex + ".gtt");
            load->small_card = options.card_bytes != 0 && options.card_bytes < kSmallCardBytes;
            item.track_load = load;
            track_loads.emplace(key, std::move(load));
        }
        has_tracks = !tracks.empty();
    }

    // Gives the memory of a track texture back; the next use reads its file again.
    void forget_track(Item& item) {
        const std::shared_ptr<TrackLoad>& load = item.track_load;
        if (!load) return;
        {
            const std::scoped_lock held(load->lock);
            load->blocks.clear();
            load->bytes = 0;
            load->width = load->height = 0;
            load->error.clear();
        }
        {
            const std::scoped_lock held(track_lock);
            load->queued = false;
        }
        load->failed.store(false, std::memory_order_release);
        load->done.store(false, std::memory_order_release);
        item.bytes = 0;
        item.level = item.row = 0;
    }

    void request_track(const std::shared_ptr<TrackLoad>& load) {
        bool notify = false;
        {
            const std::scoped_lock held(track_lock);
            if (!load->queued) {
                load->queued = true;
                track_queue.push_back(load);
                track_pending.fetch_add(1, std::memory_order_acq_rel);
                notify = true;
            }
        }
        if (notify) track_wake.notify_one();
    }

    // The textures that belong to a course (or to the race's common file), whether or not the race asked first.
    void expect(const std::string& course) {
        if (!has_tracks) return;
        std::vector<std::shared_ptr<TrackLoad>> added;
        {
            const std::scoped_lock held(track_lock);
            for (const auto& [key, entry] : track_index) {
                bool match = false;
                for (const std::string& file : entry.files) {
                    if (file == "race" || file == course ||
                        (course.size() >= 4 && file.size() >= 4 && file.compare(0, 4, course, 0, 4) == 0)) {
                        match = true;
                        break;
                    }
                }
                if (!match) continue;
                const auto at = track_loads.find(key);
                if (at == track_loads.end()) continue;
                const std::shared_ptr<TrackLoad>& load = at->second;
                if (load->done.load(std::memory_order_acquire) || load->queued) continue;
                load->queued = true;
                added.push_back(load);
            }
            for (const auto& load : added) track_queue.push_back(load);
            if (!added.empty()) track_pending.fetch_add(added.size(), std::memory_order_acq_rel);
        }
        if (!added.empty()) track_wake.notify_one();
    }

    // Reads one .gtt: GTHT, version 1, width, height, levels, CRC-32 of the blocks, then BC7 blocks, largest first.
    void load_track(const std::shared_ptr<TrackLoad>& load) {
        std::vector<BlockLevel> levels;
        uint32_t width = 0, height = 0;
        size_t total_bytes = 0;
        std::string error;
        do {
            std::ifstream f(load->file, std::ios::binary | std::ios::ate);
            if (!f) { error = "cannot open the file"; break; }
            const auto size = static_cast<uint64_t>(f.tellg());
            if (size < 24) { error = "cut off"; break; }
            if (size > kMaxTrackFile) { error = "file too large"; break; }
            std::vector<uint8_t> file(static_cast<size_t>(size));
            if (!read_at(f, 0, file.data(), file.size())) { error = "cannot read the file"; break; }
            if (std::memcmp(file.data(), "GTHT", 4) != 0) { error = "not a GTHT file"; break; }
            if (le32(&file[4]) != 1) { error = "unsupported version"; break; }
            width = le32(&file[8]);
            height = le32(&file[12]);
            const uint32_t count = le32(&file[16]);
            const uint32_t crc = le32(&file[20]);
            if (width == 0 || height == 0 || width > kMaxSide || height > kMaxSide) { error = "bad size"; break; }
            std::vector<std::pair<uint32_t, uint32_t>> dims;
            for (uint32_t w = width, h = height;;) {
                dims.emplace_back(w, h);
                if (w == 1 && h == 1) break;
                w = std::max(w / 2, 1u);
                h = std::max(h / 2, 1u);
                if (dims.size() > 13) break;
            }
            if (dims.size() != count) { error = "wrong number of sizes"; break; }
            size_t blocks_total = 0;
            for (const auto& [w, h] : dims) blocks_total += size_t{(w + 3) / 4} * ((h + 3) / 4) * 16;
            if (24 + blocks_total != file.size()) { error = "cut off or too long"; break; }
            if (crc32(0, &file[24], static_cast<uInt>(blocks_total)) != crc) { error = "damaged (checksum)"; break; }
            size_t at = 24;
            levels.reserve(dims.size());
            for (const auto& [w, h] : dims) {
                const size_t n = size_t{(w + 3) / 4} * ((h + 3) / 4) * 16;
                BlockLevel level;
                level.width = w;
                level.height = h;
                level.data.assign(file.begin() + static_cast<ptrdiff_t>(at), file.begin() + static_cast<ptrdiff_t>(at + n));
                levels.push_back(std::move(level));
                at += n;
            }
            if (load->small_card) {
                if (levels.size() <= 1) { error = "the card leaves out its only size"; break; }
                levels.erase(levels.begin());
            }
            width = levels.front().width;
            height = levels.front().height;
            for (const BlockLevel& level : levels) total_bytes += level.data.size();
        } while (false);
        const bool failed = !error.empty();
        {
            const std::scoped_lock held(load->lock);
            if (failed) load->error = std::move(error);
            else load->blocks = std::move(levels), load->width = width, load->height = height, load->bytes = total_bytes;
        }
        load->failed.store(failed, std::memory_order_release);
        load->done.store(true, std::memory_order_release);
    }

    void run_tracks() {
        for (;;) {
            std::shared_ptr<TrackLoad> load;
            {
                std::unique_lock held(track_lock);
                track_wake.wait(held, [&] { return track_stop || !track_queue.empty(); });
                if (track_stop) return;
                load = std::move(track_queue.front());
                track_queue.pop_front();
            }
            load_track(load);
            track_pending.fetch_sub(1, std::memory_order_acq_rel);
        }
    }

    void load() {
        std::unique_lock held(lock);
        while (true) {
            wake.wait(held, [&] { return stop || (!wanted.empty() && waiting < kMaxWaiting); });
            if (stop) return;
            Done result{wanted.back(), {}, true, 0, {}};
            wanted.pop_back();
            held.unlock();
            size_t bytes = 0;
            const Item& item = *result.item;
            const auto from = std::chrono::steady_clock::now();
            try {
                std::vector<uint8_t> file;
                Picture picture;
                if (item.kind == Item::Kind::Own) {
                    const bool read = item.png != nullptr || read_picture({}, File{.path = item.own_file}, file, &result.error);
                    if (read && decode_png(item.png != nullptr ? *item.png : file, picture, &result.error, false)) {
                        if (item.pad) pad(picture, item.width, item.height);
                        premultiplied(std::move(picture), result);
                        // Levels larger than what the box has on screen would only take room.
                        while (result.levels.size() > 1 && result.levels[1].width >= item.width && result.levels[1].height >= item.height)
                            result.levels.erase(result.levels.begin());
                    }
                } else if (item.kind != Item::Kind::Pack) {
                    if (read_picture(options.drawings, *item.file, file, &result.error)) draw(item, std::move(file), result);
                } else if (read_picture(pack, *item.file, file, &result.error) && decode_png(file, picture, &result.error)) {
                    result.levels = mip_chain(std::move(picture));
                }
            } catch (const std::bad_alloc&) {
                result.error = "out of memory";
                result.levels.clear();
            }
            result.ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
            for (const Picture& p : result.levels) bytes += p.rgba.size() * 4;
            held.lock();
            waiting += bytes;
            done.push_back(std::move(result));
        }
    }

    // Clear space around the picture until it has the shape w:h.
    static void pad(Picture& picture, uint32_t w, uint32_t h) {
        const uint32_t width = std::max(picture.width, (picture.height * w + h / 2) / h);
        const uint32_t height = std::max(picture.height, (picture.width * h + w / 2) / w);
        if (width == picture.width && height == picture.height) return;
        Picture whole{width, height, std::vector<uint32_t>(size_t{width} * height)};
        for (uint32_t y = 0; y < picture.height; ++y)
            std::copy_n(&picture.rgba[size_t{y} * picture.width], picture.width,
                        &whole.rgba[size_t{y + (height - picture.height) / 2} * width + (width - picture.width) / 2]);
        picture = std::move(whole);
    }

    static void premultiplied(Picture picture, Done& result) {
        result.opaque = std::all_of(picture.rgba.begin(), picture.rgba.end(), [](uint32_t p) { return p >> 24 == 255; });
        result.levels = mip_chain(std::move(picture));
        if (result.opaque) return;
        for (Picture& level : result.levels) {
            for (uint32_t& p : level.rgba) {
                const uint32_t a = p >> 24;
                uint32_t v = a << 24;
                for (int c = 0; c < 24; c += 8) v |= ((p >> c & 255u) * a + 127) / 255 << c;
                p = v;
            }
        }
    }

    // A letter's outline as a drawing of its whole cell. The file is "<svg ... viewBox="left top width height">...</svg>",
    // in 1/64 pixels from the pen's place on the baseline.
    static bool place_letter(const WrittenLetter& l, std::vector<uint8_t>& svg) {
        const std::string_view text(reinterpret_cast<const char*>(svg.data()), svg.size());
        const size_t box = text.find("viewBox=\""), open = text.find('>', box), close = text.rfind("</svg>");
        float left = 0, top = 0, width = 0, rows = 0;
        if (box == text.npos || open == text.npos || close == text.npos || close < open ||
            std::sscanf(std::string(text.substr(box, 80)).c_str(), "viewBox=\"%f %f %f %f", &left, &top, &width, &rows) != 4)
            return false;
        // A font with other letters than ours, but the same name.
        if (width != static_cast<float>(l.width * 64) || rows != static_cast<float>(l.rows * 64)) return false;
        char head[320];
        std::snprintf(head, sizeof head,
                      "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%u\" height=\"%u\"><g transform=\"translate(%.4f %.4f) "
                      "scale(0.015625)\" stroke=\"#000\" stroke-width=\"%.4f\">",
                      l.stride * 2, l.height, static_cast<double>(l.x - left / 64), static_cast<double>(l.y - top / 64),
                      static_cast<double>(2 * 64 * kGrow));
        std::string placed = head;
        placed.append(text.substr(open + 1, close - open - 1)).append("</g></svg>");
        svg.assign(placed.begin(), placed.end());
        return true;
    }

    // Of a picture with many symbols in it only some are drawn: the others as the GE shows them, smooth between pixels.
    void keep_others(const Item& item, Picture& level) const {
        const uint32_t w = item.width / options.scale, h = item.height / options.scale;
        const float across = static_cast<float>(w) / static_cast<float>(level.width), down = static_cast<float>(h) / static_cast<float>(level.height);
        for (uint32_t y = 0; y < level.height; ++y) {
            const float v = (static_cast<float>(y) + 0.5f) * down, fy = std::clamp(v - 0.5f, 0.0f, static_cast<float>(h - 1));
            for (uint32_t x = 0; x < level.width; ++x) {
                const float u = (static_cast<float>(x) + 0.5f) * across, fx = std::clamp(u - 0.5f, 0.0f, static_cast<float>(w - 1));
                const auto drawn = [&](const auto& p) {
                    return u >= static_cast<float>(p[0]) && u < static_cast<float>(p[0] + p[2]) && v >= static_cast<float>(p[1]) && v < static_cast<float>(p[1] + p[3]);
                };
                if (std::any_of(item.parts.begin(), item.parts.end(), drawn)) continue;
                const auto x0 = static_cast<uint32_t>(fx), y0 = static_cast<uint32_t>(fy);
                const float right = fx - static_cast<float>(x0), below = fy - static_cast<float>(y0);
                float sum[4] = {};  // colour times alpha
                for (uint32_t i = 0; i < 4; ++i) {
                    const uint32_t px = std::min(x0 + (i & 1u), w - 1), py = std::min(y0 + (i >> 1), h - 1);
                    const uint32_t p = item.original[size_t{py} * w + px];
                    const float a = static_cast<float>(p >> 24) * ((i & 1u) != 0 ? right : 1 - right) * (i > 1 ? below : 1 - below);
                    for (int k = 0; k < 3; ++k) sum[k] += a * static_cast<float>(p >> (8 * k) & 255u) / 255;
                    sum[3] += a;
                }
                uint32_t& out = level.rgba[size_t{y} * level.width + x];
                out = 0;
                for (int k = 0; k < 4; ++k) out |= static_cast<uint32_t>(sum[k] + 0.5f) << (8 * k);
            }
        }
    }

    void draw(const Item& item, std::vector<uint8_t> svg, Done& result) const {
        if (item.kind == Item::Kind::Letter && !place_letter(item.letter, svg)) {
            result.error = "the outline is of another size than the font's letter";
            return;
        }
        std::vector<Picture> levels;
        size_t pixels = 0;
        for (uint32_t w = item.width, h = item.height;; w = std::max(w / 2, 1u), h = std::max(h / 2, 1u)) {
            levels.push_back({w, h, {}});
            pixels += size_t{w} * h;
            if (w == 1 && h == 1) break;
        }
        std::vector<uint32_t> all(pixels);
        if (!options.draw(svg.data(), svg.size(), item.width, item.height, reinterpret_cast<uint8_t*>(all.data()), pixels * 4)) {
            result.error = "cannot be drawn";
            return;
        }
        if (item.kind == Item::Kind::Letter) {
            // The colour the texture's palette has for this much of a pixel, between two of its 16 where needed.
            std::array<uint32_t, 256> ramp;
            for (uint32_t i = 0; i < 256; ++i) {
                const uint32_t at = i / 17, part = i % 17, a = item.colours[at], b = item.colours[std::min(at + 1, 15u)];
                uint32_t c[4];
                for (int k = 0; k < 4; ++k) c[k] = ((a >> (8 * k) & 255u) * (17 - part) + (b >> (8 * k) & 255u) * part + 8) / 17;
                for (int k = 0; k < 3; ++k) c[k] = (c[k] * c[3] + 127) / 255;
                ramp[i] = c[0] | c[1] << 8 | c[2] << 16 | c[3] << 24;
            }
            for (uint32_t& p : all) p = ramp[p >> 24];
        }
        const uint32_t* from = all.data();
        for (Picture& p : levels) {
            p.rgba.assign(from, from + size_t{p.width} * p.height);
            from += p.rgba.size();
            if (!item.parts.empty()) keep_others(item, p);
        }
        result.opaque = std::all_of(levels[0].rgba.begin(), levels[0].rgba.end(), [](uint32_t p) { return p >> 24 == 255; });
        result.levels = std::move(levels);
    }

    // The entry for the game's picture `key` of w x h pixels, which lies in a texture with sides of powers of two.
    Item& drawing(const std::string& key, uint32_t w, uint32_t h) {
        const uint32_t across = std::bit_ceil(w), down = std::bit_ceil(h);
        Item& item = drawings[key];
        item.share_u = static_cast<float>(w) / static_cast<float>(across);
        item.share_v = static_cast<float>(h) / static_cast<float>(down);
        auto& known = sizes[uint64_t{across} << 32 | down];
        if (std::find(known.begin(), known.end(), std::pair{w, h}) == known.end()) known.emplace_back(w, h);
        return item;
    }

    void add_own(const OwnPicture& own) {
        if (own.width == 0 || own.height == 0 || own.width > 512 || own.height > 512) return;
        Item* item = nullptr;
        if (own.mark != 0) {
            // Not among `sizes`: find_drawing knows it at a glance, however many there are.
            const auto [it, added] = drawings.try_emplace("@" + std::to_string(own.mark));
            if (!added) return;
            item = &it->second;
            item->name = &it->first;
            item->share_u = static_cast<float>(own.width) / static_cast<float>(std::bit_ceil(own.width));
            item->share_v = static_cast<float>(own.height) / static_cast<float>(std::bit_ceil(own.height));
            marked[own.mark] = item;
        } else {
            item = &drawing(own.key, own.width, own.height);
            if (item->name != nullptr) return;  // the same pixels as one of the game's, or added before
            item->name = &drawings.find(own.key)->first;
        }
        item->kind = Item::Kind::Own;
        item->png = own.png;
        item->own_file = own.file;
        item->pad = own.pad;
        item->width = own.width * options.scale;
        item->height = own.height * options.scale;
    }

    void open_drawings() {
        std::string why;
        std::vector<uint8_t> table;
        const auto file = list_zip(options.drawings, art, &why) ? art.find("table.tsv") : art.end();
        if (file == art.end() || !read_picture(options.drawings, file->second, table, &why)) {
            std::fprintf(stderr, "[hdart] %s: %s\n", options.drawings.string().c_str(), why.empty() ? "no table in it" : why.c_str());
            return;
        }
        std::istringstream lines(std::string(table.begin(), table.end()));
        for (std::string line; std::getline(lines, line);) {
            const size_t tab = line.find('\t');
            uint32_t w = 0, h = 0;
            if (tab == line.npos || std::sscanf(line.c_str(), "%ux%u-", &w, &h) != 2 || w == 0 || h == 0 || w > 512 || h > 512) continue;
            const size_t rest = std::min(line.find('\t', tab + 1), line.size());
            const auto svg = art.find(line.substr(tab + 1, rest - tab - 1));
            if (svg == art.end()) continue;
            Item& item = drawing(line.substr(0, tab), w, h);
            item.kind = Item::Kind::Drawing;
            item.file = &svg->second;
            item.name = &svg->first;
            item.width = w * options.scale;
            item.height = h * options.scale;
            std::istringstream parts(line.substr(rest));
            for (std::string part; parts >> part;)
                if (std::array<uint32_t, 4> p; std::sscanf(part.c_str(), "%u,%u,%u,%u", &p[0], &p[1], &p[2], &p[3]) == 4) item.parts.push_back(p);
        }
        stats.drawings = static_cast<uint32_t>(drawings.size());
        stats.outlines = static_cast<uint32_t>(std::count_if(art.begin(), art.end(), [](const auto& f) { return f.first.starts_with("letters/"); }));
    }

    void add_replacements(const std::vector<Replacement>& list) {
        for (const Replacement& r : list) replace.insert_or_assign(r.key, File{.path = r.file});
        for (const auto& [key, file] : replace) {
            Item& item = mods[key];
            item.file = &file;
            item.name = &key;
            item.mod = true;
        }
    }

    void forget(size_t bytes) {
        {
            const std::scoped_lock held(lock);
            waiting -= bytes;
        }
        wake.notify_all();
    }

    bool make_room(size_t bytes, GeBackend& backend) {
        while (stats.resident + bytes > options.budget || resident.size() >= kMaxResident) {
            const auto oldest = std::min_element(resident.begin(), resident.end(),
                                                 [](const Item* a, const Item* b) { return a->used_frame < b->used_frame; });
            if (oldest == resident.end() || (*oldest)->used_frame + kKeep >= frame) return false;
            Item& item = **oldest;
            backend.release_texture(item.handle);
            item.handle = kNoTexture;
            item.state = Item::State::Idle;
            stats.resident -= item.bytes;
            ++stats.evictions;
            forget_track(item);
            resident.erase(oldest);
        }
        return true;
    }
};

HdTextures::HdTextures(std::unique_ptr<Impl> impl) : d_(std::move(impl)) {}
HdTextures::~HdTextures() = default;

void HdTextures::add(const OwnPicture& own) { d_->add_own(own); }

std::unique_ptr<HdTextures> HdTextures::open(const fs::path& pack, std::string_view table, const Options& options,
                                             std::string* error) {
    auto d = std::make_unique<Impl>();
    d->options = options;
    d->pack = pack;
    d->options.scale = std::clamp(options.scale, 1u, 8u);
    if (!options.tracks.empty()) d->open_tracks();
    if (!options.drawings.empty() && options.draw != nullptr) d->open_drawings();
    if (!pack.empty()) {
        std::error_code ec;
        const fs::file_status status = fs::status(pack, ec);
        if (ec || !fs::exists(status)) {
            fail(error, "no such file or folder");
        } else if (!(fs::is_directory(status) ? list_folder(pack, d->files, error) : list_zip(pack, d->files, error))) {
            d->files.clear();
        } else {
            std::erase_if(d->files, [](const auto& f) { return f.first.ends_with(".svg") || f.first.ends_with(".tsv"); });
            if (d->files.empty()) fail(error, "no PNG pictures in it");
        }
    }
    d->stats.pictures = static_cast<uint32_t>(d->files.size());
    if (d->files.empty() && d->art.empty() && options.pictures.empty() && options.replace.empty() && !options.later && !d->has_tracks) return nullptr;
    for (const OwnPicture& own : options.pictures) d->add_own(own);
    d->add_replacements(options.replace);
    std::istringstream lines{std::string(table)};
    for (std::string line; std::getline(lines, line);) {
        std::istringstream words(line);
        std::string key, name;
        if (!(words >> key >> name) || key.starts_with('#')) continue;
        const auto file = d->files.find(name);
        if (file == d->files.end()) continue;
        const auto [it, added] = d->items.try_emplace(key);
        if (!added) continue;
        it->second.file = &file->second;
        it->second.name = &file->first;
    }
    d->stats.named = static_cast<uint32_t>(d->items.size());
    const unsigned threads = options.threads ? options.threads : std::clamp(std::thread::hardware_concurrency() / 2, 1u, 4u);
    for (unsigned i = 0; i < threads; ++i) d->threads.emplace_back([impl = d.get()] { impl->load(); });
    if (d->has_tracks) d->track_thread = std::jthread([impl = d.get()] { impl->run_tracks(); });
    return std::unique_ptr<HdTextures>(new HdTextures(std::move(d)));
}

void HdTextures::expect(std::string course) { d_->expect(course); }
bool HdTextures::expecting() const { return d_->track_pending.load(std::memory_order_acquire) != 0; }

void HdTextures::replace(const std::vector<Replacement>& replacements) {
    // shortcut: each call keeps the old names and items until the game ends; fine for an author's reloads.
    auto& [files, mods] = d_->old.emplace_back();
    files.swap(d_->replace);
    mods.swap(d_->mods);
    d_->add_replacements(replacements);
}

HdTextures::Item* HdTextures::find(const std::string& key, const std::string& palette) {
    const std::string every_size = d_->mods.empty() ? std::string() : palette.substr(0, palette.rfind('-'));
    for (auto* from : {&d_->mods, &d_->tracks, &d_->items}) {
        for (const std::string* name : {&key, &palette, &every_size}) {
            if (name->empty()) continue;
            if (const auto it = from->find(*name); it != from->end()) return &it->second;
        }
    }
    return nullptr;
}

HdTextures::Item* HdTextures::find_drawing(const uint32_t* rgba, uint32_t width, uint32_t height) {
    if (d_->options.later)
        for (const OwnPicture& own : d_->options.later()) d_->add_own(own);
    if (width >= 2 && rgba[0] == kOwnMark) {
        if (const auto it = d_->marked.find(rgba[1]); it != d_->marked.end()) {
            Item& item = *it->second;
            // Of this size: a mark is only two pixels.
            if (std::bit_ceil(item.width / d_->options.scale) == width && std::bit_ceil(item.height / d_->options.scale) == height) return &item;
        }
    }
    const auto sizes = d_->sizes.find(uint64_t{width} << 32 | height);
    if (sizes == d_->sizes.end()) return nullptr;
    for (const auto& [w, h] : sizes->second) {
        const uint32_t* shown = rgba;
        if (w != width) {
            d_->scratch.resize(size_t{w} * h);
            for (uint32_t y = 0; y < h; ++y) std::memcpy(&d_->scratch[size_t{y} * w], rgba + size_t{y} * width, size_t{w} * 4);
            shown = d_->scratch.data();
        }
        const auto it = d_->drawings.find(texture_key(shown, w, h));
        if (it == d_->drawings.end()) continue;
        if (Item& item = it->second; !item.parts.empty() && item.original.empty()) item.original.assign(shown, shown + size_t{w} * h);
        return &it->second;
    }
    return nullptr;
}

void HdTextures::wrote_letter(const WrittenLetter& letter, const uint8_t* bytes) {
    char code[16];
    std::snprintf(code, sizeof code, "/U+%04X.svg", letter.code);
    const auto outline = d_->art.find("letters/" + std::string(letter.font) + code);
    if (outline == d_->art.end() || letter.stride == 0 || letter.stride > 256 || letter.height == 0 || letter.height > 512) return;
    const size_t size = size_t{letter.stride} * letter.height;
    if (std::all_of(bytes, bytes + size, [](uint8_t b) { return b == 0; })) return;
    Impl::Cell& cell = d_->cells[hash_bytes(bytes, size)];
    cell = {letter, &*outline};
    cell.letter.font = {};  // the caller's
    const std::pair shape{letter.stride, letter.height};
    if (std::find(d_->shapes.begin(), d_->shapes.end(), shape) == d_->shapes.end()) d_->shapes.push_back(shape);
}

HdTextures::Item* HdTextures::find_letter(const uint8_t* bytes, uint32_t pitch, uint32_t width, uint32_t height, const uint32_t* colours) {
    std::array<uint8_t, 4096> cell;
    for (const auto& [stride, rows] : d_->shapes) {
        if (stride > pitch || stride * 2 > width || rows > height || size_t{stride} * rows > cell.size()) continue;
        for (uint32_t y = 0; y < rows; ++y) std::memcpy(&cell[size_t{y} * stride], bytes + size_t{y} * pitch, stride);
        const uint64_t hash = hash_bytes(cell.data(), size_t{stride} * rows);
        const auto found = d_->cells.find(hash);
        if (found == d_->cells.end() || found->second.letter.stride != stride || found->second.letter.height != rows) continue;
        const auto& [letter, outline] = found->second;
        const uint64_t drawn[3] = {hash, hash_bytes(reinterpret_cast<const uint8_t*>(colours), 64), uint64_t{width} << 32 | height};
        const auto [it, added] = d_->letters.try_emplace(hash_bytes(reinterpret_cast<const uint8_t*>(drawn), sizeof drawn));
        Item& item = it->second;
        if (added) {
            item.kind = Item::Kind::Letter;
            item.file = &outline->second;
            item.name = &outline->first;
            item.letter = letter;
            std::copy_n(colours, 16, item.colours.begin());
            item.width = stride * 2 * d_->options.scale;
            item.height = rows * d_->options.scale;
            item.share_u = static_cast<float>(stride * 2) / static_cast<float>(width);
            item.share_v = static_cast<float>(rows) / static_cast<float>(height);
        }
        return &item;
    }
    return nullptr;
}

bool HdTextures::opaque(const Item& item) { return item.opaque; }
bool HdTextures::own(const Item& item) { return item.kind == Item::Kind::Own; }
bool HdTextures::mod(const Item& item) { return item.mod; }

TextureHandle HdTextures::use(Item& item, GeBackend& backend) {
    Impl& d = *d_;
    item.used_frame = d.frame;
    const bool track = item.kind == Item::Kind::Track;
    if (track) {
        if (!show_tracks || !backend.takes_bc7()) return kNoTexture;
        if (item.state == Item::State::Resident) return item.handle;
        if (item.state == Item::State::Failed) return kNoTexture;
        if (item.state != Item::State::Ready) {
            const std::shared_ptr<TrackLoad>& load = item.track_load;
            if (!load) {
                item.state = Item::State::Failed;
                return kNoTexture;
            }
            if (!load->done.load(std::memory_order_acquire)) {
                if (item.state != Item::State::Waiting) item.state = Item::State::Waiting, item.asked_frame = d.frame;
                d.request_track(load);
                return kNoTexture;
            }
            if (load->failed.load(std::memory_order_acquire)) {
                std::string error;
                {
                    const std::scoped_lock held(load->lock);
                    error = load->error;
                }
                item.state = Item::State::Failed;
                if (++d.stats.failed <= 20) std::fprintf(stderr, "[hdtex] %s: %s\n", item.name ? item.name->c_str() : "?", error.c_str());
                return kNoTexture;
            }
            {
                const std::scoped_lock held(load->lock);
                item.bytes = load->bytes;
                item.width = load->width;
                item.height = load->height;
            }
            if (item.state != Item::State::Waiting) item.asked_frame = d.frame;
            item.state = Item::State::Ready;
        }
    } else {
        switch (item.state) {
        case Item::State::Resident: return item.handle;
        case Item::State::Idle: {
            item.state = Item::State::Waiting;
            item.asked_frame = d.frame;
            {
                const std::scoped_lock held(d.lock);
                d.wanted.push_back(&item);
            }
            d.wake.notify_one();
            return kNoTexture;
        }
        case Item::State::Ready: break;
        default: return kNoTexture;
        }
    }
    const auto from = std::chrono::steady_clock::now();
    // Expected textures are handed over without the limits of a frame.
    const auto full = [&](size_t more) {
        return !track && d.frame_bytes != 0 && (d.frame_bytes + more > d.options.frame_upload || d.frame_ms > d.options.frame_ms);
    };
    const auto spent = [&] {
        d.frame_ms += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
        d.stats.max_upload_ms = std::max(d.stats.max_upload_ms, d.frame_ms);
    };
    const auto bytes_of = [](const Picture& p) { return p.rgba.size() * 4; };
    const std::vector<BlockLevel>* blocks = track && item.track_load ? &item.track_load->blocks : nullptr;
    // A picture larger than a slice is handed over in rows, over several frames when need be.
    const bool sliced = track ? item.bytes > kSlice : (item.kind != Item::Kind::Pack && bytes_of(item.levels[0]) > kSlice);
    if (item.handle == kNoTexture) {
        if (full(sliced ? 1 : item.bytes)) return kNoTexture;  // next frame
        if (!d.make_room(item.bytes, backend)) return kNoTexture;
        std::array<TextureLevel, 16> levels;
        const size_t count = track ? (blocks ? blocks->size() : 0) : item.levels.size();
        for (size_t i = 0; i < count; ++i)
            levels[i] = track ? TextureLevel{sliced ? nullptr : (*blocks)[i].data.data(), (*blocks)[i].width, (*blocks)[i].height}
                              : TextureLevel{sliced ? nullptr : reinterpret_cast<const uint8_t*>(item.levels[i].rgba.data()), item.levels[i].width, item.levels[i].height};
        TextureUpload upload;
        upload.levels = levels.data();
        upload.level_count = static_cast<uint32_t>(count);
        upload.hd = true;
        upload.bc7 = track;
        upload.drawing = item.kind != Item::Kind::Pack && !track;
        upload.share_u = item.share_u;
        upload.share_v = item.share_v;
        item.handle = backend.upload_texture(upload);
        d.backend = &backend;
        d.frame_bytes += sliced ? 1 : item.bytes;
        item.level = item.row = 0;
        if (item.handle != kNoTexture) d.stats.resident += item.bytes;
    }
    while (sliced && item.handle != kNoTexture && (track ? blocks && item.level < blocks->size() : item.level < item.levels.size())) {
        if (track) {
            const BlockLevel& p = (*blocks)[item.level];
            const size_t block_row = size_t{(p.width + 3) / 4} * 16;
            const uint32_t remaining = p.height - item.row;
            const uint32_t most = static_cast<uint32_t>(std::max<size_t>(kSlice / 2 / block_row, 1)) * 4;
            // Rows go in fours, as blocks are four rows high; a level shorter than one block goes whole.
            const uint32_t rows = remaining < 4 ? remaining : std::min(most, remaining & ~3u);
            const size_t offset = size_t{item.row / 4} * block_row;
            const size_t bytes = size_t{(rows + 3) / 4} * block_row;
            if (full(bytes)) {
                spent();
                return kNoTexture;
            }
            backend.upload_rows(item.handle, item.level, item.row, {p.data.data() + offset, p.width, rows});
            d.frame_bytes += bytes;
            if ((item.row += rows) == p.height) item.row = 0, ++item.level;
            continue;
        }
        const Picture& p = item.levels[item.level];
        const uint32_t rows = std::min(p.height - item.row, std::max<uint32_t>(static_cast<uint32_t>(kSlice / 2 / (size_t{p.width} * 4)), 1));
        const size_t bytes = size_t{rows} * p.width * 4;
        if (full(bytes)) {
            spent();
            return kNoTexture;
        }
        backend.upload_rows(item.handle, item.level, item.row, {reinterpret_cast<const uint8_t*>(&p.rgba[size_t{item.row} * p.width]), p.width, rows});
        d.frame_bytes += bytes;
        if ((item.row += rows) == p.height) item.row = 0, ++item.level;
    }
    spent();
    if (!track) item.levels = {};
    std::erase(d.ready, &item);
    if (!track) d.forget(item.bytes);
    if (item.handle == kNoTexture) {
        item.state = Item::State::Failed;
        ++d.stats.failed;
        return kNoTexture;
    }
    item.state = Item::State::Resident;
    d.stats.max_wait = std::max(d.stats.max_wait, d.frame - item.asked_frame);
    d.stats.peak = std::max(d.stats.peak, d.stats.resident);
    d.resident.push_back(&item);
    ++d.stats.uploads;
    return item.handle;
}

void HdTextures::count(const Item* shown) {
    Stats& s = d_->stats;
    ++s.binds;
    if (shown != nullptr)
        ++(shown->mod ? s.modded
                      : shown->kind == Item::Kind::Pack || shown->kind == Item::Kind::Track ? s.replaced
                      : shown->kind == Item::Kind::Letter                                      ? s.letters
                                                                                               : s.drawn);
}

void HdTextures::next_frame() {
    Impl& d = *d_;
    ++d.frame;
    d.frame_bytes = 0;
    d.frame_ms = 0;
    std::vector<Impl::Done> done;
    {
        const std::scoped_lock held(d.lock);
        done.swap(d.done);
    }
    for (Impl::Done& r : done) {
        Item& item = *r.item;
        if (r.ms > d.stats.max_make_ms) d.stats.max_make_ms = r.ms, d.stats.slowest = *item.name;
        item.opaque = r.opaque;
        if (r.levels.empty()) {
            item.state = Item::State::Failed;  // the game's own texture stays
            if (++d.stats.failed <= 20) std::fprintf(stderr, "[hdtex] %s: %s\n", item.name->c_str(), r.error.c_str());
            continue;
        }
        item.bytes = 0;
        for (const Picture& p : r.levels) item.bytes += p.rgba.size() * 4;
        item.levels = std::move(r.levels);
        item.state = Item::State::Ready;
        d.ready.push_back(&item);
    }
    size_t dropped = 0;
    std::erase_if(d.ready, [&](Item* item) {
        if (item->used_frame + kForget >= d.frame) return false;
        if (item->handle != kNoTexture) {  // partly handed over: it would hold its room for good
            d.backend->release_texture(item->handle);
            item->handle = kNoTexture;
            d.stats.resident -= item->bytes;
        }
        dropped += item->bytes;
        item->levels = {};
        item->state = Item::State::Idle;
        return true;
    });
    if (dropped) d.forget(dropped);
}

void HdTextures::clear(GeBackend& backend) {
    for (Item* item : d_->resident) {
        backend.release_texture(item->handle);
        item->handle = kNoTexture;
        item->state = Item::State::Idle;
        d_->forget_track(*item);
    }
    for (Item* item : d_->ready) {  // partly handed over: again from the start
        if (item->handle != kNoTexture) backend.release_texture(item->handle);
        item->handle = kNoTexture;
    }
    d_->resident.clear();
    d_->stats.resident = 0;
}

HdTextures::Stats HdTextures::stats() const { return d_->stats; }

struct Drawings::Files {
    fs::path zip;
    gt::ge::Files files;
};
Drawings::Drawings(const fs::path& zip) : d_(std::make_unique<Files>()) {
    std::string why;
    d_->zip = zip;
    if (!list_zip(zip, d_->files, &why)) d_->files.clear();
}
Drawings::~Drawings() = default;
std::string Drawings::read(const std::string& name) const {
    const auto at = d_->files.find(name);
    std::vector<uint8_t> bytes;
    std::string why;
    if (at == d_->files.end() || !read_picture(d_->zip, at->second, bytes, &why)) return {};
    return {bytes.begin(), bytes.end()};
}

std::string hd_table() {
    if (const char* path = std::getenv("GT_HD_MAP")) {
        std::ifstream f(path, std::ios::binary);
        std::ostringstream text;
        text << f.rdbuf();
        return text.str();
    }
    return kTable;
}

} // namespace gt::ge
