// The picture of a mod's track (gpu_track.hpp) on whatever card there is, in software too: a small track made here, drawn
// where the game's list has the mark. Exit code 77 without a card.
#include "ge/ge.hpp"
#include "mod/sha256.hpp"
#include "mod/track_scenery.hpp"
#include "native/race_hooks.h"
#include "platform/gpu_ge.hpp"
#include "platform/track_model.hpp"

#include <SDL3/SDL.h>

#include <bit>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <numbers>
#include <string>
#include <thread>
#include <vector>

namespace {

using namespace gt::platform;
namespace track = gt::track;
using Bytes = std::vector<uint8_t>;

int failures = 0;
void check(bool holds, const char* what) {
    if (!holds) std::fprintf(stderr, "FAILED: %s\n", what), ++failures;
}

template <class T>
void add(Bytes& to, const T& value) {
    const auto* p = reinterpret_cast<const uint8_t*>(&value);
    to.insert(to.end(), p, p + sizeof value);
}

uint32_t shared_exponent(float r, float g, float b) {
    const float top = std::max({r, g, b, 1e-5f});
    const int e = std::max(std::ilogb(top) + 1, -15);
    const auto part = [&](float v) { return std::min(static_cast<uint32_t>(std::lround(std::ldexp(v, 9 - e))), 511u); };
    return part(r) | part(g) << 9 | part(b) << 18 | static_cast<uint32_t>(e + 15) << 27;
}

// A field of grass with a grey wall 20 m ahead of the camera, a red card of which half is a hole beside it, one lamp of 8 m
// between; day, dusk and night. `wall`: its colour, to tell two tracks apart.
struct TestTrack {
    std::array<Bytes, track::kSections> parts;
    template <class T>
    void put(track::Section s, const T& value) { add(parts[static_cast<size_t>(s)], value); }

    uint32_t meshes = 0;
    void box(uint32_t material, std::array<float, 3> low, std::array<float, 3> high, float repeat = 1) {
        using track::Section;
        uint32_t corners = 0;
        for (size_t axis = 0; axis < 3; ++axis)
            for (const float side : {-1.0f, 1.0f}) {
                const size_t u = (axis + 1) % 3, v = (axis + 2) % 3;
                if (low[u] == high[u] || low[v] == high[v]) continue;
                for (int i = 0; i < 4; ++i) {
                    track::Vertex x{};
                    x.position[axis] = side > 0 ? high[axis] : low[axis];
                    const bool a = i == 1 || i == 2, b = i >= 2;
                    x.position[u] = a ? high[u] : low[u];
                    x.position[v] = b ? high[v] : low[v];
                    x.normal[axis] = static_cast<int16_t>(side * 32767);
                    x.tangent[u] = 127;
                    x.tangent[3] = 127;
                    x.uv[0] = a ? repeat : 0, x.uv[1] = b ? 0 : repeat;
                    std::fill_n(x.colour, 4, uint8_t{255});
                    put(Section::Vertices, x);
                }
                for (const uint32_t i : side > 0 ? std::array{0u, 1u, 2u, 0u, 2u, 3u} : std::array{0u, 2u, 1u, 0u, 3u, 2u}) put(Section::Indices, corners + i);
                corners += 4;
            }
        track::Model model{1, {1}, {1e9f}, {}, {}};
        std::copy_n(low.begin(), 3, model.low);
        std::copy_n(high.begin(), 3, model.high);
        put(Section::Models, model);
        put(Section::Meshes, track::Mesh{material, corners, corners / 4 * 6});
        track::Placed at{meshes++, {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}, {1, 1, 1}};
        put(Section::Placed, at);
    }

    explicit TestTrack(std::array<float, 3> wall) {
        using track::Section;
        put(Section::Facts, track::Facts{{}, track::Ground::Tarmac, 0});
        for (uint32_t i = 0; i < 4; ++i) put(Section::Names, track::Name{i, "en", "Name"});
        for (const track::Point p : {track::Point{{0, 0, 0}}, {{0, 0, 10}}, {{10, 0, 0}}}) put(Section::Points, p);
        put(Section::Triangles, track::Triangle{{0, 1, 2}, track::Surface::Tarmac});
        put(Section::Walls, track::Wall{0, 2});
        for (const float z : {0.0f, 10.0f}) put(Section::WallPoints, track::Point{{10, 0, z}});
        track::Start start{};
        start.line = {{4, 0, 0}, {-4, 0, 0}};
        for (track::Pose& p : start.grid) p.ahead[2] = 1;
        put(Section::Start, start);
        put(Section::Course, track::Course{0, 600});
        for (const float at : {0.0f, 200.0f, 400.0f}) put(Section::Across, track::Cross{at, {4, 0, at}, {0, 0, at}, {-4, 0, at}});
        put(Section::Lines, track::Line{0, 2});
        for (const float at : {0.0f, 300.0f}) put(Section::Solved, track::LinePoint{at, {0, 0, at}, 1000, 30});

        const auto material = [&](std::array<float, 3> colour, uint32_t flags, uint32_t picture) {
            track::Material m{{colour[0], colour[1], colour[2]}, 0.9f, 0, 0, 0, 0.04f, flags, picture, track::kNone, track::kNone, track::kNone};
            put(Section::Materials, m);
        };
        material({0.10f, 0.16f, 0.05f}, 0, track::kNone);
        material(wall, 0, track::kNone);
        material({0.8f, 0.05f, 0.05f}, 3, 0);
        // The card's picture, BC7 of one colour a block (mode 5, all pixels the first end): solid on its left half.
        put(Section::Pictures, track::Picture{track::PictureFormat::Colour, 512, 512});
        for (uint32_t side = 512; side != 0; side /= 2)
            for (uint32_t y = 0; y < (side + 3) / 4; ++y)
                for (uint32_t x = 0; x < (side + 3) / 4; ++x) {
                    // Mode 5: 6 bits of mode, 2 of rotation, then 7 bits for each of red, green, blue of both ends, and 8 for both alphas.
                    uint8_t block[16] = {};
                    size_t at = 5;
                    const auto bits = [&](uint32_t value, int count) {
                        for (int i = 0; i < count; ++i, ++at) block[at / 8] |= static_cast<uint8_t>((value >> i & 1u) << (at % 8));
                    };
                    bits(1, 1), bits(0, 2);
                    for (int i = 0; i < 6; ++i) bits(127, 7);
                    const uint32_t alpha = x * 2 < (side + 3) / 4 ? 255 : 0;
                    bits(alpha, 8), bits(alpha, 8);
                    put(Section::Blocks, block);
                }
        box(0, {-300, 0, -300}, {300, 0, 300});
        box(1, {-6, 0, 20}, {2, 6, 21});
        box(2, {4, 0, 20}, {12, 6, 20});
        put(Section::Lamps, track::Lamp{{0, 8, 12}, {0, -1, 0}, {1, 0.9f, 0.7f}, 400, {0.9f, 0.3f}, 40});
        for (const auto& [light, exposure, lamps] : {std::tuple{std::array{0.3f, 0.5f, 0.9f}, 1.0f, 0u}, {std::array{0.6f, 0.35f, 0.2f}, 0.8f, 1u}, {std::array{0.01f, 0.01f, 0.02f}, 0.5f, 1u}}) {
            put(Section::Times, track::Time{64, 32, 0, exposure, lamps});
            for (int i = 0; i < 64 * 32; ++i) put(Section::Skies, shared_exponent(light[0], light[1], light[2]));
        }
        put(Section::Shown, track::Shown{1, 1});
        put(Section::Flat, 0xffffffffu);
    }

    void write(const std::filesystem::path& to) const {
        static constexpr const char* kNames[] = {"FACT", "NAME", "PNTS", "TRIS", "WALL", "WPTS", "STRT", "PITL", "COUR", "CRSS", "LINE", "FIXD", "SOLV", "CAMR",
                                                 "MODL", "MESH", "PLCD", "PICT", "MATL", "LAMP", "TIME", "SHOW", "FLAT", "VERT", "INDX", "BLCK", "SKYB"};
        static constexpr size_t kSizes[] = {12, 72, 12, 16, 8, 12, 148, 12, 8, 40, 8, 8, 24, 40, 60, 12, 64, 12, 52, 52, 20, 8, 4, 36, 4, 16, 4};
        Bytes file, table;
        uint64_t end = 56 + track::kSections * sizeof(track::Entry);
        for (size_t i = 0; i < track::kSections; ++i) {
            track::Entry e{};
            std::memcpy(e.name, kNames[i], 4);
            e.count = static_cast<uint32_t>(parts[i].size() / kSizes[i]);
            e.offset = (end + 15) / 16 * 16;
            e.bytes = parts[i].size();
            gt::mod::Sha256 hash;
            hash.update(parts[i].data(), parts[i].size());
            const auto digest = hash.digest();
            std::memcpy(e.sha256, digest.data(), 32);
            end = e.offset + e.bytes;
            add(table, e);
        }
        const uint8_t magic[8] = {'g', 't', 't', 'r', 'a', 'c', 'k', 0};
        add(file, magic), add(file, uint32_t{1}), add(file, uint32_t{track::kSections}), add(file, end);
        file.resize(56);
        file.insert(file.end(), table.begin(), table.end());
        for (const Bytes& part : parts) {
            file.resize((file.size() + 15) / 16 * 16);
            file.insert(file.end(), part.begin(), part.end());
        }
        std::ofstream(to, std::ios::binary).write(reinterpret_cast<const char*>(file.data()), static_cast<std::streamsize>(file.size()));
    }
};

TrackLight light_of(uint32_t time) {
    TrackLight l;
    if (time < 2) {
        const std::array<float, 3> to = time == 0 ? std::array{0.4f, 0.8f, -0.45f} : std::array{-0.9f, 0.25f, -0.35f};
        l.sun = to;
        l.sun_colour = time == 0 ? std::array{1.2f, 1.1f, 1.0f} : std::array{0.9f, 0.45f, 0.2f};
    }
    const float sky = time == 0 ? 0.35f : time == 1 ? 0.2f : 0.01f;
    l.around[0] = {sky * 0.8f, sky * 0.9f, sky};
    l.around[1] = {sky * 0.2f, sky * 0.25f, sky * 0.3f};
    return l;
}

struct Picture {
    std::vector<uint32_t> px;
    uint32_t width = 0, height = 0;
    std::array<int, 3> at(uint32_t x, uint32_t y) const {  // of 480 x 272
        const uint32_t c = px[size_t{y * height / 272} * width + x * width / 480];
        return {static_cast<int>(c & 255u), static_cast<int>(c >> 8 & 255u), static_cast<int>(c >> 16 & 255u)};
    }
    void save(const std::string& name) const {
        const char* folder = std::getenv("GT_TEST_PICTURES");
        if (folder == nullptr) return;
        std::ofstream out(std::string(folder) + "/" + name + ".ppm", std::ios::binary);
        out << "P6 " << width << " " << height << " 255\n";
        for (const uint32_t c : px) out.write(reinterpret_cast<const char*>(&c), 3);
    }
};
int sum(const std::array<int, 3>& c) { return c[0] + c[1] + c[2]; }
bool near(const std::array<int, 3>& a, const std::array<int, 3>& b, int within) {
    return std::abs(a[0] - b[0]) <= within && std::abs(a[1] - b[1]) <= within && std::abs(a[2] - b[2]) <= within;
}

// Plays what the game's list has around the scenery: a mark where the scenery is drawn, before it a dome that wipes the picture.
struct Game {
    static constexpr uint32_t kFrame = 0x04000000, kVertices = 0x08000000;
    std::vector<uint8_t> ram = std::vector<uint8_t>(1 << 20), vram = std::vector<uint8_t>(2 << 20);
    gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    std::unique_ptr<GpuGe> gpu;
    std::unique_ptr<gt::ge::GeEngine> engine;
    gt::ge::CarMark car;
    float night = 0;  // how far the lamps of that car are on

    explicit Game(uint32_t scale) {
        GpuGe::Options options;
        options.scale = scale;
        gpu = std::make_unique<GpuGe>(guest, nullptr, options);
        engine = std::make_unique<gt::ge::GeEngine>(guest);
        engine->set_backend(gpu.get());
        engine->car_mark = [this](uint32_t number) { return number == 1 ? &car : nullptr; };
        struct {
            uint32_t colour;
            float place[3];
        } mark[3] = {{0x4B525447, {}}, {1, {}}, {0, {}}};
        std::memcpy(ram.data(), mark, sizeof mark);
        // A car of the game: a white square of 2 m that faces the camera.
        const float car_corners[6][6] = {{0, 0, 1, -1, 0, 0}, {0, 0, 1, 1, 0, 0}, {0, 0, 1, 1, 2, 0}, {0, 0, 1, -1, 0, 0}, {0, 0, 1, 1, 2, 0}, {0, 0, 1, -1, 2, 0}};
        std::memcpy(ram.data() + 256, car_corners, sizeof car_corners);
    }
    void word(uint32_t op, uint32_t data) { engine->execute(op << 24 | (data & 0xFFFFFFu)); }
    void number(uint32_t op, float v) { word(op, std::bit_cast<uint32_t>(v) >> 8); }
    void matrix(uint32_t op, std::initializer_list<float> m) {
        word(op, 0);
        for (const float v : m) number(op + 1, v);
    }
    // `side` -1: turned left to right, as the mirror has it. `car_at`: metres ahead of a car of the game, 0 for none.
    Picture draw(float side = 1, float car_at = 0, float car_x = 0) {
        word(0x9C, kFrame), word(0x9D, 0x040200), word(0xD2, 3), word(0x9E, 0x110000), word(0x9F, 0x040200);
        word(0xD4, 0), word(0xD5, 271 << 10 | 479), word(0x15, 0), word(0x16, 271 << 10 | 479);
        number(0x42, 240), number(0x43, -136), number(0x44, 32767.5f), number(0x45, 2048), number(0x46, 2048), number(0x47, 32767.5f);
        word(0x4C, (2048 - 240) << 4), word(0x4D, (2048 - 136) << 4), word(0xD6, 0), word(0xD7, 65535);
        word(0x23, 1), word(0xDE, 5), word(0xE7, 0), word(0x50, 1), word(0x17, 0), word(0x58, 0xFF);
        // From 3 m above the ground along +Z.
        matrix(0x3A, {-side, 0, 0, 0, 1, 0, 0, 0, -1, 0, -3, 0});
        matrix(0x3C, {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0});
        matrix(0x3E, {1, 0, 0, 0, 0, 1.76f, 0, 0, 0, 0, -1.0002f, -1, 0, 0, -0.2f, 0});
        gpu->begin_frame(kFrame, 512, gt::ge::PixelFormat::Rgba8888);
        gpu->clear({.color = true, .alpha = true, .depth = true, .rgba = 0xFF00FFFF, .depth_value = 1.0f});
        word(0x10, 0x080000), word(0x01, kVertices & 0xFFFFFFu), word(0x12, 7 << 2 | 3 << 7);
        word(0x04, 3 << 16 | 3);
        if (car_at != 0) {
            car = {};
            car.car = 1;
            car.model = gt::ge::CarMark::kGames;
            car.night = night;
            car.axles = {0.8f, 1.3f, -1.3f};
            car.place = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, car_x, 0, car_at, 1};
            car.body = {-side, 0, 0, 0, 0, 1, 0, 0, 0, 0, -1, 0, -side * car_x, -3, -car_at, 1};
            word(0x11, 1);
            matrix(0x3A, {side, 0, 0, 0, 1, 0, 0, 0, 1, -side * car_x, -3, -car_at});
            word(0x17, 1), word(0x18, 1), word(0x5F, 0);
            // The game's one light, from behind the camera and above.
            number(0x63, 0), number(0x64, 0.7f), number(0x65, 0.7f), word(0x8F, 0x202020), word(0x90, 0x606060), word(0x91, 0);
            word(0x5C, 0), word(0x55, 0xFFFFFF), word(0x56, 0xFFFFFF), word(0x54, 0), word(0x53, 0);
            word(0x01, (kVertices + 256) & 0xFFFFFFu), word(0x12, 3 << 5 | 3 << 7);
            word(0x04, 3 << 16 | 6);
            word(0x11, 0), word(0x17, 0);
        }
        engine->flush();
        Picture p;
        p.px = gpu->read_framebuffer(kFrame, gt::ge::PixelFormat::Rgba8888, p.width, p.height);
        gpu->present(kFrame, 512, gt::ge::PixelFormat::Rgba8888);
        return p;
    }
    // Draws until the track is there, as the game's loading picture does.
    TrackState load(std::shared_ptr<const TrackModel> model, std::string& why) {
        gpu->set_track(std::move(model));
        for (int i = 0; i < 3000; ++i) {
            (void)draw();
            if (const TrackState s = gpu->track_state(&why); s != TrackState::Loading) return s;
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        return TrackState::Loading;
    }
};

std::filesystem::path g_folder;
std::shared_ptr<const TrackModel> open_track(const char* name, uint32_t time) {
    std::string why;
    const auto model = TrackModel::open(g_folder / name, time, light_of(time), why);
    if (model == nullptr) std::fprintf(stderr, "%s: %s\n", name, why.c_str()), ++failures;
    return model;
}

void test_pictures_that_fit() {
    const track::Picture four[] = {{track::PictureFormat::Colour, 4096, 4096}, {track::PictureFormat::Pair, 1024, 1024}, {track::PictureFormat::Colour, 2048, 1024}, {track::PictureFormat::Colour, 16, 16}};
    uint64_t all = 0;
    for (const track::Picture& p : four) all += picture_bytes(p.width, p.height);
    const auto whole = picture_cuts(four, 0, all);
    check(whole && *whole == std::vector<uint8_t>{0, 0, 0, 0}, "pictures that fit stay whole");
    const auto one = picture_cuts(four, 0, all - 1);
    check(one && *one == std::vector<uint8_t>{1, 0, 0, 0}, "the largest loses its largest size first");
    const auto few = picture_cuts(four, 0, 100'000);
    uint64_t left = 0;
    for (size_t i = 0; few && i < 4; ++i) left += picture_bytes(four[i].width, four[i].height, (*few)[i]);
    check(few && left <= 100'000 && (*few)[3] == 0, "they shrink until they fit, small ones not at all");
    check(!picture_cuts(four, 0, 1000), "less than 64 pixels a side are too few");
}

void test_sun_views() {
    SunView s;
    const std::array<float, 3> sun{0.6f, 0.64f, 0.48f};
    const float here[3] = {1000, 5, -2000}, near_by[3] = {1000.5f, 5, -2000}, away[3] = {1010, 5, -2000};
    check(s.follow(0, sun, here), "the first picture is drawn");
    const auto first = s.matrix;
    check(!s.follow(0, sun, near_by) && s.matrix == first, "it stays while the camera is near");
    check(s.follow(0, sun, away), "it is drawn anew when it has gone");
    const auto planes = s.planes(0);
    bool inside = true;
    for (const Plane& p : planes) inside &= p[0] * away[0] + p[1] * away[1] + p[2] * away[2] + p[3] > 15;
    check(inside, "the camera stands well inside of what it shows");
}

void test_lamps() {
    const auto night = open_track("one.gttrack", 2);
    if (night == nullptr) return;
    check(night->grid.at(0, 12).size() == 1 && night->grid.at(400, 12).empty(), "a square of the ground knows the lamps that reach it");
    const float under[3] = {0, 0.6f, 12}, beside[3] = {30, 0.6f, 12};
    const CarLamps lit = lamps_on(*night, under), dark = lamps_on(*night, beside);
    check(lit.count == 1 && lit.strongest[0].to[1] > 0.99f && lit.strongest[0].colour[0] > lit.strongest[0].colour[2], "a car under a lamp has its light from above");
    check(std::fabs(lit.strongest[0].colour[0] - 400 * 0.5f / (7.4f * 7.4f + 1)) < 0.05f, "as strong as the format says");
    check(dark.count == 0, "outside of its cone there is none");
}

// A course's files wait for its scenery, and with their thread the scenery goes. The card is played.
void test_scenery() {
    using namespace gt::mod;
    Bytes file{'g', 't', 'l', 'i', 'g', 'h', 't', '1'};
    for (const float v : {0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f}) add(file, v);
    for (int i = 0; i < 27; ++i) add(file, 0.1f);
    add(file, 1.0f);
    std::ofstream(g_folder / "light", std::ios::binary).write(reinterpret_cast<const char*>(file.data()), static_cast<std::streamsize>(file.size()));
    set_track_scenery("m001", {g_folder / "one.gttrack", g_folder / "light", 0});
    set_track_scenery("m002", {g_folder / "two.gttrack", g_folder / "light", 2});
    set_track_scenery("m003", {g_folder / "one.gttrack", g_folder / "none", 0});

    check(track_refusal("m001") == TrackRefusal::NeedsEnhanced && track_refusal("c001") == TrackRefusal::None, "in the look Original only the game's courses can be raced on");
    check(track_refusal_text(TrackRefusal::NeedsEnhanced, "GB") == "This track needs Enhanced graphics (Options, Graphics).", "it says what to do");
    bool all = true;
    for (int why = 1; why <= static_cast<int>(TrackRefusal::NotInstalled); ++why)
        for (const char* language : {"FR", "ES", "DE", "IT", "NL", "PT", "RU"}) {
            const auto text = track_refusal_text(static_cast<TrackRefusal>(why), language);
            all &= text.size() > 20 && text != track_refusal_text(static_cast<TrackRefusal>(why), "GB");
        }
    check(all && track_refusal_text(TrackRefusal::Unreadable, "JP") == track_refusal_text(TrackRefusal::Unreadable, "GB"), "in each language of the game");

    std::shared_ptr<const TrackModel> given;
    TrackState state = TrackState::Loading;
    int taken = 0;
    set_track_renderer({[&](std::shared_ptr<const TrackModel> t) { given = std::move(t); ++taken; }, [&](std::string* why) { return *why = "full", state; },
                        [](const track::Table&) { return TrackRefusal::TooLittleMemory; }});
    check(track_refusal("m001") == TrackRefusal::TooLittleMemory && track_refusal("m003") == TrackRefusal::Unreadable, "the card is asked, once the files are good");
    const auto wait = [&](const char* name, uint32_t holder, bool until_given) {
        for (int i = 0; i < 2000 && track_files(name, holder) && !(until_given && given != nullptr); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    };
    check(!track_files("c001x", 1) && taken == 0, "a course of the game does not wait");
    wait("m001x", 1, true);
    check(given != nullptr && given->time == 0 && track_files("m001x", 1) && track_files("m001.cam", 1) && track_shown() && track_night() == 0, "its scenery is on the way: wait");
    state = TrackState::Ready;
    check(!track_files("m001x", 1) && !track_files("m001.cam", 1), "it is there: read on");
    // The next race's thread begins before this one has ended.
    state = TrackState::Loading;
    given = nullptr;
    wait("m002x", 2, true);
    check(given != nullptr && given->time == 2 && track_night() == 1, "another course has its own scenery");
    (void)track_hook(GT_TRACK_GONE, 1, 0);
    check(given != nullptr, "the end of the old thread leaves the new scenery alone");
    (void)track_hook(GT_TRACK_GONE, 2, 0);
    check(given == nullptr && !track_shown() && track_night() == 0, "the end of its own takes it away");
    wait("m001x", 3, true);
    state = TrackState::Failed;
    check(!track_files("m001x", 3), "a card that fails holds nobody up");
    wait("m003x", 4, false);
    check(!track_files("m003x", 4) && !track_shown(), "nor does a file that cannot be read");
    (void)track_files("c001x", 5);
    set_track_renderer({});
}

void test_drawing() {
    std::unique_ptr<Game> game;
    try {
        game = std::make_unique<Game>(2);
    } catch (const std::runtime_error& e) {
        std::printf("track_tests: no card: %s\n", e.what());
        std::exit(failures != 0 ? 1 : 77);
    }
    std::string why;
    const std::array<int, 3> none{255, 255, 0};  // what the picture was wiped with
    check(near(game->draw().at(240, 200), none, 0), "without a track the mark draws nothing");
    const auto day = open_track("one.gttrack", 0);
    if (day == nullptr) return;
    const TrackState state = game->load(day, why);
    if (state != TrackState::Ready) {
        std::fprintf(stderr, "track_tests: %s\n", why.c_str());
        check(false, "the track is loaded");
        return;
    }
    const Picture p = game->draw(), mirror = game->draw(-1);
    p.save("day");
    const auto grass = p.at(240, 220), sky = p.at(240, 20), wall = p.at(290, 110), card = p.at(168, 125), hole = p.at(120, 125);
    check(grass[1] > grass[0] && grass[1] > grass[2] && sky[2] > sky[0] + 40, "the ground is green and the sky blue");
    check(std::abs(wall[0] - wall[2]) < 40 && sum(wall) > 250 && !near(wall, sky, 20), "the wall stands in front of it");
    check(near(mirror.at(480 - 290, 110), wall, 3) && near(mirror.at(480 - 168, 125), card, 3), "a mirror shows the same the other way round");
    check(card[0] > card[1] + 60 && near(hole, sky, 8), "half of the card is a hole");
    const Picture car = game->draw(1, 12);
    car.save("car");
    check(sum(car.at(240, 150)) > 250, "a car in the sun is bright");

    // Dusk and night, each on its own; the memory of the one before comes back.
    const uint64_t one = game->gpu->track_bytes();
    const auto shown = [&](uint32_t time, const char* name) {
        check(game->load(open_track("one.gttrack", time), why) == TrackState::Ready, "the next time of day is loaded");
        const Picture q = game->draw();
        q.save(name);
        return q;
    };
    const Picture dusk = shown(1, "dusk"), night = shown(2, "night");
    check(sum(dusk.at(240, 20)) < sum(sky) + 60 && dusk.at(240, 20)[0] > dusk.at(240, 20)[2], "the sky of dusk is warm");
    const auto under = night.at(240, 178), beyond = night.at(20, 145);
    check(sum(night.at(240, 20)) < 120 && sum(under) > sum(beyond) + 100, "at night the lamp lights the ground below it, and the rest is dark");
    size_t white = 0;
    for (const uint32_t c : night.px) white += (c & 0xFFFFFFu) == 0xFFFFFFu;
    check(white * 100 < night.px.size(), "under a lamp the ground is not burnt white");
    const Picture lamp_car = game->draw(1, 16), dark_car = game->draw(1, 16, 13);
    lamp_car.save("night-car");
    check(sum(lamp_car.at(240, 148)) > 150 && sum(dark_car.at(48, 148)) < 60, "a car has the light of the lamp it stands under");

    // Seen from behind, far from the lamp: its tail lamps are 0.64 m to each side, 0.74 m high.
    game->night = 1;
    const Picture tail = game->draw(1, 16, 13);
    tail.save("night-tail");
    game->night = 0;
    size_t red = 0;
    for (size_t i = 0; i < tail.px.size(); ++i) {
        const std::array<int, 3> before{static_cast<int>(dark_car.px[i] & 255u), static_cast<int>(dark_car.px[i] >> 8 & 255u), 0}, now{static_cast<int>(tail.px[i] & 255u), static_cast<int>(tail.px[i] >> 8 & 255u), 0};
        red += now[0] > before[0] + 30 && now[1] < before[1] + 20;
    }
    check(red > 10 && red * 100 < tail.px.size(), "the tail lamps of a car of the game glow at night, and nothing else does");

    // Two tracks in turn.
    check(game->load(open_track("two.gttrack", 0), why) == TrackState::Ready, "another track is loaded");
    const Picture other = game->draw();
    check(other.at(290, 110)[2] > other.at(290, 110)[0] + 60, "it is the other one that is drawn");
    check(game->load(open_track("one.gttrack", 0), why) == TrackState::Ready && near(game->draw().at(290, 110), wall, 2), "and the first one again");

    game->gpu->set_track_detail(TrackDetail::Lower);
    const Picture lower = game->draw();
    check(near(lower.at(240, 220), grass, 25) && near(lower.at(240, 20), sky, 3), "with lower detail it looks much the same");
    game->gpu->set_track_detail(TrackDetail::Full);

    game->gpu->set_track(nullptr);
    for (int i = 0; i < 16; ++i) (void)game->draw();
    check(one > 0 && game->gpu->track_bytes() == 0, "a track taken away gives all of the card's memory back");
    check(near(game->draw().at(240, 200), none, 0), "and is drawn no more");
    // Taken away while it is still being read.
    for (int i = 0; i < 4; ++i) game->gpu->set_track(open_track(i % 2 != 0 ? "one.gttrack" : "two.gttrack", 0)), (void)game->draw();
    game->gpu->set_track(nullptr);
    for (int i = 0; i < 16; ++i) (void)game->draw();
    check(game->gpu->track_bytes() == 0, "so does one that was not there yet");
}

}  // namespace

int main() {
    if (SDL_GetEnvironmentVariable(SDL_GetEnvironment(), "SDL_VIDEODRIVER") == nullptr) SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "offscreen", SDL_HINT_OVERRIDE);
    g_folder = std::filesystem::temp_directory_path() / ("gt-track-tests-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::filesystem::create_directories(g_folder);
    TestTrack({0.5f, 0.5f, 0.5f}).write(g_folder / "one.gttrack");
    TestTrack({0.05f, 0.1f, 0.8f}).write(g_folder / "two.gttrack");
    test_pictures_that_fit();
    test_sun_views();
    test_lamps();
    test_scenery();
    test_drawing();
    std::error_code error;
    std::filesystem::remove_all(g_folder, error);
    std::printf(failures == 0 ? "track_tests: all good\n" : "track_tests: %d failed\n", failures);
    return failures != 0;
}
