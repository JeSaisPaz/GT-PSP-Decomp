// Draws a mod's track (track_model.hpp) with the graphics card, for gpu_ge.cpp: where the game draws the scenery of its
// course, with the game's matrices. It reads the track in the background, in pieces, and gives all memory back when the
// track goes and no picture that is still to be shown needs it.
#pragma once

#include "platform/gpu_ge.hpp"
#include "platform/gpu_ge_draw.hpp"
#include "platform/track_model.hpp"

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>

#include <memory>
#include <string>

namespace gt::platform {

// What the track shares with the rest of the renderer.
struct TrackCard {
    PFN_vkGetDeviceProcAddr get = nullptr;
    VkDevice device = VK_NULL_HANDLE;
    VkPhysicalDeviceMemoryProperties memory{};
    VkPhysicalDeviceLimits limits{};
    bool reads_blocks = false;    // BC7 and BC5
    bool anisotropy = false;
    VkRenderPass pass = VK_NULL_HANDLE;                // colour and depth, as gpu_ge.cpp draws a scene
    VkDescriptorSetLayout frame_layout = VK_NULL_HANDLE;  // set 0: the GeDraw of a frame
    uint32_t slots = 0;           // frames that can be on their way at once
};

// A car as the track's light sees it: columns first, car to track.
struct TrackCar {
    std::array<float, 16> place{};
    float lights = 0;  // how far its head lights are on
};

class GpuTracks {
public:
    explicit GpuTracks(const TrackCard& card);
    ~GpuTracks();  // only when the card is idle

    // Why this card cannot show a track. By its sums, before a byte is read.
    TrackRefusal refusal(const gt::track::Table& table) const;
    // From now on this is the track that is drawn, once it is there; null: none.
    void set(std::shared_ptr<const TrackModel> track);
    void set_detail(TrackDetail detail);
    TrackDetail detail() const;
    // Ready: every model is on the card; the largest pictures may still be on their way. Failed: `why` is set.
    TrackState state(std::string* why = nullptr) const;
    const TrackModel* track() const;  // the one drawn now; null while there is none, or it is not ready
    uint64_t bytes() const;           // of the card's memory, of all tracks together

    // Around everything recorded into a frame's slot. `uploads` runs before what draws.
    void begin_frame(uint32_t slot, VkCommandBuffer uploads);
    void end_frame(uint32_t slot);

    // What `draw`, the game's own for the scenery, sees of the track. Keeps it from being given back as long as it lives.
    struct View;
    struct Shows {
        const GeDraw& draw;
        uint32_t depth_func;       // the game's, as VkCompareOp
        bool front_ccw;            // the side of a triangle that is seen
        bool whole;                // the picture itself, not the mirror
        VkRect2D area;
    };
    std::shared_ptr<const View> see(const Shows& shows, uint32_t slot, VkCommandBuffer uploads);
    // The glow of the lamps of one of the game's cars, for its draw in `push` (gpu_track_halo.vert).
    std::shared_ptr<const View> see_lamps(uint32_t depth_func, const VkRect2D& area);
    // `push`: draw_index, scale, anisotropy, between, upscale of gpu_ge_draw.glsl.
    void draw(VkCommandBuffer c, uint32_t slot, const View& view, const std::array<uint32_t, 5>& push, VkDescriptorSet frame_set) const;

    // The cars of this frame, for their shadows and head lights.
    void add_car(const TrackCar& car);

    // For the light on cars: the sun's shadow pictures, and the buffer of a slot that begins with their matrices. Null
    // handles without a track that has a sun.
    struct Shade {
        VkImageView pictures = VK_NULL_HANDLE;
        VkSampler sampler = VK_NULL_HANDLE;
        VkBuffer frame = VK_NULL_HANDLE;
    };
    Shade shade(uint32_t slot) const;

private:
    struct Impl;
    std::unique_ptr<Impl> d_;
};

} // namespace gt::platform
