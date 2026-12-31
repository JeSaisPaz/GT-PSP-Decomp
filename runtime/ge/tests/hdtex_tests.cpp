// HD texture packs (ge/hdtex.hpp): the pack is a file from the player, so damaged and hostile ones must fail
// without harm, and a good one must reach the backend within its memory budget.
#include <zlib.h>

#include <array>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <sstream>
#include <thread>
#include <utility>
#ifndef _WIN32
#include <unistd.h>
#endif

#include "ge/hdtex.hpp"
#include "ge/texture.hpp"

namespace fs = std::filesystem;
using namespace gt::ge;

static int failures = 0;
#define CHECK(x) \
    do { if (!(x)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #x); ++failures; } } while (0)

namespace {

using Bytes = std::vector<uint8_t>;

void le(Bytes& b, uint32_t v, int n) {
    for (int i = 0; i < n; ++i) b.push_back(static_cast<uint8_t>(v >> (8 * i)));
}
void be(Bytes& b, uint32_t v) {
    for (int i = 3; i >= 0; --i) b.push_back(static_cast<uint8_t>(v >> (8 * i)));
}

Bytes deflated(const Bytes& in, int window) {
    Bytes out(compressBound(static_cast<uLong>(in.size())) + 64);
    z_stream z{};
    deflateInit2(&z, 9, Z_DEFLATED, window, 8, Z_DEFAULT_STRATEGY);
    z.next_in = const_cast<Bytef*>(in.data());
    z.avail_in = static_cast<uInt>(in.size());
    z.next_out = out.data();
    z.avail_out = static_cast<uInt>(out.size());
    deflate(&z, Z_FINISH);
    out.resize(z.total_out);
    deflateEnd(&z);
    return out;
}

void chunk(Bytes& png, const char* tag, const Bytes& data) {
    be(png, static_cast<uint32_t>(data.size()));
    png.insert(png.end(), tag, tag + 4);
    png.insert(png.end(), data.begin(), data.end());
    be(png, 0);  // the reader leaves the checksum to zlib's
}

Bytes png(uint32_t w, uint32_t h, uint8_t depth, uint8_t type, const Bytes& raw, const Bytes& palette = {}, const Bytes& alpha = {}) {
    Bytes out = {0x89, 'P', 'N', 'G', 13, 10, 26, 10}, head;
    be(head, w);
    be(head, h);
    head.insert(head.end(), {depth, type, 0, 0, 0});
    chunk(out, "IHDR", head);
    if (!palette.empty()) chunk(out, "PLTE", palette);
    if (!alpha.empty()) chunk(out, "tRNS", alpha);
    chunk(out, "IDAT", deflated(raw, 15));
    chunk(out, "IEND", {});
    return out;
}

struct Entry {
    std::string name;
    Bytes data;
    bool packed = false;
    uint32_t declared = 0;  // the size the zip claims, when not the true one
};

void write_zip(const fs::path& path, const std::vector<Entry>& entries) {
    Bytes zip, dir;
    for (const Entry& e : entries) {
        const Bytes body = e.packed ? deflated(e.data, -15) : e.data;
        const uint32_t crc = static_cast<uint32_t>(crc32(0, e.data.data(), static_cast<uInt>(e.data.size())));
        const uint32_t size = e.declared ? e.declared : static_cast<uint32_t>(e.data.size());
        const uint32_t at = static_cast<uint32_t>(zip.size());
        le(zip, 0x04034B50, 4);
        le(zip, 20, 2), le(zip, 0, 2), le(zip, e.packed ? 8 : 0, 2), le(zip, 0, 4), le(zip, crc, 4);
        le(zip, static_cast<uint32_t>(body.size()), 4), le(zip, size, 4), le(zip, static_cast<uint32_t>(e.name.size()), 2), le(zip, 0, 2);
        zip.insert(zip.end(), e.name.begin(), e.name.end());
        zip.insert(zip.end(), body.begin(), body.end());
        le(dir, 0x02014B50, 4);
        le(dir, 20, 2), le(dir, 20, 2), le(dir, 0, 2), le(dir, e.packed ? 8 : 0, 2), le(dir, 0, 4), le(dir, crc, 4);
        le(dir, static_cast<uint32_t>(body.size()), 4), le(dir, size, 4), le(dir, static_cast<uint32_t>(e.name.size()), 2);
        le(dir, 0, 2), le(dir, 0, 2), le(dir, 0, 2), le(dir, 0, 2), le(dir, 0, 4), le(dir, at, 4);
        dir.insert(dir.end(), e.name.begin(), e.name.end());
    }
    const uint32_t at = static_cast<uint32_t>(zip.size());
    zip.insert(zip.end(), dir.begin(), dir.end());
    le(zip, 0x06054B50, 4);
    le(zip, 0, 4), le(zip, static_cast<uint32_t>(entries.size()), 2), le(zip, static_cast<uint32_t>(entries.size()), 2);
    le(zip, static_cast<uint32_t>(dir.size()), 4), le(zip, at, 4), le(zip, 0, 2);
    std::ofstream(path, std::ios::binary).write(reinterpret_cast<const char*>(zip.data()), static_cast<std::streamsize>(zip.size()));
}

struct Backend : GeBackend {
    std::map<TextureHandle, std::vector<std::pair<uint32_t, uint32_t>>> live;  // the sizes of the levels
    std::vector<uint8_t> last;  // the first level of the last upload
    TextureUpload shape;        // the last upload, without its levels
    std::vector<uint32_t> rows;  // of a picture handed over in parts: per level, how many came
    TextureHandle next = 1;
    void begin_frame(uint32_t, uint32_t, PixelFormat) override {}
    void end_frame() override {}
    void set_state(const GeState&) override {}
    void draw(Primitive, const Vertex*, uint32_t) override {}
    void clear(const ClearDesc&) override {}
    bool originals = false;  // a TextureCache also uploads the game's own
    TextureHandle upload_texture(const TextureUpload& up) override {
        if (!up.hd && originals) return live[next], next++;
        CHECK(up.hd);
        for (uint32_t i = 0; i < up.level_count; ++i) live[next].push_back({up.levels[i].width, up.levels[i].height});
        shape = up;
        shape.levels = nullptr;
        rows.assign(up.level_count, 0);
        if (up.levels[0].rgba8 != nullptr) last.assign(up.levels[0].rgba8, up.levels[0].rgba8 + size_t{up.levels[0].width} * up.levels[0].height * 4);
        return next++;
    }
    void upload_rows(TextureHandle h, uint32_t level, uint32_t first_row, const TextureLevel& part) override {
        CHECK(live.count(h) == 1 && rows[level] == first_row && part.width == live[h][level].first);
        CHECK(part.rgba8[0] == 7 && part.rgba8[size_t{part.width} * part.height * 4 - 1] == 7);
        rows[level] += part.height;
    }
    void release_texture(TextureHandle h) override { CHECK(live.erase(h) == 1); }
};

// A frame at a time, as the game would, until the picture arrives or has failed.
TextureHandle wait_for(HdTextures& hd, HdTextures::Item& item, Backend& backend) {
    for (int i = 0; i < 2000; ++i) {
        if (const TextureHandle h = hd.use(item, backend); h != kNoTexture) return h;
        if (hd.stats().failed != 0) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
        hd.next_frame();
    }
    return kNoTexture;
}

// Stands in for rust/hdart: every byte is the number the file starts with; "broken" cannot be drawn.
uint8_t drawn_byte = 0;
std::string drawn_svg;
bool fake_draw(const uint8_t* svg, size_t n, uint32_t, uint32_t, uint8_t* out, size_t out_len) {
    drawn_svg.assign(reinterpret_cast<const char*>(svg), n);
    if (drawn_svg.starts_with("broken")) return false;
    std::memset(out, drawn_byte ? drawn_byte : std::atoi(drawn_svg.c_str()), out_len);
    return true;
}
Bytes text(std::string_view s) { return {s.begin(), s.end()}; }

Bytes solid(uint32_t w, uint32_t h, uint8_t r, uint8_t a) {
    Bytes raw;
    for (uint32_t y = 0; y < h; ++y) {
        raw.push_back(0);
        for (uint32_t x = 0; x < w; ++x) raw.insert(raw.end(), {r, 0, 0, a});
    }
    return png(w, h, 8, 6, raw);
}

// A hand-made HD tracks store: GTHT v1 files with BC7 blocks filled by a byte that names the size (10 + level).
std::string hex32(uint32_t n) {
    char b[40];
    std::snprintf(b, sizeof b, "%032x", n);
    return b;
}
Bytes gtt_bytes(uint32_t w, uint32_t h) {
    std::vector<std::pair<uint32_t, uint32_t>> dims;
    for (uint32_t a = w, b = h;;) {
        dims.push_back({a, b});
        if (a == 1 && b == 1) break;
        a = std::max(a / 2, 1u);
        b = std::max(b / 2, 1u);
    }
    Bytes blocks;
    for (size_t i = 0; i < dims.size(); ++i) {
        const size_t n = size_t{(dims[i].first + 3) / 4} * ((dims[i].second + 3) / 4) * 16;
        blocks.insert(blocks.end(), n, static_cast<uint8_t>(10 + i));
    }
    Bytes out = {'G', 'T', 'H', 'T'};
    le(out, 1, 4);
    le(out, w, 4);
    le(out, h, 4);
    le(out, static_cast<uint32_t>(dims.size()), 4);
    le(out, static_cast<uint32_t>(crc32(0, blocks.data(), static_cast<uInt>(blocks.size()))), 4);
    out.insert(out.end(), blocks.begin(), blocks.end());
    return out;
}
size_t gtt_bytes_of(uint32_t w, uint32_t h) {
    size_t n = 0;
    for (uint32_t a = w, b = h;;) {
        n += size_t{(a + 3) / 4} * ((b + 3) / 4) * 16;
        if (a == 1 && b == 1) break;
        a = std::max(a / 2, 1u);
        b = std::max(b / 2, 1u);
    }
    return n;
}
struct TrackStore {
    struct Line { std::string key, hex, files; };
    fs::path dir;
    std::vector<Line> lines;
    uint32_t serial = 1;
    explicit TrackStore(fs::path d) : dir(std::move(d)) { fs::create_directories(dir / "t"); }
    std::string put(const std::string& key, const std::string& files, const Bytes& file) {
        const std::string hex = hex32(serial++);
        std::ofstream(dir / "t" / (hex + ".gtt"), std::ios::binary)
            .write(reinterpret_cast<const char*>(file.data()), static_cast<std::streamsize>(file.size()));
        lines.push_back({key, hex, files});
        return hex;
    }
    void missing(const std::string& key, const std::string& files) { lines.push_back({key, hex32(serial++), files}); }
    void write_index() {
        std::string text = "1\t" + std::to_string(lines.size()) + "\n";
        for (const Line& l : lines) text += l.key + "\t" + l.hex + "\t" + l.files + "\n";
        std::ofstream(dir / "index.tsv", std::ios::binary).write(text.data(), static_cast<std::streamsize>(text.size()));
    }
};
bool settle_expect(HdTextures& hd) {
    for (int i = 0; i < 5000 && hd.expecting(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        hd.next_frame();
    }
    return !hd.expecting();
}
struct TrackBackend : GeBackend {
    struct Up {
        bool hd = false, drawing = false, bc7 = false;
        std::vector<std::pair<uint32_t, uint32_t>> sizes;
        std::vector<uint8_t> first;
    };
    std::map<TextureHandle, Up> ups;
    std::map<TextureHandle, std::vector<uint32_t>> rows;  // pixel rows handed over per level
    TextureHandle next = 1;
    bool originals = false, bc7_ok = true, bad_rows = false, markers_ok = true;
    uint32_t slices = 0;
    bool takes_bc7() const override { return bc7_ok; }
    void begin_frame(uint32_t, uint32_t, PixelFormat) override {}
    void end_frame() override {}
    void set_state(const GeState&) override {}
    void draw(Primitive, const Vertex*, uint32_t) override {}
    void clear(const ClearDesc&) override {}
    TextureHandle upload_texture(const TextureUpload& up) override {
        const TextureHandle h = next++;
        Up u;
        u.hd = up.hd;
        u.drawing = up.drawing;
        u.bc7 = up.bc7;
        if (up.levels != nullptr) {
            for (uint32_t i = 0; i < up.level_count; ++i) u.sizes.push_back({up.levels[i].width, up.levels[i].height});
            if (up.level_count != 0 && up.levels[0].rgba8 != nullptr) {
                if (up.bc7) {
                    u.first.assign(up.levels[0].rgba8, up.levels[0].rgba8 + 16);
                } else {
                    const size_t n = std::min<size_t>(16, size_t{up.levels[0].width} * up.levels[0].height * 4);
                    u.first.assign(up.levels[0].rgba8, up.levels[0].rgba8 + n);
                }
            }
        }
        ups[h] = std::move(u);
        rows[h].assign(up.level_count, 0);
        return h;
    }
    void upload_rows(TextureHandle h, uint32_t level, uint32_t first_row, const TextureLevel& part) override {
        const auto it = ups.find(h);
        if (it == ups.end() || level >= rows[h].size()) {
            bad_rows = true;
            return;
        }
        const Up& u = it->second;
        if (first_row != rows[h][level] || part.width != u.sizes[level].first || first_row + part.height > u.sizes[level].second)
            bad_rows = true;
        if (u.bc7) {
            if (first_row % 4 != 0) bad_rows = true;
            if (part.height >= 4 && part.height % 4 != 0) bad_rows = true;
            if (part.rgba8 == nullptr || part.rgba8[0] != static_cast<uint8_t>(10 + level)) markers_ok = false;
        }
        rows[h][level] += part.height;
        ++slices;
    }
    void release_texture(TextureHandle h) override {
        ups.erase(h);
        rows.erase(h);
    }
};
void act_on_stderr(const std::function<void()>& run, std::string& logger) {
#ifndef _WIN32
    int fds[2];
    if (pipe(fds) != 0) {
        run();
        return;
    }
    std::fflush(stderr);
    const int saved = ::dup(2);
    ::dup2(fds[1], 2);
    ::close(fds[1]);
    run();
    std::fflush(stderr);
    ::dup2(saved, 2);
    ::close(saved);
    char buf[512];
    for (ssize_t n; (n = ::read(fds[0], buf, sizeof buf)) > 0;) logger.append(buf, static_cast<size_t>(n));
    ::close(fds[0]);
#else
    run();
    (void)logger;
#endif
}
int lines_with(const std::string& text, const std::string& part) {
    std::istringstream lines(text);
    int n = 0;
    for (std::string line; std::getline(lines, line);)
        if (line.find(part) != std::string::npos) ++n;
    return n;
}

} // namespace

int main() {
    const fs::path dir = fs::temp_directory_path() / "gt_hdtex_tests";
    fs::remove_all(dir);
    fs::create_directories(dir);
    Picture p;
    std::string why;

    {  // what a dump writes reads back, and names the same texture
        const uint32_t pixels[4] = {0x00112233u, 0x80445566u, 0xFF778899u, 0x01ABCDEFu};
        CHECK(write_png(dir / "a.png", pixels, 2, 2));
        std::ifstream f(dir / "a.png", std::ios::binary);
        const Bytes file{std::istreambuf_iterator<char>(f), {}};
        CHECK(decode_png(file, p, &why));
        CHECK(p.width == 2 && p.height == 2 && std::memcmp(p.rgba.data(), pixels, sizeof pixels) == 0);
        CHECK(texture_key(pixels, 2, 2) != texture_key(pixels, 4, 1));
    }
    {  // palette with transparency (most of the pack), 4 bits, every filter type
        const Bytes raw = {1, 0x01, 0x0F, 2, 0x00, 0x00, 3, 0x00, 0x00, 4, 0x00, 0x00};
        CHECK(decode_png(png(4, 4, 4, 3, raw, {10, 20, 30, 40, 50, 60}, {0}), p, &why) == false);  // index 2 and up: none
        const Bytes good = {0, 0x01, 0x10, 0, 0x11, 0x00, 1, 0x10, 0x00, 2, 0x00, 0x00};
        CHECK(decode_png(png(4, 4, 4, 3, good, {10, 20, 30, 40, 50, 60}, {0}), p, &why));
        CHECK(p.rgba.size() == 16 && p.rgba[0] == 0x001E140Au && p.rgba[1] == 0xFF3C3228u);  // alpha 0 keeps its colour
        CHECK(p.rgba[8] == 0xFF3C3228u && p.rgba[12] == p.rgba[8]);                          // Sub and Up
    }
    {  // broken and hostile PNG
        const Bytes good = solid(2, 2, 9, 255);
        CHECK(decode_png(good, p, &why));
        for (size_t n = 0; n < good.size(); ++n) CHECK(!decode_png(std::span(good).first(n), p, &why));  // cut off anywhere
        Bytes bad = good;
        bad[41] ^= 0xFF;  // in the packed data
        CHECK(!decode_png(bad, p, &why));
        CHECK(!decode_png(png(1u << 30, 1u << 30, 8, 6, Bytes(16)), p, &why));  // refused before anything is allocated
        CHECK(!decode_png(png(3, 4, 8, 6, Bytes(52)), p, &why));                 // not a power of two
        CHECK(!decode_png(png(2, 2, 8, 6, Bytes(1u << 24)), p, &why));           // more data than the picture: a bomb
        CHECK(!decode_png(png(2, 2, 8, 6, Bytes(5)), p, &why));                  // less
        Bytes long_chunk = good;
        long_chunk[8] = 0xFF;  // the header's length
        CHECK(!decode_png(long_chunk, p, &why));
    }
    {  // missing file, not a zip, cut off zip
        CHECK(!HdTextures::open(dir / "none.zip", "", {}, &why));
        std::ofstream(dir / "junk.zip") << "not a zip file at all, only some text";
        CHECK(!HdTextures::open(dir / "junk.zip", "", {}, &why));
        write_zip(dir / "cut.zip", {{"x.png", solid(2, 2, 1, 1)}});
        fs::resize_file(dir / "cut.zip", fs::file_size(dir / "cut.zip") - 30);
        CHECK(!HdTextures::open(dir / "cut.zip", "", {}, &why));
    }
    {  // names that leave the pack are not taken; a zip bomb does not grow past what it claims
        write_zip(dir / "evil.zip", {{"../up.png", solid(2, 2, 1, 1)},
                                     {"/abs.png", solid(2, 2, 1, 1)},
                                     {"a/../../b.png", solid(2, 2, 1, 1)},
                                     {"c:\\d.png", solid(2, 2, 1, 1)},
                                     {"huge.png", Bytes(100), false, 0xFFFFFFF0u},
                                     {"bomb.png", Bytes(8u << 20), true, 100},
                                     {"done/fine.png", solid(2, 2, 7, 255), true}});
        Backend backend;
        auto hd = HdTextures::open(dir / "evil.zip", "k1 up\nk2 abs\nk3 b\nk4 d\nk5 huge\nk6 bomb\nk7 fine\n", {}, &why);
        CHECK(hd != nullptr);
        for (const char* key : {"k1", "k2", "k3", "k4", "k5"}) CHECK(hd->find(key) == nullptr);
        CHECK(wait_for(*hd, *hd->find("k6"), backend) == kNoTexture);
        CHECK(hd->stats().failed == 1 && backend.live.empty());
    }
    {  // a good pack as a folder: levels down to 1x1, and the budget holds
        fs::create_directories(dir / "pack/done");
        std::string table = "# comment\n";
        for (int i = 0; i < 3; ++i) {
            const Bytes file = solid(8, 4, static_cast<uint8_t>(i + 1), 0);
            const std::string name = "t" + std::to_string(i);
            std::ofstream(dir / "pack/done" / (name + ".png"), std::ios::binary)
                .write(reinterpret_cast<const char*>(file.data()), static_cast<std::streamsize>(file.size()));
            table += "key" + std::to_string(i) + " " + name + "\n";
        }
        table += "gone missing_picture\n";
        Backend backend;
        HdTextures::Options options;
        options.budget = 400;  // two of the 172 byte chains
        auto hd = HdTextures::open(dir / "pack", table, options, &why);
        CHECK(hd != nullptr && hd->find("gone") == nullptr && hd->stats().named == 3);
        const TextureHandle first = wait_for(*hd, *hd->find("key0"), backend);
        CHECK(first != kNoTexture);
        CHECK((backend.live[first] == std::vector<std::pair<uint32_t, uint32_t>>{{8, 4}, {4, 2}, {2, 1}, {1, 1}}));
        CHECK(backend.last[0] == 1 && backend.last[3] == 0);  // alpha 0 does not take the colour away
        CHECK(wait_for(*hd, *hd->find("key1"), backend) != kNoTexture);
        for (int i = 0; i < 20; ++i) hd->next_frame();  // the first two are no longer drawn
        CHECK(wait_for(*hd, *hd->find("key2"), backend) != kNoTexture);
        CHECK(hd->stats().evictions == 1 && hd->stats().peak <= 400 && backend.live.size() == 2 && !backend.live.count(first));
        hd->clear(backend);
        CHECK(backend.live.empty());
    }
    HdTextures::Options art;
    art.drawings = dir / "hdart.zip";
    art.draw = fake_draw;
    art.scale = 3;
    art.threads = 1;
    // A 3x2 picture; the game keeps it in a texture of 4x2, where the last column is what lay behind it in memory.
    const uint32_t picture[6] = {0xFF000001u, 0xFF000002u, 0xFF000003u, 0xFF000004u, 0xFF000005u, 0xFF000006u};
    const auto padded = [&](uint32_t behind) {
        return std::array<uint32_t, 8>{picture[0], picture[1], picture[2], behind, picture[3], picture[4], picture[5], behind};
    };
    {  // our drawings: known by what they show, drawn at the size of the screen, covering their part of the texture
        const std::string key = texture_key(picture, 3, 2), big = texture_key(std::vector<uint32_t>(512 * 256, 9).data(), 512, 256);
        write_zip(art.drawings, {{"table.tsv", text("# comment\n" + key + "\tui/a.svg\n" + big + "\tui/big.svg\n5x5-00\tui/gone.svg\n6x5-00\tui/bad.svg\n"), true},
                                 {"ui/a.svg", text("200"), true}, {"ui/big.svg", text("7")}, {"ui/bad.svg", text("broken")}});
        Backend backend;
        why.clear();
        auto hd = HdTextures::open({}, "", art, &why);
        CHECK(hd != nullptr && why.empty() && hd->stats().drawings == 3);
        HdTextures::Item* item = hd->find_drawing(padded(1).data(), 4, 2);
        CHECK(item != nullptr && item == hd->find_drawing(padded(0xABCDEFu).data(), 4, 2));
        auto other = padded(1);
        other[0] ^= 0x100;  // another palette: another picture
        CHECK(hd->find_drawing(other.data(), 4, 2) == nullptr && hd->find_drawing(padded(1).data(), 2, 4) == nullptr);
        const TextureHandle h = wait_for(*hd, *item, backend);
        CHECK(h != kNoTexture && backend.shape.drawing && backend.shape.share_u == 0.75f && backend.shape.share_v == 1.0f);
        CHECK((backend.live[h] == std::vector<std::pair<uint32_t, uint32_t>>{{9, 6}, {4, 3}, {2, 1}, {1, 1}}));
        CHECK(backend.last[0] == 200 && !HdTextures::opaque(*item));

        // A large one goes over in parts, no more in a frame than allowed, and is not drawn before the last.
        art.scale = 8;
        art.frame_upload = size_t{8} << 20;
        art.frame_ms = 1e9;
        hd = HdTextures::open({}, "", art, &why);
        item = hd->find_drawing(std::vector<uint32_t>(512 * 256, 9).data(), 512, 256);
        CHECK(item != nullptr);
        int frames = 0;
        size_t before = 0;
        while (item != nullptr && hd->use(*item, backend) == kNoTexture && frames < 5000) {
            size_t bytes = 0;
            const auto& sizes = backend.live.rbegin()->second;
            for (size_t i = 0; i < backend.rows.size() && i < sizes.size(); ++i) bytes += size_t{backend.rows[i]} * sizes[i].first * 4;
            if (sizes[0].first == 4096) CHECK(bytes - before <= art.frame_upload);
            before = sizes[0].first == 4096 ? bytes : 0;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            hd->next_frame();
            ++frames;
        }
        CHECK(frames >= 5 && frames < 5000 && backend.rows[0] == 2048 && backend.rows.back() == 1);
        std::printf("a 4096x2048 drawing took %d frames\n", frames);
        hd->clear(backend);
    }
    {  // large ones that are no longer drawn halfway over are given up, and loading goes on
        std::string table;
        std::vector<std::vector<uint32_t>> game;
        for (uint32_t i = 0; i < 6; ++i) {  // together more than may wait at once
            game.emplace_back(512 * 256, 20 + i);
            table += texture_key(game.back().data(), 512, 256) + "\tbig.svg\n";
        }
        write_zip(art.drawings, {{"table.tsv", text(table)}, {"big.svg", text("7")}});
        art.scale = 8;
        Backend backend;
        auto hd = HdTextures::open({}, "", art, &why);
        CHECK(hd != nullptr && hd->stats().drawings == 6);
        for (size_t i = 0; i + 1 < game.size(); ++i) {
            HdTextures::Item* item = hd->find_drawing(game[i].data(), 512, 256);
            CHECK(item != nullptr);
            const TextureHandle begun = backend.next;
            for (int frame = 0; frame < 2000 && backend.next == begun; ++frame) {
                CHECK(hd->use(*item, backend) == kNoTexture);
                if (backend.next != begun) break;
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
                hd->next_frame();
            }
            CHECK(backend.next == begun + 1);  // begun, far from finished
            for (int frame = 0; frame < 70; ++frame) hd->next_frame();
            CHECK(backend.live.empty() && hd->stats().resident == 0 && hd->stats().uploads == 0);
        }
        HdTextures::Item* last = hd->find_drawing(game.back().data(), 512, 256);
        CHECK(wait_for(*hd, *last, backend) != kNoTexture);
        // One that was given up is loaded again when it is drawn again.
        CHECK(wait_for(*hd, *hd->find_drawing(game[0].data(), 512, 256), backend) != kNoTexture);
        hd->clear(backend);
    }
    {  // a picture of several symbols: a part is drawn, the rest stays the game's
        const uint32_t four[4] = {0xFF0000FFu, 0xFF0000FFu, 0xFF00FF00u, 0x0000FF00u};
        write_zip(art.drawings, {{"table.tsv", text(texture_key(four, 4, 1) + "\ta.svg\t0,0,1,1 9,9\n")}, {"a.svg", text("200")}});
        art.scale = 2;
        auto hd = HdTextures::open({}, "", art, &why);
        CHECK(hd != nullptr && hd->stats().drawings == 1);
        Backend backend;
        HdTextures::Item* item = hd->find_drawing(four, 4, 1);
        CHECK(item != nullptr && wait_for(*hd, *item, backend) != kNoTexture);
        const uint8_t* p = backend.last.data();
        CHECK(p[0] == 200 && p[4] == 200);                                         // drawn
        CHECK(p[8] == 255 && p[9] == 0 && p[11] == 255);                           // the red one beside it
        CHECK(p[12] == 191 && p[13] == 64 && p[15] == 255);                        // on its way to green
        CHECK(p[24] == 0 && p[25] == 64 && p[27] == 64 && p[28] + p[29] + p[31] == 0);  // colour times alpha, and clear
    }
    {  // letters: known by the bytes the font code wrote, in the colours of the palette they are drawn with
        write_zip(art.drawings, {{"table.tsv", {}}, {"letters/ltn0/U+0041.svg", text("<svg viewBox=\"64 -128 128 192\"><path d=\"M0 0\"/></svg>")}});
        art.scale = 2;
        auto hd = HdTextures::open({}, "", art, &why);
        CHECK(hd != nullptr && hd->stats().outlines == 1);
        Backend backend;
        Bytes cell(4 * 6, 0x12);
        const WrittenLetter letter{4, 6, "ltn0", 0x41, 3, 1, 2, 3};
        uint32_t colours[16];
        for (uint32_t i = 0; i < 16; ++i) colours[i] = i * 17 << 24 | 0x0000FFu;  // red, clear to solid
        hd->wrote_letter(letter, cell.data());
        HdTextures::Item* item = hd->find_letter(cell.data(), 4, 8, 8, colours);
        CHECK(item != nullptr && item == hd->find_letter(cell.data(), 4, 8, 8, colours));
        CHECK(hd->find_letter(cell.data(), 4, 4, 8, colours) == nullptr);  // no room for it
        Bytes wide(8 * 8, 0xEE);  // copied elsewhere, into a wider buffer with something else beside it
        for (size_t y = 0; y < 6; ++y) std::memcpy(&wide[y * 8], &cell[y * 4], 4);
        CHECK(hd->find_letter(wide.data(), 8, 8, 8, colours) == item);
        drawn_byte = 100;
        const TextureHandle h = wait_for(*hd, *item, backend);
        CHECK(h != kNoTexture && backend.live[h][0] == std::pair(16u, 12u) && backend.shape.share_u == 1.0f && backend.shape.share_v == 0.75f);
        CHECK(backend.last[0] == 100 && backend.last[1] == 0 && backend.last[3] == 100);  // colour times alpha
        // The pen is where the bitmap's corner is less the outline's own: 3 - 64/64, 1 + 128/64.
        CHECK(drawn_svg.find("translate(2.0000 3.0000)") != std::string::npos && drawn_svg.find("<path d=\"M0 0\"/>") != std::string::npos);
        uint32_t blue[16];
        for (uint32_t i = 0; i < 16; ++i) blue[i] = i * 17 << 24 | 0xFF0000u;
        CHECK(hd->find_letter(cell.data(), 4, 8, 8, blue) != item);
        cell[5] = 0;  // the game wrote something else there
        CHECK(hd->find_letter(cell.data(), 4, 8, 8, colours) == nullptr);
        cell[5] = 0x12;
        Bytes other(4 * 6, 0x21), empty(4 * 6, 0);
        hd->wrote_letter({4, 6, "ltn0", 0x42, 3, 1, 2, 3}, other.data());  // a letter without an outline
        hd->wrote_letter({4, 6, "ltn0", 0x41, 3, 1, 2, 3}, empty.data());
        CHECK(hd->find_letter(other.data(), 4, 8, 8, colours) == nullptr && hd->find_letter(empty.data(), 4, 8, 8, colours) == nullptr);
        // A font of the same name with a letter of another size keeps its own.
        hd->wrote_letter({4, 6, "ltn0", 0x41, 3, 1, 3, 3}, other.data());
        item = hd->find_letter(other.data(), 4, 8, 8, colours);
        CHECK(item != nullptr && wait_for(*hd, *item, backend) == kNoTexture && hd->stats().failed == 1);
        drawn_byte = 0;
    }
    {  // what a bind returns: our drawing, else the pack's picture, else the game's
        std::vector<uint8_t> ram(0x10000);
        gt::GuestView view{};
        view.ram = ram.data();
        view.ram_size = static_cast<uint32_t>(ram.size());
        const auto pixels = padded(5);
        std::memcpy(ram.data() + 0x1000, pixels.data(), sizeof pixels);
        write_zip(art.drawings, {{"table.tsv", text(texture_key(picture, 3, 2) + "\ta.svg\n")}, {"a.svg", text("200")}});
        write_zip(dir / "pack.zip", {{"mine.png", solid(8, 4, 3, 255)}});
        CommandWords cmd{};
        cmd[0xA0] = 0x001000u;  // ram at 0x08000000
        cmd[0xA8] = 0x080004u;
        cmd[0xB8] = 0x000102u;
        cmd[0xC3] = 3;
        cmd[0xC9] = 0x100;  // alpha counts
        const std::string table = texture_key(pixels.data(), 4, 2) + " mine\n";
        auto hd = HdTextures::open(dir / "pack.zip", table, art, &why);
        CHECK(hd != nullptr && hd->stats().named == 1);
        struct Any final : GeBackend {  // tells the three apart
            std::map<TextureHandle, char> kinds;
            void begin_frame(uint32_t, uint32_t, PixelFormat) override {}
            void end_frame() override {}
            void set_state(const GeState&) override {}
            void draw(Primitive, const Vertex*, uint32_t) override {}
            void clear(const ClearDesc&) override {}
            TextureHandle upload_texture(const TextureUpload& up) override {
                kinds[static_cast<TextureHandle>(kinds.size() + 1)] = up.drawing ? 'd' : up.hd ? 'p' : 'g';
                return static_cast<TextureHandle>(kinds.size());
            }
            void release_texture(TextureHandle) override {}
        } backend;
        TextureCache cache(view);
        const auto settled = [&] {
            char kind = 0;
            for (int i = 0; i < 100; ++i) {
                kind = backend.kinds[cache.bind(cmd, backend)];
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                cache.next_frame();
            }
            return kind;
        };
        CHECK(backend.kinds[cache.bind(cmd, backend)] == 'g');
        cache.set_hd(hd.get());
        cache.clear(backend);
        CHECK(backend.kinds[cache.bind(cmd, backend)] == 'g');  // the game's own until ours is ready
        CHECK(settled() == 'd');
        cmd[0xC9] = 0;  // the draw ignores alpha, and the drawing is not solid
        CHECK(settled() == 'p');
        cmd[0xC9] = 0x100;
        hd->show_drawings = false;
        CHECK(settled() == 'p');
        hd->show_drawings = true;
        CHECK(settled() == 'd');
        ram[0x1000] ^= 1;  // a mod's picture: neither knows it
        cache.next_frame();
        CHECK(settled() == 'g');
    }
    {  // mods' pictures for the game's: before our drawing and the pack's, the later mod's of two
        std::vector<uint8_t> ram(0x10000);
        gt::GuestView view{};
        view.ram = ram.data();
        view.ram_size = static_cast<uint32_t>(ram.size());
        const auto pixels = padded(5);
        std::memcpy(ram.data() + 0x1000, pixels.data(), sizeof pixels);
        const auto put = [&](const char* name, uint8_t red) {
            const Bytes file = solid(8, 4, red, 255);
            std::ofstream(dir / name, std::ios::binary).write(reinterpret_cast<const char*>(file.data()), static_cast<std::streamsize>(file.size()));
            return dir / name;
        };
        write_zip(art.drawings, {{"table.tsv", text(texture_key(picture, 3, 2) + "\ta.svg\n")}, {"a.svg", text("200")}});
        write_zip(dir / "pack.zip", {{"mine.png", solid(8, 4, 3, 255)}});
        const std::string key = texture_key(pixels.data(), 4, 2);
        CommandWords cmd{};
        cmd[0xA0] = 0x001000u;
        cmd[0xA8] = 0x080004u;
        cmd[0xB8] = 0x000102u;
        cmd[0xC3] = 3;
        cmd[0xC9] = 0x100;
        art.replace = {{key, put("first.png", 10)}, {key, put("second.png", 20)}};
        auto hd = HdTextures::open(dir / "pack.zip", key + " mine\n", art, &why);
        art.replace.clear();
        Backend backend;
        backend.originals = true;
        TextureCache cache(view);
        cache.set_hd(hd.get());
        hd->show_drawings = false;  // HD textures off changes nothing for a mod's
        for (int i = 0; i < 200 && hd->stats().modded == 0; ++i) {
            cache.bind(cmd, backend);
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            cache.next_frame();
        }
        CHECK(hd->stats().modded != 0 && backend.last[0] == 20 && !backend.shape.drawing);
        CHECK(HdTextures::mod(*hd->find(key)) && hd->find("none") == nullptr);
        // A palette's name, also before the pack's picture of the texture itself.
        art.replace = {{"p-0123456789abcdef-000003-4x2", dir / "first.png"}};
        hd = HdTextures::open(dir / "pack.zip", key + " mine\n", art, &why);
        art.replace.clear();
        CHECK(HdTextures::mod(*hd->find(key, "p-0123456789abcdef-000003-4x2")) && !HdTextures::mod(*hd->find(key)));
        // Read again: without the size, one file for every size of the palette; the old one is gone.
        hd->replace({{"p-0123456789abcdef-000003", dir / "first.png"}});
        for (const char* sized : {"p-0123456789abcdef-000003-4x2", "p-0123456789abcdef-000003-2x1"})
            CHECK(HdTextures::mod(*hd->find("other", sized)));
        CHECK(hd->find("other", "p-fedcba9876543210-000003-4x2") == nullptr);
        hd->replace({});
        CHECK(hd->find("other", "p-0123456789abcdef-000003-4x2") == nullptr && !HdTextures::mod(*hd->find(key)));
        hd->clear(backend);
    }
    {  // an own picture known by its mark, added while the game runs and read when it is first shown
        const Bytes file = solid(64, 32, 42, 255);
        std::ofstream(dir / "own.png", std::ios::binary).write(reinterpret_cast<const char*>(file.data()), static_cast<std::streamsize>(file.size()));
        HdTextures::Options options;
        std::vector<OwnPicture> made;
        options.later = [&] { return std::exchange(made, {}); };
        options.scale = 1;
        auto hd = HdTextures::open({}, "", options, &why);
        CHECK(hd != nullptr);
        std::vector<uint32_t> texture(16 * 8, 0);
        texture[0] = kOwnMark;
        texture[1] = 7;
        CHECK(hd->find_drawing(texture.data(), 16, 8) == nullptr);
        made.push_back({{}, 16, 8, nullptr, false, dir / "own.png", 7});
        HdTextures::Item* item = hd->find_drawing(texture.data(), 16, 8);
        CHECK(item != nullptr && HdTextures::own(*item) && hd->find_drawing(texture.data(), 8, 16) == nullptr);
        texture[1] = 8;
        CHECK(hd->find_drawing(texture.data(), 16, 8) == nullptr);
        Backend backend;
        const TextureHandle h = wait_for(*hd, *item, backend);
        // No larger than the box it is shown in.
        CHECK(h != kNoTexture && backend.live[h][0] == std::pair(16u, 8u) && backend.last[0] == 42);
        hd->clear(backend);
    }
    {  // a track texture goes before the pack's picture and after a mod's
        std::vector<uint8_t> ram(0x10000);
        gt::GuestView view{};
        view.ram = ram.data();
        view.ram_size = static_cast<uint32_t>(ram.size());
        const auto pixels = padded(5);
        std::memcpy(ram.data() + 0x1000, pixels.data(), sizeof pixels);
        const std::string key = texture_key(pixels.data(), 4, 2);
        CommandWords cmd{};
        cmd[0xA0] = 0x001000u;
        cmd[0xA8] = 0x080004u;
        cmd[0xB8] = 0x000102u;
        cmd[0xC3] = 3;
        cmd[0xC9] = 0x100;
        TrackStore store(dir / "track_mod");
        store.put(key, "c001", gtt_bytes(8, 4));
        store.write_index();
        write_zip(dir / "track_pack.zip", {{"mine.png", solid(8, 4, 3, 255)}});
        HdTextures::Options options;
        options.tracks = store.dir;
        options.threads = 1;
        auto hd = HdTextures::open(dir / "track_pack.zip", key + " mine\n", options, &why);
        CHECK(hd != nullptr);
        CHECK(hd->expecting() == false);
        hd->expect("c001");
        CHECK(settle_expect(*hd));
        TrackBackend backend;
        backend.originals = true;
        TextureCache cache(view);
        cache.set_hd(hd.get());
        TextureHandle h = kNoTexture;
        for (int i = 0; i < 500; ++i) {
            h = cache.bind(cmd, backend);
            if (h != kNoTexture && backend.ups[h].bc7) break;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            cache.next_frame();
        }
        CHECK(h != kNoTexture && backend.ups[h].bc7 && backend.ups[h].hd);
        CHECK(backend.ups[h].sizes[0] == std::pair(8u, 4u) && backend.ups[h].first[0] == 10);
        // A mod's picture goes before the track's.
        const Bytes mod = solid(8, 4, 20, 255);
        std::ofstream(dir / "track_mod.png", std::ios::binary).write(reinterpret_cast<const char*>(mod.data()), static_cast<std::streamsize>(mod.size()));
        hd->replace({{key, dir / "track_mod.png"}});
        cache.clear(backend);
        h = kNoTexture;
        for (int i = 0; i < 500; ++i) {
            h = cache.bind(cmd, backend);
            if (h != kNoTexture && backend.ups[h].first.size() > 0 && backend.ups[h].first[0] == 20) break;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            cache.next_frame();
        }
        CHECK(h != kNoTexture && !backend.ups[h].bc7 && backend.ups[h].first[0] == 20);
    }
    {  // switched off, the original is back in the next frame; switched on, the track is back
        std::vector<uint8_t> ram(0x10000);
        gt::GuestView view{};
        view.ram = ram.data();
        view.ram_size = static_cast<uint32_t>(ram.size());
        const auto pixels = padded(5);
        std::memcpy(ram.data() + 0x1000, pixels.data(), sizeof pixels);
        const std::string key = texture_key(pixels.data(), 4, 2);
        CommandWords cmd{};
        cmd[0xA0] = 0x001000u;
        cmd[0xA8] = 0x080004u;
        cmd[0xB8] = 0x000102u;
        cmd[0xC3] = 3;
        cmd[0xC9] = 0x100;
        TrackStore store(dir / "track_switch");
        store.put(key, "c001", gtt_bytes(8, 4));
        store.write_index();
        HdTextures::Options options;
        options.tracks = store.dir;
        options.threads = 1;
        auto hd = HdTextures::open({}, "", options, &why);
        CHECK(hd != nullptr);
        hd->expect("c001");
        CHECK(settle_expect(*hd));
        TrackBackend backend;
        backend.originals = true;
        TextureCache cache(view);
        cache.set_hd(hd.get());
        TextureHandle h = cache.bind(cmd, backend);
        CHECK(h != kNoTexture && backend.ups[h].bc7);
        hd->show_tracks = false;
        cache.next_frame();
        h = cache.bind(cmd, backend);
        CHECK(h != kNoTexture && !backend.ups[h].hd && !backend.ups[h].bc7);
        hd->show_tracks = true;
        cache.next_frame();
        h = cache.bind(cmd, backend);
        CHECK(h != kNoTexture && backend.ups[h].bc7);
    }
    {  // a damaged or cut .gtt shows the original, with one line in the log
        std::vector<uint8_t> ram(0x10000);
        gt::GuestView view{};
        view.ram = ram.data();
        view.ram_size = static_cast<uint32_t>(ram.size());
        const auto pixels = padded(5);
        std::memcpy(ram.data() + 0x1000, pixels.data(), sizeof pixels);
        const std::string key = texture_key(pixels.data(), 4, 2), cut_key = "4x2-1111111111111111";
        TrackStore store(dir / "track_bad");
        Bytes damaged = gtt_bytes(8, 4);
        damaged.back() ^= 0x5A;
        Bytes cut = gtt_bytes(8, 4);
        cut.resize(cut.size() - 9);
        store.put(key, "c001", damaged);
        store.put(cut_key, "c001", cut);
        store.write_index();
        HdTextures::Options options;
        options.tracks = store.dir;
        options.threads = 1;
        auto hd = HdTextures::open({}, "", options, &why);
        CHECK(hd != nullptr);
        hd->expect("c001");
        CHECK(settle_expect(*hd));
        TrackBackend backend;
        HdTextures::Item* bad = hd->find(key);
        HdTextures::Item* cut_item = hd->find(cut_key);
        CHECK(bad != nullptr && cut_item != nullptr);
        std::string logger;
        TextureHandle h1 = 1, h2 = 1;
        act_on_stderr([&] {
            h1 = hd->use(*bad, backend);
            h2 = hd->use(*bad, backend);
        }, logger);
        CHECK(h1 == kNoTexture && h2 == kNoTexture);
        CHECK(lines_with(logger, key) == 1);
        CHECK(hd->stats().failed == 1);
        logger.clear();
        act_on_stderr([&] { CHECK(hd->use(*cut_item, backend) == kNoTexture); }, logger);
        CHECK(lines_with(logger, cut_key) == 1);
        CHECK(hd->stats().failed == 2);
        // Through the cache the game's own texture is shown.
        CommandWords cmd{};
        cmd[0xA0] = 0x001000u;
        cmd[0xA8] = 0x080004u;
        cmd[0xB8] = 0x000102u;
        cmd[0xC3] = 3;
        cmd[0xC9] = 0x100;
        backend.originals = true;
        TextureCache cache(view);
        cache.set_hd(hd.get());
        const TextureHandle shown = cache.bind(cmd, backend);
        CHECK(shown != kNoTexture && !backend.ups[shown].hd && !backend.ups[shown].bc7);
    }
    {  // an index that names a missing file leaves the original, and the other textures of the course load
        TrackStore store(dir / "track_missing");
        const std::string gone = "8x8-2222222222222222", good = "8x8-3333333333333333";
        store.missing(gone, "c001");
        store.put(good, "c001", gtt_bytes(8, 8));
        store.write_index();
        HdTextures::Options options;
        options.tracks = store.dir;
        options.threads = 1;
        auto hd = HdTextures::open({}, "", options, &why);
        CHECK(hd != nullptr);
        hd->expect("c001");
        CHECK(settle_expect(*hd));
        CHECK(!hd->expecting());
        TrackBackend backend;
        HdTextures::Item* missing = hd->find(gone);
        HdTextures::Item* present = hd->find(good);
        CHECK(missing != nullptr && present != nullptr);
        std::string logger;
        TextureHandle h = 1;
        act_on_stderr([&] { h = hd->use(*missing, backend); }, logger);
        CHECK(h == kNoTexture && lines_with(logger, gone) == 1);
        CHECK(hd->stats().failed == 1);
        const TextureHandle ok = hd->use(*present, backend);
        CHECK(ok != kNoTexture && backend.ups[ok].bc7 && backend.ups[ok].sizes[0] == std::pair(8u, 8u));
        CHECK(!hd->use(*missing, backend));
        CHECK(hd->stats().failed == 1);
    }
    {  // the whole course is there before the first draw: expect, wait, then the first use() gives a handle
        const std::string k1 = "16x16-4444444444444444", k2 = "32x16-5555555555555555";
        TrackStore store(dir / "track_course");
        store.put(k1, "c007", gtt_bytes(16, 16));
        store.put(k2, "c007", gtt_bytes(32, 16));
        store.write_index();
        HdTextures::Options options;
        options.tracks = store.dir;
        options.threads = 1;
        auto hd = HdTextures::open({}, "", options, &why);
        CHECK(hd != nullptr);
        hd->expect("c007");
        CHECK(settle_expect(*hd));
        HdTextures::Item* a = hd->find(k1);
        HdTextures::Item* b = hd->find(k2);
        CHECK(a != nullptr && b != nullptr);
        TrackBackend backend;
        const TextureHandle ha = hd->use(*a, backend);
        const TextureHandle hb = hd->use(*b, backend);
        CHECK(ha != kNoTexture && hb != kNoTexture);
        CHECK(backend.ups[ha].bc7 && backend.ups[ha].sizes[0] == std::pair(16u, 16u));
        CHECK(backend.ups[hb].bc7 && backend.ups[hb].sizes[0] == std::pair(32u, 16u));
        CHECK(hd->stats().uploads == 2);
        CHECK(hd->stats().resident == gtt_bytes_of(16, 16) + gtt_bytes_of(32, 16));
    }
    {  // two courses one after the other: resident bytes stay below the budget
        TrackStore store(dir / "track_two");
        const std::string a1 = "8x8-6666666666666666", a2 = "8x8-7777777777777777";
        const std::string b1 = "8x8-8888888888888888", b2 = "8x8-9999999999999999";
        store.put(a1, "c001", gtt_bytes(8, 8));
        store.put(a2, "c001", gtt_bytes(8, 8));
        store.put(b1, "c002", gtt_bytes(8, 8));
        store.put(b2, "c002", gtt_bytes(8, 8));
        store.write_index();
        HdTextures::Options options;
        options.tracks = store.dir;
        options.threads = 1;
        options.budget = 240;
        auto hd = HdTextures::open({}, "", options, &why);
        CHECK(hd != nullptr);
        TrackBackend backend;
        hd->expect("c001");
        CHECK(settle_expect(*hd));
        const TextureHandle ha1 = hd->use(*hd->find(a1), backend);
        const TextureHandle ha2 = hd->use(*hd->find(a2), backend);
        CHECK(ha1 != kNoTexture && ha2 != kNoTexture && hd->stats().resident <= options.budget);
        for (int i = 0; i < 10; ++i) hd->next_frame();
        hd->expect("c002");
        CHECK(settle_expect(*hd));
        const TextureHandle hb1 = hd->use(*hd->find(b1), backend);
        const TextureHandle hb2 = hd->use(*hd->find(b2), backend);
        CHECK(hb1 != kNoTexture && hb2 != kNoTexture);
        CHECK(hd->stats().resident <= options.budget && hd->stats().peak <= options.budget);
        CHECK(hd->stats().evictions == 2 && backend.ups.size() == 2);
        CHECK(!backend.ups.count(ha1) && !backend.ups.count(ha2) && backend.ups.count(hb1) && backend.ups.count(hb2));
    }
    {  // below 4 GiB of card memory the largest size is left out
        const std::string key = "16x16-aaaaaaaaaaaaaaaa";
        TrackStore store(dir / "track_small");
        store.put(key, "c001", gtt_bytes(16, 16));
        store.write_index();
        HdTextures::Options small;
        small.tracks = store.dir;
        small.threads = 1;
        small.card_bytes = uint64_t{3} << 30;
        auto hd = HdTextures::open({}, "", small, &why);
        CHECK(hd != nullptr);
        hd->expect("c001");
        CHECK(settle_expect(*hd));
        TrackBackend backend;
        const TextureHandle h = hd->use(*hd->find(key), backend);
        CHECK(h != kNoTexture && backend.ups[h].bc7);
        CHECK((backend.ups[h].sizes == std::vector<std::pair<uint32_t, uint32_t>>{{8, 8}, {4, 4}, {2, 2}, {1, 1}}));
        CHECK(hd->stats().resident == gtt_bytes_of(16, 16) - 256);
        HdTextures::Options large = small;
        large.card_bytes = uint64_t{8} << 30;
        auto hd2 = HdTextures::open({}, "", large, &why);
        CHECK(hd2 != nullptr);
        hd2->expect("c001");
        CHECK(settle_expect(*hd2));
        TrackBackend backend2;
        const TextureHandle h2 = hd2->use(*hd2->find(key), backend2);
        CHECK(h2 != kNoTexture && backend2.ups[h2].bc7);
        CHECK(backend2.ups[h2].sizes.size() == 5 && backend2.ups[h2].sizes[0] == std::pair(16u, 16u));
        CHECK(hd2->stats().resident == gtt_bytes_of(16, 16));
    }
    {  // a large BC7 picture goes over in rows of four, without the limits of a frame
        const std::string key = "2048x2048-bbbbbbbbbbbbbbbb";
        TrackStore store(dir / "track_large");
        store.put(key, "c001", gtt_bytes(2048, 2048));
        store.write_index();
        HdTextures::Options options;
        options.tracks = store.dir;
        options.threads = 1;
        options.frame_upload = 16;  // a frame's limits are not for what was expected
        options.frame_ms = 0.000001;
        auto hd = HdTextures::open({}, "", options, &why);
        CHECK(hd != nullptr);
        hd->expect("c001");
        CHECK(settle_expect(*hd));
        TrackBackend backend;
        const TextureHandle h = hd->use(*hd->find(key), backend);
        CHECK(h != kNoTexture && backend.ups[h].bc7);
        CHECK(backend.ups[h].sizes.size() == 12 && backend.ups[h].sizes[0] == std::pair(2048u, 2048u));
        CHECK(!backend.bad_rows && backend.markers_ok && backend.slices > 12);
        CHECK(backend.rows[h][0] == 2048 && backend.rows[h].back() == 1);
        CHECK(hd->stats().resident == gtt_bytes_of(2048, 2048));
    }
    fs::remove_all(dir);
    std::printf("%s\n", failures ? "FAILED" : "ok");
    return failures != 0;
}
