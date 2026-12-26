#include "app/car_portrait.hpp"

#include "ge/vertex.hpp"
#include "platform/gpu_ge.hpp"
#include "tools/ge/softraster.hpp"

#include <SDL3/SDL_hints.h>

#include <algorithm>
#include <cmath>

namespace gt::app {

using namespace gt::ge;

namespace {
constexpr std::uint32_t kWidth = 1600;      // of the picture; it is drawn larger and averaged down
constexpr std::uint32_t kStillFrames = 20;  // textures and parts of the car arrive over several frames
constexpr std::uint64_t kGiveUpUs = 40'000'000; // of game time; the car stands after 6 s
constexpr std::uint32_t kEdram = 0x04000000u;

std::uint32_t canonical(std::uint32_t address) { return kEdram | (address & 0x001FFFFFu); }

std::unique_ptr<platform::GpuGe> offscreen_gpu(const GuestView &guest) {
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen"); // the GPU without a desktop or a window
    return std::make_unique<platform::GpuGe>(
        guest, nullptr, platform::GpuGe::Options{.scale = 8, .anisotropy = 16, .upscale_textures = 2});
}
} // namespace

CarPortrait::CarPortrait(const GuestView &guest, std::filesystem::path out)
    : gpu_(offscreen_gpu(guest)), out_(std::move(out)) {}
CarPortrait::~CarPortrait() = default;
const char *CarPortrait::device() const { return gpu_->device_name(); }

void CarPortrait::begin_frame(std::uint32_t fb_addr, std::uint32_t fb_stride, PixelFormat format) {
    gpu_->begin_frame(fb_addr, fb_stride, format);
    const auto it = frames_.find(canonical(fb_addr));
    frame_ = it == frames_.end() ? nullptr : &it->second;
    if (frame_ == nullptr || frame_->started) return;
    *frame_ = {.started = true, .drawn = still_ >= kStillFrames, .number = ++started_};
    GeState whole;
    whole.fb_addr = fb_addr;
    whole.fb_format = format;
    whole.scissor_x1 = 480;
    whole.scissor_y1 = 272;
    gpu_->set_state(whole);
    gpu_->clear({.color = true, .alpha = true, .rgba = white(*frame_) ? 0x00FFFFFFu : 0u});
}

void CarPortrait::end_frame() { gpu_->end_frame(); }

void CarPortrait::set_state(const GeState &state) {
    state_ = state;
    if (frame_ != nullptr && state_.clear_mode) state_.color_write_mask &= 8; // the background stays ours
    gpu_->set_state(state_);
}

bool CarPortrait::guest_access(std::uint32_t address, std::uint32_t bytes, bool write) {
    return gpu_->guest_access(address, bytes, write);
}
TextureHandle CarPortrait::upload_texture(const TextureUpload &tex) { return gpu_->upload_texture(tex); }
void CarPortrait::release_texture(TextureHandle handle) { gpu_->release_texture(handle); }

void CarPortrait::draw_ge_source(Primitive prim, const GeVertexSource *source, std::uint32_t count) {
    if (frame_ != nullptr && !state_.clear_mode) {
        const GeRawVertices raw = source->raw();
        if (raw.layout->through || raw.transform->projection[11] == 0.0f) return; // no perspective: the logos behind the car
        frame_->vertices += count;
        if (!frame_->drawn) return; // the car is still loading
    }
    gpu_->draw_ge_source(prim, source, count);
}

void CarPortrait::clear(const ClearDesc &desc) {
    ClearDesc d = desc;
    if (frame_ != nullptr) d.color = false;
    if (d.color || d.alpha || d.depth) gpu_->clear(d);
}

std::string CarPortrait::displayed(std::uint32_t framebuffer, PixelFormat format, std::uint64_t now_us) {
    if (now_us > kGiveUpUs) return "car portrait: no car appeared";
    framebuffer = canonical(framebuffer);
    if (framebuffer == shown_) return {};
    shown_ = framebuffer;
    Frame &frame = frames_[framebuffer];
    const Frame done = frame;
    frame.started = false;
    still_ = done.vertices != 0 && done.vertices == vertices_ ? still_ + 1 : 0;
    vertices_ = done.vertices;
    if (!done.drawn || done.number % 2 != 0) {
        gpu_->present(framebuffer, 512, format);
        return {};
    }
    std::uint32_t width = 0, height = 0;
    pictures_[white(done)] = gpu_->read_framebuffer(framebuffer, format, width, height);
    if (pictures_[0].empty() || pictures_[1].empty()) return {};
    return write_picture(pictures_[0], pictures_[1], width, height);
}

std::string CarPortrait::write_picture(const std::vector<std::uint32_t> &black, const std::vector<std::uint32_t> &white,
                                std::uint32_t width, std::uint32_t height) const {
    const auto channel = [](std::uint32_t c, int i) { return static_cast<int>(c >> (8 * i) & 0xFF); };
    const auto opacity = [&](std::size_t i) { // 0..765: what of the white does not come through
        int through = 0;
        for (int c = 0; c < 3; ++c) through += channel(white[i], c) - channel(black[i], c);
        return std::clamp(765 - through, 0, 765);
    };
    std::uint32_t x0 = width, y0 = height, x1 = 0, y1 = 0;
    for (std::uint32_t y = 0; y < height; ++y)
        for (std::uint32_t x = 0; x < width; ++x)
            if (opacity(std::size_t{y} * width + x) > 12) {
                x0 = std::min(x0, x), x1 = std::max(x1, x + 1);
                y0 = std::min(y0, y), y1 = std::max(y1, y + 1);
            }
    if (x0 >= x1 || y0 >= y1) return "car portrait: the car is not in the picture";
    // Area average: every pixel counts by how much of it a pixel of the picture covers. Colours on black are already
    // multiplied by their opacity, which is what makes the average right at the edges.
    const double step = static_cast<double>(x1 - x0) / kWidth;
    const auto out_height = static_cast<std::uint32_t>(std::ceil((y1 - y0) / step));
    std::vector<std::uint32_t> out(std::size_t{kWidth} * out_height);
    for (std::uint32_t oy = 0; oy < out_height; ++oy)
        for (std::uint32_t ox = 0; ox < kWidth; ++ox) {
            const double left = x0 + ox * step, right = left + step, top = y0 + oy * step, bottom = top + step;
            double sum[4]{};
            for (auto y = static_cast<std::uint32_t>(top); y < bottom && y < y1; ++y)
                for (auto x = static_cast<std::uint32_t>(left); x < right && x < x1; ++x) {
                    const double share = (std::min(right, x + 1.0) - std::max(left, double(x))) *
                                         (std::min(bottom, y + 1.0) - std::max(top, double(y)));
                    const std::size_t i = std::size_t{y} * width + x;
                    for (int c = 0; c < 3; ++c) sum[c] += share * channel(black[i], c);
                    sum[3] += share * opacity(i) / 3.0;
                }
            const double alpha = sum[3] / (step * step);
            std::uint32_t pixel = static_cast<std::uint32_t>(std::lround(alpha)) << 24;
            for (int c = 0; c < 3 && sum[3] > 0; ++c)
                pixel |= static_cast<std::uint32_t>(std::lround(std::min(255.0, sum[c] * 255.0 / sum[3]))) << (8 * c);
            out[std::size_t{oy} * kWidth + ox] = pixel;
        }
    return write_png_rgba(out_.string(), out.data(), kWidth, out_height) ? kPortraitWritten : "car portrait: cannot write the picture";
}

} // namespace gt::app
