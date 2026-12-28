// `picture x y` of the test connection: a second GE, on a copy of the video memory, is given the game's next frames and
// draws them with the exact renderer, noting which texture wrote the pixel. The game itself is not touched, and it
// works whichever renderer shows it.
#pragma once

#include "ge/engine.hpp"
#include "ge/hdtex.hpp"
#include "ge/softraster/softraster.hpp"
#include "mod/pictures.hpp"

#include <cstdint>
#include <cstring>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace gt::app {

class PictureProbe {
public:
    // At a frame boundary, with the engine idle. The pixel is one of the 480x272 screen.
    PictureProbe(const gt::GuestView &guest, const gt::ge::GeEngine &game, int x, int y)
        : vram_(guest.vram, guest.vram + guest.vram_size), view_{guest.ram, guest.ram_size, vram_.data(), guest.vram_size},
          engine_(view_), raster_(view_, x, y) {
        std::uint32_t context[512];
        game.save_context(context);
        engine_.restore_context(context);
        raster_.set_max_threads(1);
        engine_.set_backend(&raster_);
    }

    // The game's enqueue, run and sync calls go here as well.
    gt::ge::GeEngine &engine() { return engine_; }

    // After each displayed picture, with the framebuffer shown; the answer once enough of them were drawn anew.
    std::optional<std::string> vblank(std::uint32_t shown_fb) {
        engine_.next_frame();
        engine_.flush();
        // Six vblanks: both of the game's two buffers are drawn whole, also at 20 pictures a second.
        if (++vblanks_ < 6) return std::nullopt;
        return raster_.answer(shown_fb);
    }

private:
    struct Shown {
        std::string key, palette;
        std::uint32_t width = 0, height = 0;
        std::string own{}; // the mod's picture it shows
    };

    class Raster final : public gt::ge::SoftRaster {
    public:
        Raster(const gt::GuestView &view, int x, int y) : SoftRaster(view), view_(view), x_(x), y_(y) {}

        void begin_frame(std::uint32_t fb_addr, std::uint32_t fb_stride, gt::ge::PixelFormat format) override {
            target_ = fb_addr;
            stride_ = fb_stride ? fb_stride : 512;
            format_ = format;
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
                Shown t{gt::ge::texture_key(rgba, level.width, level.height), {}, level.width, level.height,
                        gt::mod::picture_file(rgba, level.width, level.height)};
                if (upload.clut != nullptr)
                    t.palette = gt::ge::palette_key(upload.clut, upload.clut_bytes, upload.clut_word) + "-" +
                                std::to_string(level.width) + "x" + std::to_string(level.height);
                textures_[handle] = std::move(t);
            }
            return handle;
        }
        void release_texture(gt::ge::TextureHandle handle) override {
            textures_.erase(handle);
            SoftRaster::release_texture(handle);
        }
        void draw_ge(gt::ge::Primitive prim, const gt::ge::GeVertex *vertices, std::uint32_t count) override {
            watch(texture_, opaque_, [&] { SoftRaster::draw_ge(prim, vertices, count); });
        }
        void draw_ge_source(gt::ge::Primitive prim, const gt::ge::GeVertexSource *source, std::uint32_t count) override {
            watch(texture_, opaque_, [&] { SoftRaster::draw_ge_source(prim, source, count); });
        }
        void clear(const gt::ge::ClearDesc &desc) override {
            watch(gt::ge::kNoTexture, true, [&] { SoftRaster::clear(desc); });
        }
        void copy(const gt::ge::CopyDesc &desc) override {
            watch(desc.src, true, [&] { SoftRaster::copy(desc); });
        }

        std::string answer(std::uint32_t shown_fb) const {
            const auto at = found_.find(offset(shown_fb));
            if (at == found_.end()) return "ok none";
            const Shown &t = at->second;
            std::string out = "ok key=" + t.key;
            if (!t.palette.empty()) out += " palette=" + t.palette;
            out += " size=" + std::to_string(t.width) + "x" + std::to_string(t.height);
            if (const std::string name = file_of(t); !name.empty()) out += " file=" + name;
            return out;
        }

    private:
        gt::GuestView view_;
        int x_, y_;
        std::uint32_t target_ = 0, stride_ = 512;
        gt::ge::PixelFormat format_ = gt::ge::PixelFormat::Rgba8888;
        gt::ge::TextureHandle texture_ = gt::ge::kNoTexture;
        bool opaque_ = false;
        std::map<gt::ge::TextureHandle, Shown> textures_;
        std::map<std::uint32_t, Shown> found_; // by framebuffer: what lies on top at the pixel

        static std::uint32_t offset(std::uint32_t fb_addr) { return fb_addr & 0x001FFFFFu; }

        // Whether `draw` wrote the pixel: its colour is turned over before, and left so only where something was drawn
        // (not where the texel is clear or behind what is there).
        template <class Draw>
        void watch(gt::ge::TextureHandle texture, bool opaque, Draw &&draw) {
            const std::uint32_t bytes = format_ == gt::ge::PixelFormat::Rgba8888 ? 4u : 2u;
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
            std::uint8_t *pixel = view_.vram + at;
            std::uint32_t before = 0, after = 0;
            std::memcpy(&before, pixel, bytes);
            const std::uint32_t marked = before ^ rgb;
            std::memcpy(pixel, &marked, bytes);
            draw();
            SoftRaster::end_frame();
            std::memcpy(&after, pixel, bytes);
            if (((after ^ marked) & rgb) == 0) {
                after = (after & ~rgb) | (before & rgb);
                std::memcpy(pixel, &after, bytes);
                return;
            }
            // A shade or a fade over a picture leaves the picture the answer.
            if (const auto known = textures_.find(texture); known != textures_.end()) found_[offset(target_)] = known->second;
            else if (opaque) found_.erase(offset(target_));
        }

        static std::string file_of(const Shown &t) {
            if (!t.own.empty()) return t.own;
            for (const std::string *key : {&t.key, &t.palette}) {
                if (key->empty()) continue;
                std::istringstream table(gt::ge::hd_table());
                for (std::string line; std::getline(table, line);)
                    if (line.size() > key->size() + 1 && line.starts_with(*key) && line[key->size()] == ' ')
                        return line.substr(key->size() + 1);
            }
            return {};
        }
    };

    std::vector<std::uint8_t> vram_;
    gt::GuestView view_;
    gt::ge::GeEngine engine_;
    Raster raster_;
    int vblanks_ = 0;
};

} // namespace gt::app
