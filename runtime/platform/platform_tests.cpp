#include "mod/menu_mouse.hpp"
#include "mod/text_entry.hpp"
#include "platform/input.hpp"
#include "platform/audio.hpp"
#include "platform/backend.hpp"
#include "platform/backend_swapchain.hpp"
#include "platform/gpu_ge.hpp"
#include "platform/gpu_ge_motion.hpp"
#include "platform/gpu_ge_parts.hpp"
#include "platform/window.hpp"
#include "ge/ge.hpp"
#include "ge/vertex.hpp"

#include <SDL3/SDL.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

// The mirror looks back: what the camera does forwards it does the other way round.
gt::platform::FrameDraws drive(float camera, int meshes, int mirror_meshes) {
    gt::platform::FrameDraws f;
    for (int i = 0; i < meshes + mirror_meshes; ++i) {
        const bool mirror = i >= meshes;
        gt::platform::GeDraw d{};
        for (int k = 0; k < 3; ++k) d.world[k][k] = 1.0f;
        d.world[0][3] = static_cast<float>(i);
        d.world[2][3] = mirror ? -camera : camera;
        d.proj[0][0] = d.proj[1][1] = 1.0f;
        d.proj[2][3] = d.proj[3][2] = -1.0f;
        d.vp_scale[0] = mirror ? 84.0f : 240.0f;
        f.draws.push_back(d);
        f.ids.push_back(static_cast<uint64_t>(mirror ? 100 + i - meshes : i + 1));
        f.contents.push_back(0);
    }
    return f;
}

void test_camera_cuts() {
    using gt::platform::find_motion;
    const auto a = drive(0.0f, 3, 2), b = drive(0.7f, 3, 2), c = drive(1.4f, 3, 4), jump = drive(12.0f, 3, 4);
    const auto first = find_motion(a, b, nullptr), second = find_motion(b, c, &first);
    check(first.known && !first.cut && second.known, "camera motion is found");
    check(!second.cut, "more meshes in the mirror than in the picture are no cut");
    check(find_motion(c, jump, &second).cut, "a camera that jumps is a cut");
}

// Camera 0.7 m a frame; mesh 1 also drives 1 m by itself, mesh 2 is a wheel, mesh 9 is new in the newer frame.
void test_partners() {
    using gt::platform::find_motion;
    auto a = drive(0.0f, 8, 0), b = drive(0.7f, 8, 0);
    b.draws[1].world[0][3] += 1.0f;
    b.draws[2].world[0][0] = b.draws[2].world[1][1] = std::cos(1.0f);
    b.draws[2].world[0][1] = -std::sin(1.0f);
    b.draws[2].world[1][0] = std::sin(1.0f);
    b.draws.push_back(b.draws[3]);
    b.ids.push_back(9);
    b.contents.push_back(0);
    const auto m = find_motion(a, b, nullptr);
    const auto at = [&](int mesh, int axis) { return m.from[static_cast<size_t>(mesh)].world[axis][3]; };
    check(!m.cut && m.matched == 8, "eight of nine meshes have a partner");
    check(std::fabs(at(1, 0) - 1.0f) < 1e-4f, "a mesh that moves by itself comes from where it was");
    check(m.from[2].world[0][0] == b.draws[2].world[0][0], "a fast wheel is not turned between frames");
    check(std::fabs(at(8, 2)) < 1e-4f, "a new mesh moves with the camera");
}

void test_picture_times() {
    using gt::platform::pictures_per_frame;
    using gt::platform::picture_time;
    const float frame = 1.0f / 59.94f, late = frame * 1.3f;
    check(pictures_per_frame(120, frame) == 2 && pictures_per_frame(240, late) == 4 && pictures_per_frame(120, 2 * frame) == 4 &&
              pictures_per_frame(144, frame) == 0,
          "pictures of a game frame");
    check(picture_time(120, frame, 0.0002f) == 0.5f && picture_time(120, frame, 1.0f / 120) == 1.0f, "120: half way, then there");
    check(picture_time(240, frame, 2.0f / 240 - 0.0005f) == 0.75f && picture_time(240, frame, 1.0f) == 1.0f, "240: quarters, never past");
    check(std::fabs(picture_time(144, frame, 0.5f * frame) - 0.5f) < 1e-4f && picture_time(144, frame, late) == 1.0f,
          "144 runs with the clock");
}

// A white triangle over the whole picture, or its top left corner only.
struct Triangle final : gt::ge::GeVertexSource {
    gt::ge::VertexLayout layout;
    gt::ge::TransformState transform;
    float size;
    Triangle(bool perspective, float s) : size(s) {
        layout.weight_type = 1;  // so that decode() is asked
        transform.projection[11] = perspective ? -1.0f : 0.0f;
        transform.projection[15] = perspective ? 0.0f : 1.0f;
    }
    void decode(gt::ge::GeVertex *out) const override {
        for (int i = 0; i < 3; ++i) {
            const float x = i == 1 ? size : 0.0f, y = i == 2 ? size : 0.0f;
            out[i] = {};
            out[i].x16 = static_cast<int32_t>(x * 16.0f);
            out[i].y16 = static_cast<int32_t>(y * 16.0f);
            out[i].clip_x = x / 240.0f - 1.0f;
            out[i].clip_y = 1.0f - y / 136.0f;
        }
    }
    gt::ge::GeRawVertices raw() const override { return {nullptr, nullptr, 3, &layout, nullptr, &transform}; }
};

void test_effects_surface() {
    using namespace gt::ge;
    constexpr uint32_t kFirst = 0x04000000, kSecond = 0x04088000, kDepth = 0x04110000, kOtherDepth = 0x04154000;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    std::unique_ptr<gt::platform::GpuGe> gpu;
    try {
        gpu = std::make_unique<gt::platform::GpuGe>(guest, nullptr, gt::platform::GpuGe::Options{.effects = {.vignette = true}});
    } catch (const std::runtime_error &e) {
        std::printf("platform_tests: effects not tested: %s\n", e.what());
        return;
    }
    const auto draw = [&](uint32_t colour, uint32_t depth, bool perspective, float size) {
        GeState s;
        s.fb_addr = colour;
        s.fb_stride = 512;
        s.depth_addr = depth;
        s.vp_xscale = s.vp_xcenter = 240.0f;
        s.vp_yscale = -136.0f;
        s.vp_ycenter = 136.0f;
        gpu->begin_frame(colour, 512, PixelFormat::Rgba8888);
        gpu->set_state(s);
        gpu->draw_ge_source(Primitive::Triangles, std::make_unique<Triangle>(perspective, size).get(), 3);
    };
    const auto corner = [&](uint32_t colour) {
        uint32_t w = 0, h = 0;
        return gpu->read_framebuffer(colour, PixelFormat::Rgba8888, w, h)[2 * 480 + 2] & 0xFFu;
    };
    const auto dark = [](uint32_t c) { return c > 100 && c < 240; };

    draw(kFirst, kDepth, true, 1000.0f);
    draw(kFirst, kOtherDepth, false, 20.0f);
    gpu->present(kFirst, 512, PixelFormat::Rgba8888);
    check(corner(kFirst) == 255, "what is drawn over the scene with another depth buffer has no effects");

    draw(kFirst, kDepth, true, 1000.0f);
    draw(kSecond, kDepth, false, 1000.0f);
    gpu->present(kFirst, 512, PixelFormat::Rgba8888);
    check(dark(corner(kFirst)), "the scene has its effects when another picture is drawn after it");
    check(corner(kSecond) == 255, "the other picture has none");

    draw(kSecond, kDepth, true, 1000.0f);
    draw(kFirst, kDepth, true, 1000.0f);
    gpu->present(kFirst, 512, PixelFormat::Rgba8888);
    check(dark(corner(kFirst)) && dark(corner(kSecond)), "two scenes in two pictures both have effects");
}

// Menu changes: the game reads its picture back in the middle of a frame, which is drawn into what is on display.
void test_picture_on_display() {
    using namespace gt::ge;
    constexpr uint32_t kFirst = 0x04000000, kDepth = 0x04110000;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    const std::string log = (std::filesystem::temp_directory_path() / "gt_platform_tests_pictures").string();
    SDL_setenv_unsafe("GT_PICTURE_LOG", log.c_str(), 1);
    gt::platform::Window window;
    bool shows = false;
    try {
        if (!window.create("test", {})) throw std::runtime_error(SDL_GetError());
        gt::platform::GpuGe gpu(guest, &window, {.pictures_per_second = 240});
        GeState s;
        s.fb_addr = kFirst;
        s.fb_stride = 512;
        s.depth_addr = kDepth;
        const auto fill = [&](uint32_t rgba) {
            uint32_t w = 0, h = 0;
            gpu.begin_frame(kFirst, 512, PixelFormat::Rgba8888);
            gpu.set_state(s);
            gpu.clear({.color = true, .alpha = true, .rgba = rgba});
            (void)gpu.read_framebuffer(kFirst, PixelFormat::Rgba8888, w, h);
        };
        for (int i = 0; i < 5; ++i) {
            fill(0xFF000000u);
            SDL_Delay(20);
            fill(0xFFFFFFFFu);
            gpu.clear({.color = true, .alpha = true, .rgba = 0xFFFFFFFFu});
            gpu.present(kFirst, 512, PixelFormat::Rgba8888);
            SDL_Delay(20);
        }
        shows = gpu.pictures().first > 10;
    } catch (const std::runtime_error &e) {
        std::printf("platform_tests: pictures on display not tested: %s\n", e.what());
    }
    SDL_unsetenv_unsafe("GT_PICTURE_LOG");
    if (shows) {
        std::ifstream in(log + ".rgba", std::ios::binary);
        const std::vector<char> px{std::istreambuf_iterator<char>(in), {}};
        size_t black = 0;
        for (size_t i = 0; i + 4 <= px.size(); i += 240 * 136 * 4) black += px[i] == 0;
        check(!px.empty() && black == 0, "a picture that is being drawn is not shown");
    }
    std::filesystem::remove(log);
    std::filesystem::remove(log + ".rgba");
}

// The last game frame is drawn again while the next one is made, which may already have replaced its textures.
void test_textures_drawn_again() {
    using namespace gt::ge;
    constexpr uint32_t kFirst = 0x04000000;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    std::unique_ptr<gt::platform::GpuGe> gpu;
    try {
        gpu = std::make_unique<gt::platform::GpuGe>(guest, nullptr, gt::platform::GpuGe::Options{.pictures_per_second = 240});
    } catch (const std::runtime_error &e) {
        std::printf("platform_tests: textures not tested: %s\n", e.what());
        return;
    }
    const auto picture = [&](uint32_t rgba) {
        const std::vector<uint32_t> px(64, rgba);
        const TextureLevel level{reinterpret_cast<const uint8_t *>(px.data()), 8, 8};
        return gpu->upload_texture({&level, 1, 0, 0});
    };
    const auto draw = [&](TextureHandle texture) {
        GeState s;
        s.fb_addr = kFirst;
        s.fb_stride = 512;
        s.texture_enable = true;
        s.texture = texture;
        s.tex_func = 3;
        GeVertex corner[2]{};
        for (GeVertex &v : corner) v.through = true;
        corner[1].x16 = 480 * 16;
        corner[1].y16 = 272 * 16;
        gpu->begin_frame(kFirst, 512, PixelFormat::Rgba8888);
        gpu->set_state(s);
        gpu->draw_ge(Primitive::Sprites, corner, 2);
    };
    const TextureHandle red = picture(0xFF0000FFu);
    for (int i = 0; i < 3; ++i) {  // the first takes over what guest memory holds: it cannot be drawn again
        draw(red);
        gpu->present(kFirst, 512, PixelFormat::Rgba8888);
    }
    gpu->release_texture(red);
    uint32_t w = 0, h = 0;
    for (int i = 0; i < 4; ++i) {  // more submits than frames wait their turn
        draw(picture(0xFF00FF00u));
        (void)gpu->read_framebuffer(kFirst, PixelFormat::Rgba8888, w, h);
    }
    gt::platform::GpuGe::Between b;
    const std::vector<uint32_t> again = gpu->read_between(1.0f, b);
    check(!again.empty() && (again[136 * 480 + 240] & 0xFFFFFFu) == 0xFFu, "a frame that is drawn again keeps its textures");
}

std::vector<uint8_t> test_file(const char *name) {
    std::ifstream in(std::string(GT_REPO_ROOT "/runtime/mod/tests/data/") + name, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

// The parts of a car's file as they are drawn, and its shadow, blur and damaged files.
void test_car_model() {
    using gt::platform::CarModel;
    std::string why;
    const auto car = gt::platform::make_car_model(test_file("box.gtcar"), {}, why);
    check(car != nullptr && why.empty(), "the test car is read");
    if (car == nullptr) return;
    check(car->triangles[0] > car->triangles[1] && car->triangles[1] > 0 && car->triangles[2] == 0, "it has two levels of detail");
    check(car->interior && std::fabs(car->turns[CarModel::kFrontLeft].pivot[0] - 0.75f) < 1e-4f, "its interior and its wheels are found");
    for (uint32_t w = 0; w < 4; ++w) {
        float far = 0, lit = 0;
        for (uint32_t i = 0; i < car->blurs[w].indices; ++i) {
            const auto &v = car->vertices[car->indices[car->blurs[w].first_index + i]];
            far = std::max(far, std::hypot(v.position[1], v.position[2]));
            lit = std::max(lit, v.tangent[0]);
            check(v.position[0] * (w % 2 == 0 ? 1.0f : -1.0f) > 0.0f, "the blur of a wheel is on its outside");
        }
        check(std::fabs(far - 0.32f) < 0.01f && lit > 0.015f && lit < 0.025f, "it is as large as the wheel and has its colour");
    }
    // Below the car it is dark, past its ends it is not.
    float middle = 0, edge = 0;
    for (uint32_t i = 0; i < car->under.indices; ++i) {
        const auto &v = car->vertices[car->indices[car->under.first_index + i]];
        if (std::hypot(v.position[0], v.position[2]) < 0.2f) middle = std::max(middle, v.uv[0]);
        if (std::fabs(v.position[2]) > 2.3f) edge = std::max(edge, v.uv[0]);
    }
    check(middle > 0.8f && edge < 0.3f, "the ground is dark under the car alone");
    // The needle stands at the end of its dial, the steering wheel is straight, and a wheel is where the game's is.
    gt::ge::CarMark mark;
    mark.body = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    for (auto &turn : mark.turn) turn = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    mark.rise[1] = 0.05f;
    mark.speed = 400;
    float m[3][4];
    gt::platform::place_part(mark, *car, CarModel::kSpeed, m);
    check(std::fabs(m[0][0] - std::cos(4.5f)) < 1e-4f && std::fabs(m[1][0] - std::sin(4.5f)) < 1e-4f && std::fabs(m[1][3] - 0.92f) < 1e-4f,
          "a needle turns around its axis and stops at its end");
    gt::platform::place_part(mark, *car, CarModel::kSteeringWheel, m);
    check(std::fabs(m[0][0] - 1) < 1e-3f, "the steering wheel is straight when the wheels are");
    gt::platform::place_part(mark, *car, CarModel::kFrontRight, m);
    check(std::fabs(m[1][3] - 0.37f) < 1e-4f, "a wheel moves up in the car");

    const std::vector<uint8_t> design = test_file("box.1.gtpaint");
    const auto painted = gt::platform::make_car_model(test_file("box.gtcar"), design, why);
    check(painted != nullptr && painted->used[0][0] == 3 && painted->pictures[3].is.width == 64, "a paint design takes the place of the paint's picture");
    std::vector<uint8_t> cut = test_file("box.gtcar");
    cut.resize(cut.size() / 2);
    check(gt::platform::make_car_model(cut, {}, why) == nullptr && !why.empty(), "a damaged car is refused, with a reason");
    why.clear();
    check(gt::platform::make_car_model(test_file("box.gtcar"), {design.begin(), design.end() - 100}, why) == nullptr && !why.empty(), "so is one with a damaged design");
    // A mirror ball that is white at its top: rougher sizes keep it so, and the corners outside of it are not dark.
    std::vector<uint8_t> ball(8 * 8 / 2);
    for (size_t block = 0; block < 4; ++block) std::fill_n(ball.begin() + static_cast<long>(block * 8) + 4, 4, block < 2 ? uint8_t{0xFF} : uint8_t{0});
    const auto sizes = gt::platform::reflection_sizes(ball.data(), 8);
    check(sizes.size() == 4 && sizes[3].size() == 1 && sizes[0].size() == 64, "a reflection has every size down to one pixel");
}

// A car of the game between two marks of the list gives way to its own model, in a mirror too; without one, and after
// the marks, the game's drawing stays.
void test_own_car() {
    using namespace gt::ge;
    constexpr uint32_t kFrame = 0x04000000, kVertices = 0x08000000;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    std::unique_ptr<gt::platform::GpuGe> gpu;
    try {
        gpu = std::make_unique<gt::platform::GpuGe>(guest, nullptr, gt::platform::GpuGe::Options{});
    } catch (const std::runtime_error &e) {
        std::printf("platform_tests: cars not tested: %s\n", e.what());
        return;
    }
    // The game's car is a triangle over the middle of the picture, what it draws next one over the left half.
    const float triangles[2][9] = {{-9, -9, -8, 9, -9, -8, 0, 12, -8}, {-9, -9, -8, -0.2f, -9, -8, -0.2f, 12, -8}};
    std::memcpy(ram.data(), triangles, sizeof triangles);
    std::string why;
    const auto model = gt::platform::make_car_model(test_file("box.gtcar"), {}, why);
    CarMark mark;
    mark.car = 1;
    mark.model = gpu->add_car(model, why);
    if (mark.model == 0) {
        std::printf("platform_tests: cars not tested: %s\n", why.c_str());
        return;
    }
    mark.reflects = {0.4f, 0.4f, 0.4f};
    for (auto &turn : mark.turn) turn = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    GeEngine engine(guest);
    engine.set_backend(gpu.get());
    engine.car_mark = [&](uint32_t number) { return number == 1 ? &mark : nullptr; };
    const auto word = [&](uint32_t op, uint32_t data) { engine.execute(op << 24 | (data & 0xFFFFFFu)); };
    const auto number = [&](uint32_t op, float v) { word(op, std::bit_cast<uint32_t>(v) >> 8); };
    const auto matrix = [&](uint32_t op, std::initializer_list<float> m) {
        word(op, 0);
        for (const float v : m) number(op + 1, v);
    };
    // A lamp beside the camera, where the nose does not mirror it: a side seen from inside is dark. The colour in the middle and in the left half, with the car's matrix scaled sideways by `side`.
    float ahead = 1;     // -1: it is seen from behind
    uint32_t depth = 0;  // 1: what is near hides what is far, by the depth
    uint32_t sky = 0x707070;
    const auto picture = [&](uint32_t marked, float side) {
        mark.body = {side * ahead, 0, 0, 0, 0, 1, 0, 0, 0, 0, ahead, 0, 0, -0.45f, -5, 1};  // it looks at the camera, its nose in the middle
        word(0x9C, kFrame), word(0x9D, 0x040200), word(0xD2, 3), word(0x9E, 0x110000), word(0x9F, 0x040200);
        word(0xD4, 0), word(0xD5, 271 << 10 | 479), word(0x15, 0), word(0x16, 271 << 10 | 479);
        number(0x42, 240), number(0x43, -136), number(0x44, -32767), number(0x45, 2048), number(0x46, 2048), number(0x47, 32767);
        word(0x4C, (2048 - 240) << 4), word(0x4D, (2048 - 136) << 4), word(0xD6, 0), word(0xD7, 65535);
        matrix(0x3A, {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0});
        matrix(0x3C, {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0});
        matrix(0x3E, {1, 0, 0, 0, 0, 1.76f, 0, 0, 0, 0, -1.02f, -1, 0, 0, -1.01f, 0});
        word(0x18, 1), word(0x5F, 0), number(0x63, 1), number(0x64, 0), number(0x65, 1), word(0x8F, 0), word(0x90, sky), word(0x23, depth), word(0xDE, 7), word(0xE7, 0), word(0x50, 1), word(0x58, 0xFF);
        gpu->begin_frame(kFrame, 512, PixelFormat::Rgba8888);
        gpu->clear({.color = true, .alpha = true, .depth = true});
        word(0x10, 0x080000), word(0x01, kVertices & 0xFFFFFFu), word(0x12, 3 << 7);
        word(0x11, marked);
        word(0x55, 0x00FF00);
        word(0x04, 3 << 16 | 3);
        word(0x11, 0);
        word(0x55, 0xFF0000);
        word(0x04, 3 << 16 | 3);
        engine.flush();
        uint32_t w = 0, h = 0;
        const std::vector<uint32_t> px = gpu->read_framebuffer(kFrame, PixelFormat::Rgba8888, w, h);
        struct Colours {
            uint32_t car, glass, after, head, tail, brake;  // the lamps: head from ahead, the two others from behind
        };
        const auto at = [&](uint32_t x, uint32_t y) { return px[y * w + x] & 0xFFFFFFu; };
        return Colours{at(245, 130), at(230, 110), at(80, 200), at(288, 124), at(288, 120), at(288, 128)};
    };
    const auto red = [](uint32_t c) { return (c & 255u) > 120 && (c >> 8 & 255u) < 110 && c >> 16 < 110; };
    const auto early = picture(1, 1), own = picture(1, 1), mirrored = picture(1, -1), game = picture(2, 1);
    check(early.car == 0 && early.after == 0xFF0000u, "until it is on the card there is no car, not the game's either");
    check(red(own.car), "a car's own model is drawn in place of the game's");
    check(red(mirrored.car), "a mirror shows the same sides of it");
    check(own.after == 0xFF0000u && game.after == 0xFF0000u, "what the game draws after the car stays");
    check(game.car == 0x00FF00u, "a car without a model of its own is the game's");
    check(own.glass != 0xFF0000u && own.glass >> 16 > 90, "what is drawn behind it later is seen through its glass");
    mark.colour = 1;
    const auto blue = picture(1, 1).car;
    check(blue >> 16 > (blue & 255u) + 40, "it has the colour that was chosen");
    mark.colour = 200;
    check(picture(1, 1).car == blue, "a colour it does not have is its last one");

    // Its lamps. All of this car's have the same glow, so what tells them apart is what is on.
    depth = 1;
    sky = 0x202020;
    const auto bright = [](uint32_t c) { return static_cast<int>((c & 255u) + (c >> 8 & 255u) + (c >> 16)); };
    const auto lit = [&](float night, bool brake) {
        mark.night = night;
        mark.brake = brake;
        return picture(1, 1);
    };
    const int day_head = bright(lit(0, false).head), dusk_head = bright(lit(0.1f, false).head), night_head = bright(lit(1, false).head);
    check(night_head > 700 && dusk_head > day_head + 20 && night_head > dusk_head + 20, "head lights come on as it gets dark");
    ahead = -1;
    const auto day = lit(0, false), night = lit(1, false), day_brake = lit(0, true), night_brake = lit(1, true);
    check(bright(night.tail) > bright(day.tail) + 60 && bright(night.tail) + 100 < bright(night_brake.brake), "tail lights shine at night, less than a brake light");
    check(night.brake == day.brake && day_brake.tail == day.tail, "a brake light is out until the car brakes, and a tail light by day");
    check(bright(day_brake.brake) > 700 && night_brake.brake == day_brake.brake && night_brake.tail == night.tail, "it brakes at night as by day");
    // A model without brake lights brakes with its tail lights.
    auto plain = std::make_shared<gt::platform::CarModel>(*model);
    std::erase_if(plain->draws, [](const auto &d) { return d.lamp == gt::platform::CarModel::kBrake; });
    const uint32_t whole = mark.model;
    // With a weak glow the brake light is still the one that is seen.
    auto weak = std::make_shared<gt::platform::CarModel>(*model);
    for (auto &material : weak->materials)
        for (float &glow : material.glow) glow *= 0.025f;  // 4 to 0.1
    mark.model = gpu->add_car(weak, why);
    (void)picture(1, 1);
    const auto out = lit(0, false), faint = lit(1, true);
    check(bright(faint.tail) > bright(out.tail) + 6 && 2 * (bright(faint.tail) - bright(out.tail)) < bright(faint.brake) - bright(out.brake),
          "a weak tail light stays far behind a brake light that is as weak");
    gpu->drop_car(std::exchange(mark.model, gpu->add_car(plain, why)));
    (void)picture(1, 1);
    check(lit(0, true).tail == day_brake.brake && lit(1, true).tail == day_brake.brake && lit(1, false).tail == night.tail,
          "one without brake lights brakes with its tail lights, at night too");
    gpu->drop_car(std::exchange(mark.model, whole));
    ahead = 1;
    gpu->drop_car(mark.model);
    for (int i = 0; i < 12; ++i) (void)picture(1, 1);
    check(picture(1, 1).car == 0 && picture(2, 1).car == 0x00FF00u, "a car given back is drawn no more");
}

// A car of the game, drawn as it does: its paint, over that its shine where the depth is equal, then a window, a flame and,
// after the mark's end, something else. Modern light takes both drawings of the paint in one, from the first picture on.
void test_games_car_light() {
    using namespace gt::ge;
    constexpr uint32_t kFrame = 0x04000000, kVertices = 0x08000000, kWidth = 480;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    struct Lit {
        float normal[3], place[3];
    };
    struct Shine {
        uint16_t colour, unused;
        float normal[3], place[3];
    };
    // Four walls of two strips each: paint that shines, paint the car hides, paint without a second drawing, a window.
    constexpr uint32_t kCorners = 4, kShineAt = 0x1000, kFlameAt = 0x2000, kLater = 0x3000;
    const auto wall = [&](uint32_t number, float x0, float x1, uint16_t shine) {
        for (uint32_t i = 0; i < kCorners; ++i) {
            const Lit v{{0, 0, 1}, {i < 2 ? x0 : x1, (i & 1u) != 0 ? 4.0f : -4.0f, -8}};
            std::memcpy(ram.data() + (number * kCorners + i) * sizeof v, &v, sizeof v);
            const Shine s{shine, 0, {0, 0, 1}, {v.place[0], v.place[1], v.place[2]}};
            std::memcpy(ram.data() + kShineAt + (number * kCorners + i) * sizeof s, &s, sizeof s);
        }
    };
    const auto grey = [](uint32_t c) { return static_cast<uint16_t>(c >> 3 | (c >> 2) << 5 | (c >> 3) << 11); };
    wall(0, -8, -5, grey(128)), wall(1, -5, -2, grey(4)), wall(2, -2, 1, 0), wall(3, 1, 4, grey(128));
    const float flame[2][9] = {{4.5f, -4, -7, 7.5f, -4, -7, 6, 4, -7}, {-8, 2, -7, 8, 2, -7, 0, 2.6f, -7}};
    std::memcpy(ram.data() + kFlameAt, flame[0], sizeof flame[0]);
    std::memcpy(ram.data() + kLater, flame[1], sizeof flame[1]);

    struct Game {
        std::unique_ptr<gt::platform::GpuGe> gpu;
        std::unique_ptr<GeEngine> engine;
        CarMark mark;
    };
    const auto start = [&](uint32_t scale) {
        auto g = std::make_unique<Game>();
        g->gpu = std::make_unique<gt::platform::GpuGe>(guest, nullptr, gt::platform::GpuGe::Options{.scale = scale});
        g->engine = std::make_unique<GeEngine>(guest);
        g->engine->set_backend(g->gpu.get());
        g->mark.car = 1;
        g->mark.model = CarMark::kGames;
        g->mark.body = {-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, -1, 0, 0, 0, -8, 1};
        g->mark.reflects = {0.5f, 0.5f, 0.5f};
        g->engine->car_mark = [m = &g->mark](uint32_t number) { return number == 1 ? m : nullptr; };
        return g;
    };
    uint32_t light = 0x707070, around = 0x004000;  // of the sun, and on what is mirrored
    const auto picture = [&](Game &g, uint32_t marked, bool modern) {
        g.mark.modern = modern;
        GeEngine &engine = *g.engine;
        const auto word = [&](uint32_t op, uint32_t data) { engine.execute(op << 24 | (data & 0xFFFFFFu)); };
        const auto number = [&](uint32_t op, float v) { word(op, std::bit_cast<uint32_t>(v) >> 8); };
        const auto matrix = [&](uint32_t op, std::initializer_list<float> m) {
            word(op, 0);
            for (const float v : m) number(op + 1, v);
        };
        const auto strip = [&](uint32_t address, uint32_t type, uint32_t prim, uint32_t count) {
            word(0x01, address & 0xFFFFFFu), word(0x12, type), word(0x04, prim << 16 | count);
        };
        word(0x9C, kFrame), word(0x9D, 0x040200), word(0xD2, 3), word(0x9E, 0x110000), word(0x9F, 0x040200);
        word(0xD4, 0), word(0xD5, 271 << 10 | 479), word(0x15, 0), word(0x16, 271 << 10 | 479);
        number(0x42, 240), number(0x43, -136), number(0x44, 32767.5f), number(0x45, 2048), number(0x46, 2048), number(0x47, 32767.5f);
        word(0x4C, (2048 - 240) << 4), word(0x4D, (2048 - 136) << 4), word(0xD6, 0), word(0xD7, 65535);
        matrix(0x3A, {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0});
        matrix(0x3C, {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0});
        matrix(0x3E, {1, 0, 0, 0, 0, 1.76f, 0, 0, 0, 0, -1.02f, -1, 0, 0, -1.01f, 0});
        word(0x18, 1), word(0x5F, 0), number(0x63, 0.3f), number(0x64, 0.5f), number(0x65, 1), word(0x8F, 0x202020), word(0x90, light), word(0x91, 0);
        word(0x23, 1), word(0xDE, 5), word(0xE7, 0), word(0x50, 1), word(0x58, 0xFF), word(0x5C, 0), word(0x5D, 0xFF), word(0x21, 0), word(0xC0, 0), word(0x53, 0);
        g.gpu->begin_frame(kFrame, 512, PixelFormat::Rgba8888);
        g.gpu->clear({.color = true, .alpha = true, .depth = true, .rgba = 0xFF804000, .depth_value = 1.0f});
        word(0x10, 0x080000);
        constexpr uint32_t kPaint = 3 << 5 | 3 << 7, kSecond = kPaint | 4 << 2;
        word(0x11, marked);
        word(0x17, 1), word(0x55, 0x2020C0), word(0x56, 0x2020C0), word(0x54, 0);  // red
        for (uint32_t w = 0; w < 3; ++w) strip(kVertices + w * kCorners * sizeof(Lit), kPaint, 4, kCorners);
        // Its shine: green, so that it is seen, and from no lamp, as in the game.
        const auto second = [&](uint32_t w) { strip(kVertices + kShineAt + w * kCorners * sizeof(Shine), kSecond, 4, kCorners); };
        word(0x18, 0), word(0x5C, around);
        word(0x21, 1), word(0xDF, 0xA2), word(0xE1, 0xFFFFFF), word(0xE7, 1), word(0xDE, 2), word(0xC0, 2), word(0x53, 7);
        second(0), second(1);
        word(0x18, 1), word(0x5C, 0), word(0xDF, 0x76), word(0xE7, 0), word(0xDE, 5), word(0xC0, 0), word(0x53, 0);
        word(0x55, 0x101010), word(0x56, 0x101010), word(0x58, 0x30);
        strip(kVertices + 3 * kCorners * sizeof(Lit), kPaint, 4, kCorners);
        word(0x18, 0), word(0x5C, around), word(0xDF, 0xA2), word(0xE7, 1), word(0xDE, 2), word(0xC0, 2), word(0x53, 7), word(0x58, 0xFF);
        second(3);
        word(0x18, 1), word(0x5C, 0), word(0x17, 0), word(0xDE, 5), word(0xE7, 0), word(0xC0, 0), word(0x53, 0), word(0x55, 0x404040);
        strip(kVertices + kFlameAt, 3 << 7, 3, 3);  // light that is added
        word(0x11, 0);
        word(0x21, 0), word(0x55, 0xFF0000);
        strip(kVertices + kLater, 3 << 7, 3, 3);
        engine.flush();
        uint32_t w = 0, h = 0;
        auto px = g.gpu->read_framebuffer(kFrame, PixelFormat::Rgba8888, w, h);
        g.gpu->present(kFrame, 512, PixelFormat::Rgba8888);
        return px;
    };
    std::unique_ptr<Game> game;
    try {
        game = start(1);
    } catch (const std::runtime_error &e) {
        std::printf("platform_tests: the light on the game's cars not tested: %s\n", e.what());
        return;
    }
    (void)picture(*game, 0, false);
    // Places in the middle of each wall, of the flame, and between them.
    const auto x_of = [](float x) { return static_cast<uint32_t>(240 + x / 8 * 240); };
    const auto at = [&](const std::vector<uint32_t> &px, float x) { return px[136 * kWidth + x_of(x)] & 0xFFFFFFu; };
    const auto red = [](uint32_t c) { return static_cast<int>(c & 255u); };
    const auto green = [](uint32_t c) { return static_cast<int>(c >> 8 & 255u); };

    for (const uint32_t scale : {1u, 3u}) {
        const auto one = start(scale);
        (void)picture(*one, 0, false);  // the first one wipes another depth buffer than it draws with
        const auto none = picture(*one, 0, false), original = picture(*one, 1, false);
        check(none == original && original == picture(*one, 1, false), "with original light a marked car is byte for byte what the game draws");
    }
    const auto original = picture(*game, 0, false), first = picture(*game, 1, true), second = picture(*game, 1, true);
    check(first == second, "modern light is all there in the first picture of a car");
    check(3 * green(at(original, -6.5f)) > red(at(original, -6.5f)) && 3 * green(at(first, -6.5f)) < red(at(first, -6.5f)), "the game's own shine is left out of it");
    check(red(at(first, -6.5f)) > green(at(first, -6.5f)) + 60 && red(at(first, -0.5f)) > green(at(first, -0.5f)) + 60, "a red car stays red");
    check(at(first, 2.5f) != at(original, 2.5f) && green(at(first, 2.5f)) > 25, "a window shows what is behind it");
    check(at(first, 6) == at(original, 6), "light that is added stays the game's");
    check(first[66 * kWidth + 240] == original[66 * kWidth + 240], "so does what is drawn after the car");
    around = 0xC0C0C0;
    const auto bright = picture(*game, 1, true);
    check(red(at(bright, -6.5f)) > red(at(first, -6.5f)) + 10 && red(at(bright, -6.5f)) > red(at(bright, -3.5f)) + 10, "bright surroundings show in the paint, but not where the car hides them");
    around = 0x004000;
    light = 0x080808;
    const auto night = picture(*game, 1, true);
    check(red(at(night, -6.5f)) + 40 < red(at(first, -6.5f)), "it is darker when the sun is gone");
    light = 0x707070;
    check(picture(*game, 1, false) == original, "and back in original light it is the game's again");

    // First seen in a view without its shine: the next picture with it has the shine all the same.
    const auto other = start(1);
    (void)picture(*other, 0, false);
    std::vector<uint8_t> hidden(ram.begin() + kShineAt, ram.begin() + kFlameAt);
    std::fill(ram.begin() + kShineAt, ram.begin() + kFlameAt, uint8_t{0});
    (void)picture(*other, 1, true);
    std::copy(hidden.begin(), hidden.end(), ram.begin() + kShineAt);
    (void)picture(*other, 1, true);
    check(picture(*other, 1, true) == first, "a car first seen without its shine gets it later");
}

// A drawing of four times the size that covers 10x8 of the game's 16x8 texture: red, then white at half alpha.
void test_drawing() {
    using namespace gt::ge;
    constexpr uint32_t kFrame = 0x04000000, kWidth = 40, kHeight = 32;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    std::unique_ptr<gt::platform::GpuGe> gpu;
    try {
        gpu = std::make_unique<gt::platform::GpuGe>(guest, nullptr, gt::platform::GpuGe::Options{});
    } catch (const std::runtime_error &e) {
        std::printf("platform_tests: drawings not tested: %s\n", e.what());
        return;
    }
    std::vector<uint32_t> px(kWidth * kHeight);
    for (uint32_t i = 0; i < px.size(); ++i) px[i] = i % kWidth < kWidth / 2 ? 0xFF0000FFu : 0x80808080u;
    const TextureLevel level{reinterpret_cast<const uint8_t *>(px.data()), kWidth, kHeight};
    TextureUpload up{&level, 1, 0, 0};
    up.hd = up.drawing = true;
    up.share_u = 10.0f / 16.0f;

    std::fill(vram.begin(), vram.end(), uint8_t{0xFF});  // a white screen shows a dark fringe
    GeState s;
    s.fb_addr = kFrame;
    s.fb_stride = 512;
    s.texture_enable = true;
    s.texture = gpu->upload_texture(up);
    s.tex_func = 3;
    s.tex_use_alpha = true;
    s.blend_enable = true;
    s.blend_src = 2;
    s.blend_dst = 3;
    GeVertex corner[2]{};
    for (GeVertex &v : corner) v.through = true;
    corner[1].x16 = 160 * 16;
    corner[1].y16 = 128 * 16;
    corner[1].s_raw = 10.0f / 16.0f;
    corner[1].t_raw = 1.0f;
    gpu->begin_frame(kFrame, 512, PixelFormat::Rgba8888);
    gpu->set_state(s);
    gpu->draw_ge(Primitive::Sprites, corner, 2);
    uint32_t w = 0, h = 0;
    const std::vector<uint32_t> out = gpu->read_framebuffer(kFrame, PixelFormat::Rgba8888, w, h);
    const auto at = [&](uint32_t x) { return out[64 * w + x] & 0xFFFFFFu; };
    check(out.size() >= size_t{128} * w && w >= 162, "the frame with a drawing is read");
    check(at(1) == 0xFFu && at(77) == 0xFFu, "a drawing starts where the game's picture does, and red does not run in from its end");
    check(at(82) == 0xFFFFFFu && at(120) == 0xFFFFFFu, "the half-transparent part has no dark fringe");
    const uint32_t before = at(79) >> 8 & 255u, after = at(80) >> 8 & 255u;
    check(before < 128 && after > 128, "the edge inside a drawing is where the game's texture has it");
    check(at(159) == 0xFFFFFFu && at(161) == 0xFFFFFFu, "a drawing ends without its first column");
}

// A BC7 texture of the HD tracks store: one colour a block (mode 5, all pixels the first end), and rows of four.
void test_bc7_tracks() {
    using namespace gt::ge;
    constexpr uint32_t kFrame = 0x04000000;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    std::unique_ptr<gt::platform::GpuGe> gpu;
    try {
        gpu = std::make_unique<gt::platform::GpuGe>(guest, nullptr, gt::platform::GpuGe::Options{});
    } catch (const std::runtime_error &e) {
        std::printf("platform_tests: BC7 not tested: %s\n", e.what());
        return;
    }
    if (!gpu->takes_bc7()) {
        std::printf("platform_tests: BC7 not tested: the card cannot read it\n");
        return;
    }
    check(gpu->video_memory() > 0, "the card reports its memory");
    const auto solid = [](uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
        std::array<uint8_t, 16> block{};
        size_t at = 5;  // mode 5: five zeros and a one, two bits of rotation
        const auto bits = [&](uint32_t value, int count) {
            for (int i = 0; i < count; ++i, ++at) block[at / 8] |= static_cast<uint8_t>((value >> i & 1u) << (at % 8));
        };
        bits(1, 1), bits(0, 2);
        bits(r >> 1, 7), bits(r >> 1, 7), bits(g >> 1, 7), bits(g >> 1, 7), bits(b >> 1, 7), bits(b >> 1, 7);
        bits(a, 8), bits(a, 8);
        return block;
    };
    const auto red = solid(255, 0, 0, 255), blue = solid(0, 0, 255, 255);
    std::array<uint8_t, 64> blocks{};  // 8x8: two block rows, red above blue
    for (size_t x = 0; x < 2; ++x) {
        std::copy(red.begin(), red.end(), blocks.begin() + static_cast<ptrdiff_t>(x * 16));
        std::copy(blue.begin(), blue.end(), blocks.begin() + static_cast<ptrdiff_t>((2 + x) * 16));
    }
    const auto draw = [&](TextureHandle tex, std::vector<uint32_t> &px) {
        std::fill(vram.begin(), vram.end(), uint8_t{0xFF});
        GeState s;
        s.fb_addr = kFrame;
        s.fb_stride = 512;
        s.texture_enable = true;
        s.texture = tex;
        s.tex_func = 3;
        GeVertex corner[2]{};
        for (GeVertex &v : corner) v.through = true;
        corner[1].x16 = 16 * 16;
        corner[1].y16 = 16 * 16;
        corner[1].s_raw = 1.0f;
        corner[1].t_raw = 1.0f;
        gpu->begin_frame(kFrame, 512, PixelFormat::Rgba8888);
        gpu->set_state(s);
        gpu->draw_ge(Primitive::Sprites, corner, 2);
        uint32_t w = 0, h = 0;
        px = gpu->read_framebuffer(kFrame, PixelFormat::Rgba8888, w, h);
        return w;
    };
    const auto rgb = [](const std::vector<uint32_t> &p, uint32_t w, uint32_t x, uint32_t y) { return p[size_t{y} * w + x] & 0xFFFFFFu; };
    TextureLevel level{blocks.data(), 8, 8};
    TextureUpload up{&level, 1};
    up.hd = up.bc7 = true;
    const TextureHandle whole = gpu->upload_texture(up);
    check(whole != kNoTexture, "a BC7 texture is uploaded");
    std::vector<uint32_t> px;
    uint32_t w = draw(whole, px);
    check(px.size() >= size_t{13} * w, "the frame with a BC7 texture is read");
    check(rgb(px, w, 8, 4) == 0x0000FFu && rgb(px, w, 8, 12) == 0xFF0000u, "its two halves show their colours");
    TextureLevel empty{nullptr, 8, 8};
    TextureUpload sliced{&empty, 1};
    sliced.hd = sliced.bc7 = true;
    const TextureHandle rows = gpu->upload_texture(sliced);
    check(rows != kNoTexture, "a BC7 texture without pixels is created");
    gpu->upload_rows(rows, 0, 0, TextureLevel{blocks.data(), 8, 4});
    gpu->upload_rows(rows, 0, 4, TextureLevel{blocks.data() + 32, 8, 4});
    px.clear();
    w = draw(rows, px);
    check(px.size() >= size_t{13} * w && rgb(px, w, 8, 4) == 0x0000FFu && rgb(px, w, 8, 12) == 0xFF0000u,
          "rows of four go where they belong");
    gpu->release_texture(whole);
    gpu->release_texture(rows);
}

// The game's TEXLEVEL bias in mode 0 is kept for HD pictures: an 8x8 pack picture at 1:1 samples level 2 with bias 32.
void test_hd_lod_bias() {
    using namespace gt::ge;
    constexpr uint32_t kFrame = 0x04000000;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    std::unique_ptr<gt::platform::GpuGe> gpu;
    try {
        gpu = std::make_unique<gt::platform::GpuGe>(guest, nullptr, gt::platform::GpuGe::Options{});
    } catch (const std::runtime_error &e) {
        std::printf("platform_tests: HD level bias not tested: %s\n", e.what());
        return;
    }
    std::array<uint32_t, 64> red, green, blue, white;
    red.fill(0xFF0000FFu), green.fill(0xFF00FF00u), blue.fill(0xFFFF0000u), white.fill(0xFFFFFFFFu);
    const TextureLevel levels[4] = {{reinterpret_cast<const uint8_t *>(red.data()), 8, 8},
                                    {reinterpret_cast<const uint8_t *>(green.data()), 4, 4},
                                    {reinterpret_cast<const uint8_t *>(blue.data()), 2, 2},
                                    {reinterpret_cast<const uint8_t *>(white.data()), 1, 1}};
    TextureUpload up{levels, 4};
    up.hd = true;
    const TextureHandle tex = gpu->upload_texture(up);
    check(tex != kNoTexture, "an HD chain is uploaded");
    const auto draw = [&](uint32_t level_word) {
        std::fill(vram.begin(), vram.end(), uint8_t{0xFF});
        GeState s;
        s.fb_addr = kFrame;
        s.fb_stride = 512;
        s.texture_enable = true;
        s.texture = tex;
        s.tex_func = 3;
        s.tex_level_word = level_word;
        GeVertex corner[2]{};
        for (GeVertex &v : corner) v.through = true;
        corner[1].x16 = 8 * 16;
        corner[1].y16 = 8 * 16;
        corner[1].s_raw = 1.0f;
        corner[1].t_raw = 1.0f;
        gpu->begin_frame(kFrame, 512, PixelFormat::Rgba8888);
        gpu->set_state(s);
        gpu->draw_ge(Primitive::Sprites, corner, 2);
        uint32_t w = 0, h = 0;
        const auto px = gpu->read_framebuffer(kFrame, PixelFormat::Rgba8888, w, h);
        return px.size() > size_t{4} * w + 4 ? px[size_t{4} * w + 4] & 0xFFFFFFu : 0u;
    };
    check(draw(0) == 0x0000FFu, "without a bias the top size is sampled");
    check(draw(32u << 16) == 0xFF0000u, "the game's level bias moves an HD picture down its sizes");
    gpu->release_texture(tex);
}

// The primitives of a draw, each as the numbers of its vertices in the order that gives its winding.
std::vector<std::array<uint32_t, 3>> primitives(gt::ge::Primitive prim, const gt::ge::GeVertex *v, uint32_t count) {
    using P = gt::ge::Primitive;
    std::vector<std::array<uint32_t, 3>> out;
    const auto n = [&](uint32_t i) { return v[i].rgba; };
    if (prim == P::Points)
        for (uint32_t i = 0; i < count; ++i) out.push_back({n(i)});
    else if (prim == P::Lines || prim == P::Sprites)
        for (uint32_t i = 0; i + 1 < count; i += 2) out.push_back({n(i), n(i + 1)});
    else if (prim == P::LineStrip)
        for (uint32_t i = 0; i + 1 < count; ++i) out.push_back({n(i), n(i + 1)});
    else if (prim == P::Triangles)
        for (uint32_t i = 0; i + 2 < count; i += 3) out.push_back({n(i), n(i + 1), n(i + 2)});
    else if (prim == P::TriangleStrip)
        for (uint32_t i = 2; i < count; ++i) out.push_back((i & 1u) != 0 ? std::array{n(i - 1), n(i - 2), n(i)} : std::array{n(i - 2), n(i - 1), n(i)});
    else
        for (uint32_t i = 2; i < count; ++i) out.push_back({n(0), n(i - 1), n(i)});
    return out;
}

void test_draw_parts() {
    using P = gt::ge::Primitive;
    std::vector<gt::ge::GeVertex> v(80);
    for (uint32_t i = 0; i < v.size(); ++i) v[i].rgba = i;
    bool same = true, fits = true;
    for (const P prim : {P::Points, P::Lines, P::LineStrip, P::Triangles, P::TriangleStrip, P::TriangleFan, P::Sprites})
        for (const uint32_t most : {6u, 12u})
            for (uint32_t count = 0; count <= v.size(); ++count) {
                std::vector<std::array<uint32_t, 3>> drawn;
                gt::platform::draw_in_parts(prim, v.data(), count, most, [&](const gt::ge::GeVertex *part, uint32_t size) {
                    fits &= size <= most;
                    const auto more = primitives(prim, part, size);
                    drawn.insert(drawn.end(), more.begin(), more.end());
                });
                same &= drawn == primitives(prim, v.data(), count);
            }
    check(fits, "no part is longer than asked for");
    check(same, "the parts give the primitives of the whole draw, wound as they are");
}

// `count` vertices of a textured 2D strip over the whole picture, as a draw that is decoded.
struct LongStrip final : gt::ge::GeVertexSource {
    gt::ge::VertexLayout layout;
    gt::ge::TransformState transform;
    uint32_t count;
    explicit LongStrip(uint32_t n) : count(n) { layout.through = true; }
    void decode(gt::ge::GeVertex *out) const override {
        for (uint32_t i = 0; i < count; ++i) {
            out[i] = {};
            out[i].through = true;
            out[i].rgba = ~0u;
            out[i].x16 = static_cast<int32_t>(uint64_t{i / 2 * 2} * 480 * 16 / (count - 2));
            out[i].y16 = (i & 1u) != 0 ? 272 * 16 : 0;
        }
    }
    gt::ge::GeRawVertices raw() const override { return {nullptr, nullptr, count, &layout, nullptr, &transform}; }
};

// Draws longer than the frame's buffers: written past their end before, drawn in parts now.
void test_long_draws() {
    using namespace gt::ge;
    constexpr uint32_t kFirst = 0x04000000;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    std::unique_ptr<gt::platform::GpuGe> gpu;
    try {
        gpu = std::make_unique<gt::platform::GpuGe>(guest, nullptr, gt::platform::GpuGe::Options{.scale = 2, .upscale_textures = 1});
    } catch (const std::runtime_error &e) {
        std::printf("platform_tests: long draws not tested: %s\n", e.what());
        return;
    }
    GeState s;
    s.fb_addr = kFirst;
    s.fb_stride = 512;
    const auto lit = [&](uint32_t rows) {
        uint32_t w = 0, h = 0;
        const std::vector<uint32_t> out = gpu->read_framebuffer(kFirst, PixelFormat::Rgba8888, w, h);
        size_t dark = 0;
        for (uint32_t y = 0; y < rows * 2; ++y)
            for (uint32_t x = 0; x < w; ++x) dark += (out[size_t{y} * w + x] & 0xFFFFFFu) != 0xFFFFFFu;
        return dark == 0;
    };
    const auto wipe = [&] {
        gpu->begin_frame(kFirst, 512, PixelFormat::Rgba8888);
        gpu->set_state(s);
        gpu->clear({.color = true, .alpha = true, .rgba = 0xFF000000u});
    };

    // A line through every pixel of 270 rows, to and fro: a segment that is missing leaves its pixel dark.
    std::vector<GeVertex> line;
    for (int y = 0; y < 270; ++y)
        for (int x = 0; x <= 480; ++x) {
            GeVertex v{};
            v.through = true;
            v.rgba = ~0u;
            v.x16 = (y % 2 != 0 ? 480 - x : x) * 16;
            v.y16 = y * 16 + 8;
            line.push_back(v);
        }
    wipe();
    gpu->draw_ge(Primitive::LineStrip, line.data(), static_cast<uint32_t>(line.size()));
    check(lit(270), "a line strip longer than the vertex buffer is drawn whole");

    const std::vector<uint32_t> white(64, ~0u);
    const TextureLevel small{reinterpret_cast<const uint8_t *>(white.data()), 8, 8};
    wipe();
    s.texture_enable = true;
    s.texture = gpu->upload_texture({&small, 1, 0, 0});
    s.tex_func = 3;
    gpu->set_state(s);
    gpu->draw_ge_source(Primitive::TriangleStrip, std::make_unique<LongStrip>(200000).get(), 200000);
    check(lit(272), "a 2D strip with upscaled textures longer than the vertex buffer is drawn whole");

    const std::vector<uint32_t> huge(3000 * 3000, ~0u);
    const TextureLevel big{reinterpret_cast<const uint8_t *>(huge.data()), 3000, 3000};
    check(gpu->upload_texture({&big, 1, 0, 0}) == kNoTexture, "a texture larger than the upload buffer is refused");
}

// The window's own size where the surface has none, and no swapchain at all while there is nothing to show into.
void test_swapchain_size() {
    using gt::platform::WindowSize;
    constexpr WindowSize kNone{UINT32_MAX, UINT32_MAX}, kLeast{1, 1}, kMost{4096, 4096};
    const auto is = [](WindowSize s, uint32_t w, uint32_t h) { return s.width == w && s.height == h; };
    using gt::platform::swapchain_size;
    check(is(swapchain_size({800, 600}, kLeast, kMost, {1024, 768}), 800, 600), "a surface's own size is taken");
    check(is(swapchain_size(kNone, kLeast, kMost, {1024, 768}), 1024, 768), "without one, the window's");
    check(is(swapchain_size(kNone, kLeast, kMost, {8000, 3000}), 4096, 3000), "as far as the surface allows");
    check(is(swapchain_size({0, 0}, {0, 0}, {0, 0}, {1024, 768}), 0, 0), "none for a minimised window of Windows");
    check(is(swapchain_size(kNone, kLeast, kMost, {0, 0}), 0, 0), "none for a window without a size");
}

// A surface of Wayland, and the headless one, never says that the window has another size: the renderers look.
void test_resized_window() {
    using namespace gt::ge;
    constexpr uint32_t kFirst = 0x04000000;
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    const gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    for (const bool software : {false, true}) {
        gt::platform::Window window;
        std::unique_ptr<gt::platform::GpuGe> gpu;
        gt::platform::SdlGeBackend plain;
        try {
            if (!window.create("test", {.internal_scale = 1})) throw std::runtime_error(SDL_GetError());
            if (!software) gpu = std::make_unique<gt::platform::GpuGe>(guest, &window, gt::platform::GpuGe::Options{});
            else if (!plain.init(&window, {.internal_scale = 1})) throw std::runtime_error("no device");
        } catch (const std::runtime_error &e) {
            std::printf("platform_tests: resizing not tested: %s\n", e.what());
            return;
        }
        const std::vector<uint32_t> px(480 * 272, ~0u);
        const auto shows_at_window_size = [&] {
            for (int i = 0; i < 3; ++i) {
                if (gpu) gpu->present(kFirst, 512, PixelFormat::Rgba8888);
                else (void)plain.present_softraster(px.data(), 480, 272);
            }
            const auto size = window.drawable_size();
            const auto shown = gpu ? gpu->swapchain_extent() : plain.swapchain_extent();
            return shown.width == size.width && shown.height == size.height;
        };
        check(shows_at_window_size(), "the picture has the window's size");
        const auto before = window.drawable_size();
        SDL_SetWindowSize(window.handle(), 1600, 900);
        SDL_SyncWindow(window.handle());
        window.pump_events();
        check(window.drawable_size().width != before.width, "the window is resized");
        check(shows_at_window_size(), software ? "the original picture follows a resized window" : "the picture follows a resized window");
    }
}

void test_bindings(const std::filesystem::path &path) {
    using namespace gt;
    input_use_default_controls();
    check(input_binding_text(kCtrlCross) == "Return, Z, PadA", "default cross");
    check(input_binding_text(kCtrlStart) == "P, PadStart", "keyboard start is P");
    check(input_control_text(kCtrlCross, 1) == "Return, PadRightTrigger, Z, PadA" &&
              input_control_text(kCtrlSquare, -1) == "A, PadLeftTrigger, PadX" &&
              input_control_text(kCtrlR, 0) == "E, PadRightShoulder" && input_control_text(0, 1) == "PadRightTrigger" &&
              input_control_text(0, 0).empty(),
          "the pedals are named with what they do");
    check(input_bind(kCtrlCross, "W") && input_binding_text(kCtrlCross) == "PadA, W", "a key replaces the keys");
    check(input_bind(kCtrlSquare, "w"), "bind W to square");
    check(input_binding_text(kCtrlCross) == "PadA" && input_binding_text(kCtrlSquare) == "PadX, W",
          "a source has one owner, and the row shows it");
    check(input_bind(kCtrlSquare, "padr2") && input_binding_text(kCtrlSquare) == "W, PadRightTrigger" &&
              input_binding_text(kCtrlR) == "E, PadRightShoulder" &&
              input_control_text(kCtrlCross, 1) == input_binding_text(kCtrlCross),
          "a pad button replaces the pad button");
    const std::string square = input_binding_text(kCtrlSquare);
    for (const char *source : {";", ",", "-", "#", "None", "", "PadFoo", "turbo"})
        check(!input_bind(kCtrlSquare, source), source);
    check(input_binding_text(kCtrlSquare) == square, "a refused source changes nothing");
    input_use_default_controls();
    check(input_bind(kCtrlSquare, "PadA") && input_binding_text(kCtrlSquare) == "A, PadA" &&
              input_binding_text(kCtrlCross) == "Return, Z",
          "a menu pad button can be bound and is taken from cross");
    input_use_default_controls();
    check(input_bind(kCtrlSquare, "Escape") && input_binding_text(kCtrlSquare) == "PadX, Escape" &&
              input_binding_text(kCtrlCircle) == "X, PadB",
          "Escape can be bound and is taken from circle");
    input_use_default_controls();
    check(input_bind(kCtrlSquare, "PadB") && input_binding_text(kCtrlSquare) == "A, PadB" &&
              input_binding_text(kCtrlCircle) == "Escape, X",
          "PadB can be bound and is taken from circle");
    input_use_default_controls();
    check(input_bind(kCtrlSquare, "PadDpadLeft") && input_binding_text(kCtrlSquare) == "A, PadDpadLeft" &&
              input_binding_text(kCtrlLeft) == "Left",
          "a D-pad button can be bound and is taken from left");
    check(input_button_bit("square") == kCtrlSquare && input_button_bit("turbo") == 0, "button names");

    // What is written reads back the same.
    check(input_save_controls(path.string()), "save controls.ini");
    const std::string before = input_binding_text(kCtrlUp) + "|" + input_binding_text(kCtrlSquare);
    input_use_default_controls();
    check(input_load_controls(path.string()), "load what was saved");
    check(input_binding_text(kCtrlUp) + "|" + input_binding_text(kCtrlSquare) == before, "saved file reloads");
    {
        std::ofstream out(path);
        out << "[controls]\ncross = Space\nsquare = Return, PadA, F1\nstart = None\n";
    }
    check(input_load_controls(path.string()) && input_binding_text(kCtrlCross) == "Space" &&
              input_binding_text(kCtrlSquare) == "Return, PadA, F1" && input_binding_text(kCtrlStart).empty(),
          "a hand edit is kept as written");
    // A damaged file is kept aside before it is replaced.
    { std::ofstream(path) << "cross = NotAKey\n"; }
    check(input_save_controls(path.string()) && std::filesystem::exists(path.string() + ".bad"), "damaged file kept");

    const auto l_and_r = [&](const char *l, const char *r) {
        std::ofstream(path) << "[controls]\nl = " << l << "\nr = " << r << "\n";
        return input_load_controls(path.string()) ? input_binding_text(kCtrlL) + "|" + input_binding_text(kCtrlR) : "";
    };
    check(l_and_r("Q, PadLeftShoulder, PadLeftTrigger", "E, PadRightShoulder, PadRightTrigger") ==
              "Q, PadLeftShoulder|E, PadRightShoulder", "the first release's default frees the triggers");
    check(l_and_r("W, PadLeftShoulder, PadLeftTrigger", "E, PadRightShoulder, PadRightTrigger") ==
              "W, PadLeftShoulder, PadLeftTrigger|E, PadRightShoulder, PadRightTrigger", "a changed file stays");
    std::filesystem::remove(path.string() + ".bad");
}

void test_stick() {
    using gt::stick_to_u8;
    check(stick_to_u8(3000, 20, 100) == 128 && stick_to_u8(-6000, 20, 100) == 128, "inside the dead zone");
    check(stick_to_u8(32767, 20, 100) == 255 && stick_to_u8(-32768, 20, 100) == 0, "full travel");
    check(stick_to_u8(16384, 0, 200) == 255 && stick_to_u8(-16384, 0, 200) == 0, "200 % is full at half travel");
    check(stick_to_u8(16384, 20, 100) == 192, "linear outside the dead zone");

    using gt::pedal_to_u8;
    check(pedal_to_u8(0, 100) == 0 && pedal_to_u8(-5, 100) == 0 && pedal_to_u8(600, 30) == 0, "pedal released");
    check(pedal_to_u8(32767, 100) == 255 && pedal_to_u8(32767, 30) == 255 && pedal_to_u8(8192, 100) == 64, "pedal, linear");
    check(pedal_to_u8(9830, 30) == 255 && pedal_to_u8(4926, 30) == 128, "full at 30 %, linear up to there");
}

// Press-to-set with a made-up gamepad.
void test_capture(const std::filesystem::path &path) {
    using namespace gt;
    SDL_InitSubSystem(SDL_INIT_GAMEPAD);
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    const SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    SDL_Joystick *pad = id ? SDL_OpenJoystick(id) : nullptr;
    check(pad != nullptr, "virtual gamepad");
    if (pad == nullptr) return;
    for (const int axis : {SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER})
        SDL_SetJoystickVirtualAxis(pad, axis, SDL_JOYSTICK_AXIS_MIN);
    const auto press = [&](int button, bool down) {
        SDL_SetJoystickVirtualButton(pad, button, down);
        SDL_UpdateJoysticks();
        return poll();
    };
    std::filesystem::remove(path);
    input_load_controls(path.string()); // missing: defaults, and captures are written there
    input_use_default_controls();

    // The photo mode reads the pad whatever its buttons are set to.
    const auto axis = [&](int a, float v) {
        SDL_SetJoystickVirtualAxis(pad, a, static_cast<Sint16>(v * 32767));
        SDL_UpdateJoysticks();
    };
    const HostInput rest = input_host();
    check(rest.held == 0 && rest.move[0] == 0 && rest.move[1] == 0 && rest.move[2] == 0 && rest.look[0] == 0 && rest.look[1] == 0, "a pad at rest");
    axis(SDL_GAMEPAD_AXIS_LEFTY, -1);
    axis(SDL_GAMEPAD_AXIS_RIGHTX, 0.6f);
    axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 1);
    press(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, true);
    const HostInput used = input_host();
    check(used.move[2] > 0.99f && used.move[1] > 0.99f && used.look[0] > 0.3f && used.look[0] < 0.7f && used.held == HostInput::NextTab && used.pad,
          "forward, up, look right and the next tab");
    axis(SDL_GAMEPAD_AXIS_LEFTY, 0);
    axis(SDL_GAMEPAD_AXIS_RIGHTX, 0);
    axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, -1);
    press(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, false);

    check(press(SDL_GAMEPAD_BUTTON_SOUTH, true).buttons == kCtrlCross, "the pad works");
    input_begin_capture(kCtrlSquare); // the button that opened the row is still held
    check(input_capture_state() == CaptureState::Waiting && poll().buttons == 0, "the game is muted");
    press(SDL_GAMEPAD_BUTTON_SOUTH, false);
    check(press(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, true).buttons == 0, "muted until released");
    check(input_capture_state() == CaptureState::Done &&
              input_binding_text(kCtrlSquare) == "A, PadLeftShoulder" &&
              input_binding_text(kCtrlL) == "Q",
          "captured, and taken from L");
    check(poll().buttons == 0, "still muted while held");
    check(press(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, false).buttons == 0, "released");
    check(press(SDL_GAMEPAD_BUTTON_EAST, true).buttons == kCtrlCircle, "the game hears the pad again");
    press(SDL_GAMEPAD_BUTTON_EAST, false);
    check(std::filesystem::exists(path), "a capture is saved");

    input_begin_capture(kCtrlSquare);
    press(SDL_GAMEPAD_BUTTON_SOUTH, true);
    check(input_capture_state() == CaptureState::Done && input_binding_text(kCtrlSquare) == "A, PadA" &&
              input_binding_text(kCtrlCross) == "Return, Z",
          "a menu pad button is bound and taken from cross");
    press(SDL_GAMEPAD_BUTTON_SOUTH, false);
    input_begin_capture(kCtrlSquare);
    check(input_capture_press("Escape") && input_capture_state() == CaptureState::Done &&
              input_binding_text(kCtrlSquare) == "PadA, Escape" && input_binding_text(kCtrlCircle) == "X, PadB",
          "Escape is bound and taken from circle");
    input_begin_capture(kCtrlTriangle);
    SDL_Delay(static_cast<Uint32>(gt::kCaptureTimeoutMs) + 100);
    poll();
    check(input_capture_state() == CaptureState::Cancelled && input_binding_text(kCtrlTriangle) == "S, PadY",
          "a capture with no press cancels after its timeout");
    poll();

    SDL_SetJoystickVirtualAxis(pad, SDL_GAMEPAD_AXIS_LEFTX, 16384);
    SDL_UpdateJoysticks();
    check(poll().lx == 192, "stick at its defaults");
    input_set_stick(0, 200);
    check(poll().lx == 255, "stick sensitivity");
    input_set_stick(20, 100);

    // The triggers: pedals, until a button has them. The joystick axis goes from -32768 to 32767.
    const auto trigger = [&](int axis, double pressed) {
        SDL_SetJoystickVirtualAxis(pad, axis, static_cast<Sint16>(std::lround(pressed * 65535.0) - 32768));
        SDL_UpdateJoysticks();
        return poll();
    };
    CtrlState state = trigger(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 0.5);
    check(state.accel >= 126 && state.accel <= 128 && state.brake == 0 && state.buttons == 0, "R2 accelerates, half way");
    input_set_pedals(50);
    check(poll().accel >= 254, "full at half way");
    input_set_pedals(100);
    trigger(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 0.0);
    state = trigger(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 1.0);
    check(state.brake == 255 && state.accel == 0 && state.buttons == 0, "L2 brakes");
    input_bind(kCtrlTriangle, "PadLeftTrigger");
    state = poll();
    check(state.brake == 0 && state.buttons == kCtrlTriangle, "a trigger on a button is no pedal");
    trigger(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 0.0);
    SDL_CloseJoystick(pad);
    SDL_DetachVirtualJoystick(id);
    std::filesystem::remove(path);
}

} // namespace

// A field of a mod's page: the keyboard writes in it, and the game sees none of the keys.
static void test_writing() {
    gt::platform::Window window;
    if (!window.create("test", {})) {
        std::printf("platform_tests: writing not tested: %s\n", SDL_GetError());
        return;
    }
    gt::pc::TextEntry &entry = gt::pc::g_text_entry;
    const auto key = [](SDL_Keycode code, SDL_Scancode scancode) {
        SDL_Event e{};
        e.type = SDL_EVENT_KEY_DOWN;
        e.key.key = code;
        e.key.scancode = scancode;
        e.key.down = true;
        SDL_PushEvent(&e);
    };
    const auto text = [](const char *utf8) {
        SDL_Event e{};
        e.type = SDL_EVENT_TEXT_INPUT;
        e.text.text = utf8;
        SDL_PushEvent(&e);
    };
    text("x"); // nobody writes yet
    window.pump_events();
    entry.begin("Ad", 8);
    window.pump_events(); // SDL sends letters from here on
    text("é");
    text("中");
    window.pump_events();
    check(entry.text() == "Adé" && entry.refused(), "the letters the game has are written");
    check(gt::poll().buttons == 0, "the game hears no key meanwhile");
    key(SDLK_BACKSPACE, SDL_SCANCODE_BACKSPACE);
    text("a");
    key(SDLK_RETURN, SDL_SCANCODE_RETURN);
    text("z");
    window.pump_events();
    check(entry.text() == "Ada" && entry.end() == gt::pc::TextEntry::End::Kept, "Enter keeps the text");
    entry.begin("Ada", 8);
    key(SDLK_ESCAPE, SDL_SCANCODE_ESCAPE);
    window.pump_events();
    check(entry.end() == gt::pc::TextEntry::End::Dropped && !window.quit_requested(), "Escape drops it");
}

// The next click goes to who asked for it (`find click` of the test connection), and the one after it to the game.
void test_next_click() {
    gt::platform::Window window;
    if (!window.create("test", {.internal_scale = 1})) {
        std::printf("platform_tests: the next click not tested: %s\n", SDL_GetError());
        return;
    }
    auto &mouse = gt::pc::g_menu_mouse;
    mouse.movie(true); // a page on which the game takes any click
    const auto size = window.drawable_size();
    const float x = static_cast<float>(size.width) / 2, y = static_cast<float>(size.height) / 2;
    const auto press = [&](float at_x, float at_y, bool moved = true, std::uint8_t button = SDL_BUTTON_LEFT) {
        SDL_Event e{};
        e.type = SDL_EVENT_MOUSE_MOTION;
        e.motion.x = at_x, e.motion.y = at_y;
        if (moved) SDL_PushEvent(&e);
        for (const bool down : {true, false}) {
            e = {};
            e.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
            e.button.button = button;
            e.button.down = down;
            e.button.x = at_x, e.button.y = at_y;
            SDL_PushEvent(&e);
        }
        window.pump_events();
        bool heard = false;
        for (int frame = 0; frame < 10; ++frame) heard |= mouse.frame(false) != 0;
        return heard;
    };
    std::vector<std::pair<int, int>> taken;
    check(press(x, y), "the game hears a click");
    mouse = {};
    mouse.movie(true);
    window.next_click([&](int at_x, int at_y) { taken.emplace_back(at_x, at_y); });
    check(!press(-5, y) && taken.empty(), "one beside the picture is nobody's, and it waits on");
    check(!press(x, y, true, SDL_BUTTON_RIGHT) && taken.empty(), "nor is the right button the game's meanwhile");
    SDL_Event wheel{};
    wheel.type = SDL_EVENT_MOUSE_WHEEL;
    wheel.wheel.integer_y = 1;
    SDL_PushEvent(&wheel);
    window.pump_events();
    check(window.take_mouse().wheel == 0, "nor the wheel");
    check(!press(x, y) && taken == std::vector{std::pair{240, 136}}, "the game does not hear the one asked for");
    check(press(x, y, false) && taken.size() == 1, "the next is the game's again, also where the mouse has not moved since");
    const auto now = window.take_mouse();
    check(now.inside && now.x == 240 && now.left_pressed == 1, "photo mode hears it there too");
    window.next_click([&](int, int) { taken.clear(); });
    window.next_click(nullptr);
    check(press(x, y) && taken.size() == 1, "taken back");
    mouse = {};
}

int main() {
    using namespace gt::platform;

    const WindowSize native2 = Window::internal_size(2);
    check(native2.width == 960 && native2.height == 544, "internal_size(2)");
    const WindowSize native3 = Window::internal_size(3);
    check(native3.width == 1440 && native3.height == 816, "internal_size(3)");

    Rect r = fit_rect(480, 272, 960, 544, false);
    check(r.x == 0 && r.y == 0 && r.w == 960 && r.h == 544, "fit_rect exact fit");
    r = fit_rect(480, 272, 1920, 1080, true);
    check(r.w == 1440 && r.h == 816 && r.x == 240 && r.y == 132, "fit_rect integer scale");
    r = fit_rect(480, 272, 1000, 1000, false);
    check(r.w == 1000 && r.h == 566 && r.x == 0 && r.y == 217, "fit_rect fit");
    r = fit_rect(0, 272, 1000, 1000, false);
    check(r.w == 0 && r.h == 0, "fit_rect zero source");

    // The mouse: the picture's corners and centre are the game's; the bars beside it are nothing.
    using P = std::pair<int, int>;
    check(window_to_game(0, 0, 1920, 1088, false) == P{0, 0} && window_to_game(1919, 1087, 1920, 1088, false) == P{479, 271} &&
              window_to_game(960, 544, 1920, 1088, false) == P{240, 136},
          "window_to_game corners and centre");
    check(window_to_game(0, 217, 1000, 1000, false) == P{0, 0} && window_to_game(999, 782, 1000, 1000, false) == P{479, 271},
          "window_to_game below a bar");
    check(!window_to_game(0, 216, 1000, 1000, false) && !window_to_game(999, 783, 1000, 1000, false) &&
              !window_to_game(-1, 500, 1000, 1000, false) && !window_to_game(5, 5, 0, 0, false),
          "window_to_game beside the picture");
    check(window_to_game(240, 132, 1920, 1080, true) == P{0, 0} && !window_to_game(239, 132, 1920, 1080, true) &&
              window_to_game(480, 268, 1920, 1080, true, 2) == P{0, 0} && !window_to_game(479, 268, 1920, 1080, true, 2),
          "window_to_game integer scale");

    if (SDL_GetEnvironmentVariable(SDL_GetEnvironment(), "SDL_VIDEODRIVER") == nullptr) {
        SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "offscreen", SDL_HINT_OVERRIDE);
    }

    Window window;
    WindowOptions options;
    options.headless = true;
    options.internal_scale = 2;
    check(window.create("test", options), "headless window create");
    check(window.options().internal_scale == 2, "window options");
    window.destroy();
    test_writing();
    test_next_click();

    const std::string defaults = gt::input_default_controls();
    check(defaults.find("cross = Return, Z, PadA") != std::string::npos, "default controls text");

    const std::filesystem::path path =
        std::filesystem::temp_directory_path() / "gt_platform_tests_controls.ini";
    {
        std::ofstream out(path);
        out << "[controls]\n";
        out << "cross = Z, PadA\n";
        out << "circle = X\n";
    }
    check(gt::input_load_controls(path.string()), "load valid controls.ini");
    {
        std::ofstream out(path);
        out << "[controls]\n";
        out << "cross = NotAKey\n";
    }
    check(!gt::input_load_controls(path.string()), "reject invalid controls.ini");
    check(!gt::input_load_controls((path.string() + ".missing")), "missing controls.ini");
    std::error_code ec;
    std::filesystem::remove(path, ec);
    gt::input_use_default_controls();

    SDL_InitSubSystem(SDL_INIT_EVENTS);
    const gt::CtrlState state = gt::poll();
    check(state.lx <= 255 && state.ly <= 255, "poll returns values");
    check(state.buttons == 0u, "no buttons pressed in tests");

    const std::filesystem::path bindings = std::filesystem::temp_directory_path() / "gt_platform_tests_bind.ini";
    test_bindings(bindings);
    test_stick();
    test_camera_cuts();
    test_partners();
    test_picture_times();
    test_effects_surface();
    test_picture_on_display();
    test_textures_drawn_again();
    test_drawing();
    test_bc7_tracks();
    test_hd_lod_bias();
    test_car_model();
    test_own_car();
    test_games_car_light();
    test_draw_parts();
    test_long_draws();
    test_swapchain_size();
    test_resized_window();
    test_capture(bindings);
    gt::input_use_default_controls();

    gt::AudioOutput audio;
    check(!audio.open(0, 2), "audio rejects rate 0");
    const bool opened = audio.open(44100, 2);
    if (opened) {
        std::vector<int16_t> tone(882);
        for (size_t i = 0; i < 441; ++i) {
            const int16_t s = static_cast<int16_t>(std::sin(2.0 * 3.14159 * 440.0 * i / 44100.0) * 4000.0);
            tone[i * 2] = s;
            tone[i * 2 + 1] = s;
        }
        check(audio.push(tone.data(), 441), "audio push");
        check(audio.queued_bytes() > 441 * 2 * sizeof(int16_t), "audio queue has a reserve in front");
        audio.flush();
        check(audio.queued_bytes() == 0, "audio flush");
        audio.close();
        check(!audio.is_open(), "audio close");
    }

    if (failures == 0) std::printf("platform_tests: all checks passed\n");
    return failures == 0 ? 0 : 1;
}
