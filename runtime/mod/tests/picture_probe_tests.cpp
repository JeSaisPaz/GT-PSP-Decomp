// What the test connection says lies at a pixel (app/picture_probe.hpp): which pictures, in which order, and the name a
// mod's file needs to take the place of each.
#include "app/picture_probe.hpp"

#include <functional>

#include "ge/tests/engine_test_util.hpp"

using gtest::f24;
using gtest::op;
using gt::app::FoundPicture;

namespace {

constexpr std::uint32_t kList = 0x08001000, kVertices = 0x08010000, kPalettes = 0x08020000, kPictures = 0x08040000;
constexpr std::uint32_t kScreen = 0x04000000;

struct Scene {
    gtest::Guest guest;
    std::uint32_t list = kList, first = kList, second = kList, vertices = kVertices;
    const gt::ge::CarMark *mod_car = nullptr;
    std::uint32_t screen = kScreen;
    std::function<void(int)> cpu = [](int) {};  // what the game's processor does before each vblank's frame
    // The list drawn before each vblank, 0 for none, and what is shown then.
    std::function<std::uint32_t(int)> drawn = [this](int vblank) { return vblank < 2 ? first : second; };
    std::function<std::uint32_t(int)> shown = [](int) { return kScreen; };

    void add(std::initializer_list<std::uint32_t> words) { list = guest.list(list, words); }

    // Texture number `n` of 32x32: `shown` pixels a side of one kind, `rest` around them; with a palette of 256 colours,
    // or with colours of its own.
    static std::uint32_t at(int n) { return kPictures + static_cast<std::uint32_t>(n) * 0x4000; }
    void texture(int n, std::uint32_t shown, std::function<std::uint8_t(std::uint32_t)> rest, bool palette = true) {
        for (std::uint32_t i = 0; i < 32 * 32; ++i) {
            const bool inside = i % 32 < shown && i / 32 < shown;
            const std::uint8_t value = inside ? static_cast<std::uint8_t>(1 + (i / 32 + i) % 7) : rest(i);
            if (palette) guest.w8(at(n) + i, value);
            else guest.w32(at(n) + i * 4, 0xFF000000u | value * 0x010203u);
        }
        for (std::uint32_t c = 0; c < 256; ++c) guest.w32(kPalettes + static_cast<std::uint32_t>(n) * 1024 + c * 4, 0xFF000000u | (c * 0x050301u + static_cast<std::uint32_t>(n)));
    }

    // All colours of the palette, and how much of what lies below they let through.
    void colour(int n, std::uint32_t argb) {
        for (std::uint32_t c = 0; c < 256; ++c) guest.w32(kPalettes + static_cast<std::uint32_t>(n) * 1024 + c * 4, argb);
    }
    void blend() { add({op(0x21, 1), op(0xDF, 0x32)}); }

    // The same as part of a scene: all of the screen, seen from somewhere.
    void draw_scene(int n, float part, int palette = -1) {
        draw(n, 0, true, 0, palette);  // the texture
        add({op(0x3A), op(0x3C), op(0x3E), op(0x42, f24(240)), op(0x43, f24(-136)), op(0x44, f24(1)), op(0x45, f24(2048)), op(0x46, f24(2048)),
             op(0x47, f24(1000)), op(0x4C, (2048 - 240) << 4), op(0x4D, (2048 - 136) << 4), op(0x48, f24(1)), op(0x49, f24(1)),
             op(0x4A, 0), op(0x4B, 0), op(0xD6, 0), op(0xD7, 0xFFFF)});
        for (int i = 0; i < 12; ++i) add({op(0x3B, f24(i % 4 == 0)), op(0x3D, f24(i % 4 == 0))});
        for (int i = 0; i < 16; ++i) add({op(0x3F, f24(i % 5 == 0 ? 2.0f : 0.0f))});
        vertices = (vertices + 3) & ~3u;
        for (const float value : {0.f, 0.f, -1.f, 1.f, 0.f, part, part, 1.f, -1.f, 0.f}) guest.wf(vertices, value), vertices += 4;
        add({op(0x12, 3 << 7 | 3), op(0x01, (vertices - 40) & 0xFFFFFF), op(0x04, 6 << 16 | 2)});
    }

    // A square of `side` pixels at the top left of the screen that shows as many of the texture, as menus are drawn.
    void draw(int n, std::uint32_t side, bool palette = true, std::uint32_t source = 0, int from = -1) {
        const std::uint32_t texture = source != 0 ? source : at(n), clut = kPalettes + static_cast<std::uint32_t>(from < 0 ? n : from) * 1024;
        for (const std::uint32_t corner : {0u, side}) {  // u v x y z, 16 bits each
            for (int i = 0; i < 4; ++i) guest.w16(vertices + static_cast<std::uint32_t>(i) * 2, static_cast<std::uint16_t>(corner));
            guest.w16(vertices + 8, 0);
            vertices += 10;
        }
        add({op(0x9C, screen), op(0x9D, 512), op(0xD2, 3), op(0x15, 0), op(0x16, 271 << 10 | 479), op(0xD4, 0), op(0xD5, 271 << 10 | 479),
             op(0x1E, 1), op(0xC2, 0), op(0xC9, 0x103), op(0xC6, 0), op(0xCB, 0), op(0xC0, 0), op(0xD3, 0),
             op(0xA0, texture), op(0xA8, (texture >> 24) << 16 | 32), op(0xB8, 5 << 8 | 5), op(0xC3, palette ? 5 : 3)});
        if (palette) add({op(0xB0, clut), op(0xB1, (clut >> 24) << 16), op(0xC5, 0xFF03), op(0xC4, 32)});
        add({op(0x10, 0x080000), op(0x12, 0x800000 | 2 << 7 | 2), op(0x01, (vertices - 20) & 0xFFFFFF), op(0x04, 6 << 16 | 2)});
    }

    bool drew = false;

    // What was drawn so far is only on the screen at first.
    void next_page() {
        add({op(0x0F), op(0x0C)});
        second = list;
    }

    std::vector<FoundPicture> found(int x, int y) {
        add({op(0x0F), op(0x0C)});
        gt::ge::GeEngine game(guest.view);
        gt::app::PictureProbe probe(guest.view, game, x, y, [this](std::uint32_t number) { return number == 1 ? mod_car : nullptr; });
        for (int vblank = 0; vblank < 100; ++vblank) {
            cpu(vblank);
            probe.before();
            probe.after();
            if (const std::uint32_t frame = drawn(vblank)) probe.engine().enqueue(frame, 0, -1, 0, false);
            probe.engine().run();
            const auto answer = probe.vblank(shown(vblank));
            drew = probe.drew();
            if (answer) return *answer;
        }
        return {{"no answer", {}, {}, {}, {}, 0, 0}};
    }
};

std::string own_name(const Scene &s, int n) {
    std::vector<std::uint32_t> rgba;
    for (std::uint32_t i = 0; i < 32 * 32; ++i) {
        std::uint32_t colour = 0;
        std::memcpy(&colour, s.guest.view.ptr(kPalettes + static_cast<std::uint32_t>(n) * 1024 + *s.guest.view.ptr(Scene::at(n) + i) * 4u, 4), 4);
        rgba.push_back(colour);
    }
    return gt::ge::texture_key(rgba.data(), 32, 32);
}
std::string palette_name(const Scene &s, int n) {
    return gt::ge::palette_key(s.guest.view.ptr(kPalettes + static_cast<std::uint32_t>(n) * 1024, 1024), 1024, 0xFF03);
}

std::uint8_t clear(std::uint32_t) { return 0; }
std::uint8_t noise(std::uint32_t i) { return static_cast<std::uint8_t>(i * 97 + 31); }

} // namespace

int main() {
    {
        Scene s;
        s.texture(0, 32, clear);
        s.texture(1, 16, clear);
        s.texture(2, 16, noise);
        s.draw(0, 32);
        s.draw(1, 16);
        s.draw(2, 16);
        const auto found = s.found(5, 6);
        CHECK(found.size() == 3);
        if (found.size() == 3) {
            CHECK(found[0].name == palette_name(s, 2) + "-32x32");  // what lies beside it is new in every game
            CHECK(found[1].name == own_name(s, 1));
            CHECK(found[2].name == own_name(s, 0) && found[2].key == found[2].name && found[2].width == 32);
            CHECK(found[2].palette == palette_name(s, 0) + "-32x32");
        }
    }
    {
        Scene s;  // beside the small one
        s.texture(0, 32, clear);
        s.texture(1, 16, clear);
        s.draw(0, 32);
        s.draw(1, 16);
        const auto found = s.found(20, 20);
        CHECK(found.size() == 1 && found[0].name == own_name(s, 0));
        CHECK(gt::app::found_line(found) == "key=" + own_name(s, 0) + " palette=" + palette_name(s, 0) + "-32x32 size=32x32");
    }
    for (const auto &[alpha, seen] : {std::pair{0x05u, false}, {0x40u, true}, {0xFFu, true}})
        for (const std::uint32_t below : {0xFF000000u, 0xFF808080u, 0xFFFFFFFFu}) {
            Scene s;  // the faint edge of a picture is not what is seen at a place, whatever the colours
            s.texture(0, 32, clear);
            s.colour(0, below);
            s.texture(1, 32, clear);
            s.colour(1, alpha << 24 | (~below & 0xFFFFFFu));
            s.draw(0, 32);
            s.blend();
            s.draw(1, 32);
            const auto found = s.found(3, 3);
            CHECK(found.size() == (seen ? 2u : 1u) && found.back().name == own_name(s, 0));
        }
    {
        Scene s;  // a list in video memory that is written anew while the probe looks
        constexpr std::uint32_t kInVram = 0x04100000;
        std::vector<std::uint8_t> lists[2];
        for (int n : {0, 1}) {
            s.texture(n, 32, clear);
            s.list = s.first = s.second = kInVram;
            s.draw(n, 32);
            s.add({op(0x0F), op(0x0C)});
            lists[n].assign(s.guest.view.ptr(kInVram, 4096), s.guest.view.ptr(kInVram, 4096) + 4096);
        }
        s.list = kList;
        const auto write = [&](int n) { std::copy(lists[n].begin(), lists[n].end(), s.guest.view.ptr(kInVram, 4096)); };
        write(0);
        s.cpu = [&](int vblank) { if (vblank == 3) write(1); };
        const auto found = s.found(3, 3);
        CHECK(found.size() == 1 && found[0].name == own_name(s, 1));
    }
    {
        Scene s;  // the game's memory stays as it is, whatever a list says
        s.texture(0, 32, clear);
        s.draw(0, 32);
        constexpr std::uint32_t kThere = 0x08100000;
        s.add({op(0xB2, kPictures & 0xFFFFFF), op(0xB3, (kPictures >> 24) << 16 | 64), op(0xB4, kThere & 0xFFFFFF), op(0xB5, (kThere >> 24) << 16 | 64),
               op(0xEB, 0), op(0xEC, 0), op(0xEE, 15 << 10 | 63), op(0xEA, 1)});
        std::vector<std::uint8_t> before, after;
        s.cpu = [&](int vblank) { (vblank == 0 ? before : after).assign(s.guest.view.ram, s.guest.view.ram + s.guest.view.ram_size); };
        CHECK(s.found(3, 3).size() == 1);
        CHECK(after == before);
    }
    {
        Scene s;  // a course at 12 pictures a second: the one shown was drawn before the question came
        constexpr std::uint32_t kOther = 0x04044000;
        s.texture(0, 32, clear);
        s.texture(1, 32, clear);
        s.draw(0, 32);
        s.next_page();
        s.screen = kOther;
        s.draw(1, 32);
        s.drawn = [&](int vblank) { return vblank % 5 != 3 ? 0 : vblank / 5 % 2 == 0 ? s.first : s.second; };
        s.shown = [](int vblank) { return (vblank + 2) / 5 % 2 == 0 ? kScreen : kOther; };
        const auto found = s.found(3, 3);
        CHECK(s.drew && found.size() == 1 && found[0].name == own_name(s, 0));
    }
    {
        Scene still;  // a screen the game does not draw is not one without pictures
        still.drawn = [](int) { return 0; };
        CHECK(still.found(3, 3).empty() && !still.drew);
        Scene s;
        s.texture(0, 32, clear);
        s.draw(0, 8);
        CHECK(s.found(30, 30).empty() && s.drew);
    }
    {
        Scene s;  // of the last picture, not of the ones before
        s.texture(0, 32, clear);
        s.texture(1, 32, clear);
        s.draw(0, 32);
        s.next_page();
        s.draw(1, 32);
        const auto found = s.found(3, 3);
        CHECK(found.size() == 1 && found[0].name == own_name(s, 1));
    }
    {
        Scene s;  // without a palette there is no name that stays
        s.texture(0, 16, noise, false);
        s.draw(0, 16, false);
        const auto found = s.found(3, 3);
        CHECK(found.size() == 1 && found[0].name.empty() && found[0].why == "made");
    }
    {
        Scene s;  // letters: one texture, written anew before each draw
        s.texture(0, 32, clear);
        s.texture(1, 32, noise);
        s.texture(2, 24, noise);
        for (const int letter : {1, 2}) {
            const std::uint32_t from = Scene::at(letter), to = Scene::at(0);
            s.add({op(0xB2, from), op(0xB3, (from >> 24) << 16 | 32), op(0xB4, to), op(0xB5, (to >> 24) << 16 | 32), op(0xEB, 0),
                   op(0xEC, 0), op(0xEE, 15 << 10 | 31), op(0xEA, 0)});
            s.draw(0, 32);
        }
        const auto found = s.found(3, 3);
        CHECK(!found.empty() && found[0].name.empty() && found[0].why == "text");
    }
    {
        Scene s;  // a copy of the screen
        s.texture(0, 32, clear);
        s.draw(0, 32);
        s.draw(1, 32, false, kScreen);
        const auto found = s.found(3, 3);
        CHECK(!found.empty() && found[0].why == "made" && found.back().name == own_name(s, 0));
    }
    {
        Scene s;  // a car's paint comes in several sizes
        s.texture(0, 32, clear);
        s.texture(1, 32, clear);
        s.add({op(0x11, gt::mod::kGameCar)});
        s.draw_scene(0, 0.5f);
        s.add({op(0x11, gt::mod::kGameCarEnd)});
        s.draw_scene(1, 0.5f);  // what else a scene has comes from the disc as it is, shown in full or not
        CHECK(!gt::mod::g_tell_game_cars);
        const auto found = s.found(3, 3);
        CHECK(!gt::mod::g_tell_game_cars);
        CHECK(found.size() == 2 && found[1].name == palette_name(s, 0) && found[0].name == own_name(s, 1));
    }
    {
        Scene s;  // two parts of a car with one palette
        s.texture(0, 32, clear);
        s.texture(1, 32, [](std::uint32_t) { return std::uint8_t{9}; });
        s.guest.w8(Scene::at(1), 9);
        s.add({op(0x11, gt::mod::kGameCar)});
        s.draw_scene(0, 1, 0);
        s.draw_scene(1, 1, 0);
        const auto found = s.found(3, 3);
        CHECK(found.size() == 2 && found[0].name == found[0].key && found[1].name == own_name(s, 0) && found[0].palette == found[1].palette);
    }
    {
        const gt::ge::CarMark mark;
        Scene s;
        s.mod_car = &mark;
        s.texture(0, 32, clear);
        s.texture(1, 32, clear);
        s.add({op(0x11, 1)});
        s.draw_scene(0, 1);
        s.add({op(0x11, gt::mod::kGameCarEnd)});
        s.draw(1, 32);
        const auto found = s.found(3, 3);
        CHECK(found.size() == 2 && found[1].name.empty() && found[1].why == "mod_car" && found[0].name == own_name(s, 1));
    }
    {
        Scene s;  // only a colour
        s.texture(0, 32, clear);
        s.draw(0, 8);
        const auto found = s.found(100, 100);
        CHECK(found.empty());
        CHECK(gt::app::found_json(found) == "[]" && gt::app::found_line(found) == "none");
    }
    CHECK(gt::app::found_json({{"a", {}, "b", "c", {}, 8, 16}, {{}, "mod", "d", {}, "m/pictures/x.png", 4, 4}}) ==
          "[{\"name\":\"a\",\"palette\":\"c\",\"key\":\"b\",\"width\":8,\"height\":16},"
          "{\"why\":\"mod\",\"file\":\"m/pictures/x.png\",\"key\":\"d\",\"width\":4,\"height\":4}]");
    return g_failures != 0;
}
