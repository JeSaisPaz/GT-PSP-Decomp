// `find x y` and `picture x y` of the test connection: a second GE, on a copy of the memory, is given the game's
// next frames and draws them with the exact renderer, noting which textures wrote the pixel. The game itself is not
// touched, and it works whichever renderer shows it.
#pragma once

#include "ge/engine.hpp"
#include "ge/hdtex.hpp"
#include "ge/softraster/softraster.hpp"
#include "mod/car_models.hpp"
#include "mod/pictures.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace gt::app {

// A picture drawn at a pixel of the screen.
struct FoundPicture {
    std::string name; // of a mod's file in pictures/replace/ that takes its place, without ".png"; empty: none can
    // Then: "text"; "made", the game makes it while it runs and it has another name each time; "mod", a mod's own
    // picture (file); "mod_car", the model of a mod's car.
    std::string why;
    std::string key, palette; // as pictures.tsv has them; the second empty without a palette
    std::string file;
    std::uint32_t width = 0, height = 0;
};

// The answer to `find`: all of them. Every name and file in it is of letters that need no escapes.
inline std::string found_json(const std::vector<FoundPicture> &found) {
    std::string out;
    for (const FoundPicture &f : found) {
        out += out.empty() ? "{" : ",{";
        for (const auto &[field, value] : {std::pair{"name", &f.name}, {"why", &f.why}, {"file", &f.file}, {"palette", &f.palette}})
            if (!value->empty()) out += "\"" + std::string(field) + "\":\"" + *value + "\",";
        out += "\"key\":\"" + f.key + "\",\"width\":" + std::to_string(f.width) + ",\"height\":" + std::to_string(f.height) + "}";
    }
    return "[" + out + "]";
}

// The answer to `picture`: the topmost, with its name in the player's HD pack.
inline std::string found_line(const std::vector<FoundPicture> &found) {
    if (found.empty()) return "none";
    const FoundPicture &f = found.front();
    std::string out = "key=" + f.key, file = f.file;
    if (!f.palette.empty()) out += " palette=" + f.palette;
    out += " size=" + std::to_string(f.width) + "x" + std::to_string(f.height);
    for (const std::string *key : {&f.key, &f.palette}) {
        std::istringstream table(key->empty() || !file.empty() ? std::string() : gt::ge::hd_table());
        for (std::string line; file.empty() && std::getline(table, line);)
            if (line.size() > key->size() + 1 && line.starts_with(*key) && line[key->size()] == ' ') file = line.substr(key->size() + 1);
    }
    return file.empty() ? out : out + " file=" + file;
}

class PictureProbe {
public:
    // At a frame boundary, with the engine idle. The pixel is one of the 480x272 screen.
    PictureProbe(const gt::GuestView &guest, const gt::ge::GeEngine &game, int x, int y,
                 std::function<const gt::ge::CarMark *(std::uint32_t)> mod_car)
        : guest_(guest), ram_(guest.ram, guest.ram + guest.ram_size), vram_(guest.vram, guest.vram + guest.vram_size), seen_(vram_),
          view_{ram_.data(), guest.ram_size, vram_.data(), guest.vram_size},
          engine_(view_), raster_(view_, x, y) {
        std::uint32_t context[512];
        game.save_context(context);
        engine_.restore_context(context);
        raster_.set_max_threads(1);
        engine_.set_backend(&raster_);
        engine_.no_dump();
        engine_.car_mark = [this, mod_car = std::move(mod_car)](std::uint32_t number) {
            raster_.car = number == gt::mod::kGameCar;
            raster_.mod_car = false; // draw_car tells
            return mod_car(number);
        };
        gt::mod::g_tell_game_cars = true;
    }
    ~PictureProbe() { gt::mod::g_tell_game_cars = false; }

    // Around every call of the game's engine: what the processor wrote since is taken over (lists, vertices and textures
    // lie in both memories), what the game's engine draws is not. Letters go through one place of the memory while a list
    // runs, so the probe needs it as it was before.
    void before() {
        take_over(ram_, guest_.ram, ram_.data());
        take_over(vram_, guest_.vram, seen_.data());
    }
    void after() { std::memcpy(seen_.data(), guest_.vram, seen_.size()); }

    // The game's enqueue and run calls go here as well.
    gt::ge::GeEngine &engine() { return engine_; }

    // After each vblank, with the framebuffer shown; the pictures at the pixel, the topmost first, once the one shown was
    // drawn whole while the probe looked: after a tenth of a second, or later where the game draws fewer. Not at all in a
    // second: it is as good as still.
    std::optional<std::vector<FoundPicture>> vblank(std::uint32_t shown_fb) {
        engine_.next_frame();
        engine_.flush();
        drew_ = raster_.drew(shown_fb);
        if (++vblanks_ == 60 || (vblanks_ >= 6 && drew_)) return raster_.answer(shown_fb);
        raster_.shown(shown_fb);
        return std::nullopt;
    }

    // Whether the picture of the last vblank was drawn whole while the probe looked. Else its answer says nothing.
    bool drew() const { return drew_; }

private:
    static void take_over(std::vector<std::uint8_t> &own, const std::uint8_t *game, const std::uint8_t *known) {
        constexpr std::size_t kPage = 4096;
        for (std::size_t at = 0; at + kPage <= own.size(); at += kPage)
            if (std::memcmp(game + at, known + at, kPage) != 0) std::memcpy(own.data() + at, game + at, kPage);
    }

    struct Source {
        std::string key, palette; // the palette's name without the size
        std::uint32_t width = 0, height = 0, address = 0;
        std::uint32_t across = 0, down = 0; // what lies outside of this, from the top left, is all one colour
        std::string own{}; // the mod's picture it shows
        auto place() const { return std::tuple(address, width, height, palette); }
    };
    struct Hit {
        Source texture;
        bool flat = false;                     // of a menu, not of a scene
        float across = 0, down = 0;            // how much of it was drawn, of 1
        bool car = false, mod_car = false, mirrored = false;
    };

    class Raster final : public gt::ge::SoftRaster {
    public:
        bool car = false, mod_car = false; // what is drawn is a car: with the game's model or in the place of a mod's

        Raster(const gt::GuestView &view, int x, int y) : SoftRaster(view), view_(view), x_(x), y_(y) {}

        void begin_frame(std::uint32_t fb_addr, std::uint32_t fb_stride, gt::ge::PixelFormat format) override {
            target_ = fb_addr;
            stride_ = fb_stride ? fb_stride : 512;
            format_ = format;
            targets_[offset(target_)] = 272u * stride_ * pixel_bytes();
            SoftRaster::begin_frame(fb_addr, fb_stride, format);
        }
        void set_state(const gt::ge::GeState &state) override {
            texture_ = state.texture_enable && !state.clear_mode ? state.texture : gt::ge::kNoTexture;
            opaque_ = !state.blend_enable;
            SoftRaster::set_state(state);
        }
        gt::ge::TextureHandle upload_texture(const gt::ge::TextureUpload &upload) override {
            const gt::ge::TextureHandle handle = SoftRaster::upload_texture(upload);
            if (handle != gt::ge::kNoTexture && upload.level_count != 0) {
                const gt::ge::TextureLevel &level = upload.levels[0];
                const auto *rgba = reinterpret_cast<const std::uint32_t *>(level.rgba8);
                Source t{gt::ge::texture_key(rgba, level.width, level.height), {}, level.width, level.height, upload.psp_address};
                t.own = gt::mod::picture_file(rgba, level.width, level.height);
                if (upload.clut != nullptr) t.palette = gt::ge::palette_key(upload.clut, upload.clut_bytes, upload.clut_word);
                for (std::uint32_t y = 0; y < t.height; ++y)
                    for (std::uint32_t x = 0; x < t.width; ++x)
                        if (rgba[y * t.width + x] != rgba[t.width * t.height - 1]) t.across = std::max(t.across, x + 1), t.down = y + 1;
                Place &place = places_[t.place()];
                place.keys.insert(t.key);
                place.text |= place.vblank == vblank_ && place.keys.size() > 1;
                place.vblank = vblank_;
                textures_[handle] = std::move(t);
            }
            return handle;
        }
        void release_texture(gt::ge::TextureHandle handle) override {
            textures_.erase(handle);
            SoftRaster::release_texture(handle);
        }
        bool draw_car(const gt::ge::CarMark &, const gt::ge::GeVertexSource &) override {
            mod_car = true;
            return false;
        }
        void draw_ge(gt::ge::Primitive prim, const gt::ge::GeVertex *vertices, std::uint32_t count) override {
            watch(texture_, opaque_, [&] { SoftRaster::draw_ge(prim, vertices, count); }, vertices, count, false);
        }
        void draw_ge_source(gt::ge::Primitive prim, const gt::ge::GeVertexSource *source, std::uint32_t count) override {
            decoded_.resize(count);
            source->decode(decoded_.data());
            const bool mirrored = (source->raw().cmd[0xC0] & 3u) == 2u;
            watch(texture_, opaque_, [&] { SoftRaster::draw_ge_source(prim, source, count); }, decoded_.data(), count, mirrored);
        }
        void clear(const gt::ge::ClearDesc &desc) override {
            watch(gt::ge::kNoTexture, true, [&] { SoftRaster::clear(desc); });
        }
        void copy(const gt::ge::CopyDesc &desc) override {
            watch(desc.src, true, [&] { SoftRaster::copy(desc); });
        }

        // The buffer on the screen: the next draw into it begins another picture.
        void shown(std::uint32_t fb) {
            ended_.insert(offset(fb));
            ++vblank_;
        }

        bool drew(std::uint32_t fb) const { return whole_.contains(offset(fb)); }

        std::vector<FoundPicture> answer(std::uint32_t shown_fb) const {
            std::vector<FoundPicture> out, pointer;
            const auto at = found_.find(offset(shown_fb));
            if (at == found_.end()) return out;
            // What a car mirrors is drawn over its paint, which is what was asked for.
            for (const bool mirrored : {false, true})
                for (auto hit = at->second.rbegin(); hit != at->second.rend(); ++hit) {
                    std::vector<FoundPicture> &into = hit->texture.key == kPointer ? pointer : out;
                    if (hit->mirrored == mirrored && std::none_of(into.begin(), into.end(), [&](const auto &f) { return f.key == hit->texture.key; }))
                        into.push_back(named(*hit));
                }
            out.insert(out.end(), pointer.begin(), pointer.end());
            return out;
        }

    private:
        struct Place { // of a texture in memory
            std::set<std::string> keys;
            int vblank = -1;
            bool text = false; // several pictures went through it in one frame
        };
        gt::GuestView view_;
        int x_, y_, vblank_ = 0;
        std::uint32_t target_ = 0, stride_ = 512;
        gt::ge::PixelFormat format_ = gt::ge::PixelFormat::Rgba8888;
        gt::ge::TextureHandle texture_ = gt::ge::kNoTexture;
        bool opaque_ = false;
        std::map<gt::ge::TextureHandle, Source> textures_;
        std::map<std::tuple<std::uint32_t, std::uint32_t, std::uint32_t, std::string>, Place> places_;
        std::map<std::uint32_t, std::uint32_t> targets_;      // framebuffers and their sizes
        std::map<std::uint32_t, std::vector<Hit>> found_;     // by framebuffer: what was drawn at the pixel, in that order
        std::set<std::uint32_t> ended_, whole_; // shown since they were drawn; drawn anew from their beginning
        std::vector<gt::ge::GeVertex> decoded_;

        // The game's own pointer: it lies wherever the mouse is, so it is never what a click means.
        static constexpr const char *kPointer = "32x32-21546ad4d29e766a";

        // The name a mod's file needs. A picture's own name is that of its whole texture. In a menu a texture is larger
        // than the picture in it, and what lies beside it is whatever the memory held: another name in every game. Its
        // palette stays the same. So does that of a car's paint, which comes in several sizes; but where two parts of the
        // car share a palette, it would change both.
        FoundPicture named(const Hit &hit) const {
            const Source &t = hit.texture;
            const Place &place = places_.at(t.place());
            FoundPicture f{{}, {}, t.key, {}, t.own, t.width, t.height};
            if (!t.palette.empty()) f.palette = t.palette + "-" + std::to_string(t.width) + "x" + std::to_string(t.height);
            const bool loose = place.keys.size() > 1 || (hit.flat && (std::ceil(hit.across * static_cast<float>(t.width)) + 1 < static_cast<float>(t.across) ||
                                                                      std::ceil(hit.down * static_cast<float>(t.height)) + 1 < static_cast<float>(t.down)));
            const bool drawn = std::any_of(targets_.begin(), targets_.end(), [&](const auto &target) {
                return (t.address & 0x1F000000u) == 0x04000000u && offset(t.address) - target.first < target.second;
            });
            const bool shared = std::any_of(places_.begin(), places_.end(), [&](const auto &other) {
                return std::get<3>(other.first) == t.palette && std::get<1>(other.first) == t.width &&
                       std::get<2>(other.first) == t.height && !other.second.keys.contains(t.key);
            });
            if (!t.own.empty()) f.why = "mod";
            else if (hit.mod_car) f.why = "mod_car";
            else if (place.text) f.why = "text";
            else if (drawn || (loose && t.palette.empty())) f.why = "made";
            else f.name = hit.car && !t.palette.empty() && !shared ? t.palette : loose ? f.palette : t.key;
            return f;
        }

        static std::uint32_t offset(std::uint32_t fb_addr) { return fb_addr & 0x001FFFFFu; }
        std::uint32_t pixel_bytes() const { return format_ == gt::ge::PixelFormat::Rgba8888 ? 4u : 2u; }

        // Red, green and blue of a framebuffer's pixel, of 255.
        std::array<int, 3> colour(std::uint32_t pixel) const {
            const auto part = [&](int at, int bits) { return static_cast<int>(pixel >> at & ((1u << bits) - 1)) * 255 / ((1 << bits) - 1); };
            switch (format_) {
            case gt::ge::PixelFormat::Rgb565: return {part(0, 5), part(5, 6), part(11, 5)};
            case gt::ge::PixelFormat::Rgba5551: return {part(0, 5), part(5, 5), part(10, 5)};
            case gt::ge::PixelFormat::Rgba4444: return {part(0, 4), part(4, 4), part(8, 4)};
            default: return {part(0, 8), part(8, 8), part(16, 8)};
            }
        }

        // Whether `draw` shows at the pixel: its colour is marked before, and stays so where the texel is clear or behind
        // what is there. The faint edge of a picture does not count: what is seen there is what lies below. The mark is a
        // colour far from every grey, and with room above it for what only adds light.
        template <class Draw>
        void watch(gt::ge::TextureHandle texture, bool opaque, Draw &&draw, const gt::ge::GeVertex *vertices = nullptr,
                   std::uint32_t count = 0, bool mirrored = false) {
            const std::uint32_t bytes = pixel_bytes();
            const std::uint32_t rgb = format_ == gt::ge::PixelFormat::Rgba8888   ? 0x00FFFFFFu
                                      : format_ == gt::ge::PixelFormat::Rgb565   ? 0xFFFFu
                                      : format_ == gt::ge::PixelFormat::Rgba5551 ? 0x7FFFu
                                                                                 : 0x0FFFu;
            const std::uint64_t at = offset(target_) + (std::uint64_t{static_cast<std::uint32_t>(y_)} * stride_ + static_cast<std::uint32_t>(x_)) * bytes;
            if ((target_ & 0x1F000000u) != 0x04000000u || at + bytes > view_.vram_size) {
                draw();
                SoftRaster::end_frame();
                return;
            }
            std::vector<Hit> &hits = found_[offset(target_)];
            if (ended_.erase(offset(target_)) != 0) {
                hits.clear();
                whole_.insert(offset(target_));
            }
            std::uint8_t *pixel = view_.vram + at;
            std::uint32_t before = 0, after = 0;
            std::memcpy(&before, pixel, bytes);
            const std::uint32_t mark = format_ == gt::ge::PixelFormat::Rgba8888   ? 0x781EC8u
                                       : format_ == gt::ge::PixelFormat::Rgb565   ? 15u << 11 | 7u << 5 | 25u
                                       : format_ == gt::ge::PixelFormat::Rgba5551 ? 15u << 10 | 4u << 5 | 25u
                                                                                  : 7u << 8 | 2u << 4 | 12u;
            const std::uint32_t marked = (before & ~rgb) | mark;
            std::memcpy(pixel, &marked, bytes);
            draw();
            SoftRaster::end_frame();
            std::memcpy(&after, pixel, bytes);
            const auto was = colour(marked), is = colour(after);
            int moved = 0;
            for (std::size_t i = 0; i < 3; ++i) moved = std::max(moved, std::abs(is[i] - was[i]));
            if (moved < (opaque ? 1 : 16)) {
                after = (after & ~rgb) | (before & rgb);
                std::memcpy(pixel, &after, bytes);
                return;
            }
            const auto known = textures_.find(texture);
            if (known == textures_.end()) {
                // A shade or a fade over a picture leaves the picture the answer.
                if (opaque) hits.clear();
                return;
            }
            Hit hit{known->second};
            hit.car = car;
            hit.mod_car = mod_car;
            hit.mirrored = mirrored;
            hit.flat = count != 0;
            for (std::uint32_t i = 0; i < count; ++i) {
                hit.flat &= vertices[i].through || vertices[i].w == 1;
                hit.across = std::max(hit.across, vertices[i].s_raw);
                hit.down = std::max(hit.down, vertices[i].t_raw);
            }
            hits.push_back(std::move(hit));
        }
    };

    gt::GuestView guest_;
    std::vector<std::uint8_t> ram_, vram_; // the probe's own: whatever a list writes, the game's stay as they are
    std::vector<std::uint8_t> seen_;       // the game's video memory after the last call of its engine
    gt::GuestView view_;
    gt::ge::GeEngine engine_;
    Raster raster_;
    int vblanks_ = 0;
    bool drew_ = false;
};

} // namespace gt::app
