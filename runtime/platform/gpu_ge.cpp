// See gpu_ge.hpp. A frame is recorded while the display lists are walked: raw vertices, indices and one GeDraw per
// batch go to mapped buffers, texture uploads to a command buffer of their own. present() submits it all at once.
#include "platform/gpu_ge.hpp"

#include "ge/vertex.hpp"
#include "platform/backend_swapchain.hpp"
#include "platform/gpu_ge_motion.hpp"
#include "platform/gpu_ge_parts.hpp"
#include "platform/gpu_track.hpp"
#include "platform_shaders.hpp"

#include <SDL3/SDL.h>
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <SDL3/SDL_vulkan.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <optional>
#include <ranges>
#include <span>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace gt::platform {
namespace {

constexpr uint32_t kWidth = 512, kHeight = 272;  // of a framebuffer: its stride, the screen's height
constexpr uint32_t kFrames = 4;  // one being recorded, one kept to be drawn again between two game frames, the others at the GPU
constexpr uint32_t kOuts = 3;    // pictures shown between game frames, on their way
constexpr VkFormat kColour = VK_FORMAT_R8G8B8A8_UNORM, kColourBlock = VK_FORMAT_BC7_UNORM_BLOCK, kDepth = VK_FORMAT_D32_SFLOAT_S8_UINT;
constexpr VkDeviceSize kVertexBytes = 8u << 20, kIndexBytes = 8u << 20, kDrawBytes = 8u << 20, kUploadBytes = 32u << 20;
constexpr VkDeviceSize kPoseBytes = kDrawBytes / sizeof(GeDraw) * sizeof(Pose) + 16;
constexpr VkDeviceSize kPictureBytes = 4u << 20;  // a few framebuffers
constexpr float kBlurFrom = 0.35f;  // radians a wheel of a car's own model rolls in a game frame; gpu_car.frag
constexpr VkDeviceSize kKeptDrawing = 512u << 10;  // with its levels: a letter at 8x has 350 KiB

#define GT_VK_FUNCTIONS(X) \
    X(AcquireNextImageKHR) X(AllocateCommandBuffers) X(AllocateDescriptorSets) X(AllocateMemory) X(BeginCommandBuffer) \
    X(BindBufferMemory) X(BindImageMemory) X(CmdBeginRenderPass) X(CmdBindDescriptorSets) X(CmdBindIndexBuffer) \
    X(CmdBindPipeline) X(CmdBindVertexBuffers) X(CmdBlitImage) X(CmdClearAttachments) X(CmdClearColorImage) \
    X(CmdClearDepthStencilImage) X(CmdCopyBuffer) X(CmdCopyBufferToImage) X(CmdCopyImage) X(CmdCopyImageToBuffer) X(CmdDraw) X(CmdDrawIndexed) X(CmdEndRenderPass) \
    X(CmdPipelineBarrier) X(CmdPushConstants) X(CmdSetBlendConstants) X(CmdSetScissor) X(CmdSetStencilCompareMask) \
    X(CmdSetStencilReference) X(CmdSetStencilWriteMask) X(CmdSetViewport) X(CreateBuffer) X(CreateCommandPool) \
    X(CreateDescriptorPool) X(CreateDescriptorSetLayout) X(CreateFence) X(CreateFramebuffer) X(CreateGraphicsPipelines) \
    X(CreateImage) X(CreateImageView) X(CreatePipelineLayout) X(CreateRenderPass) X(CreateSampler) X(CreateSemaphore) \
    X(CreateShaderModule) X(CreateSwapchainKHR) X(DestroyBuffer) X(DestroyDescriptorPool) X(DestroyDevice) X(DestroyFramebuffer) X(DestroyImage) X(DestroyImageView) X(FreeMemory) \
    X(CmdResetQueryPool) X(CmdWriteTimestamp) X(CreateQueryPool) X(GetQueryPoolResults) \
    X(DestroySemaphore) X(DestroySwapchainKHR) X(DeviceWaitIdle) X(EndCommandBuffer) X(FreeDescriptorSets) \
    X(GetBufferMemoryRequirements) X(GetDeviceQueue) X(GetImageMemoryRequirements) X(GetSwapchainImagesKHR) X(MapMemory) \
    X(QueuePresentKHR) X(QueueSubmit) X(ResetFences) X(UpdateDescriptorSets) X(WaitForFences)
#define GT_VK_INSTANCE_FUNCTIONS(X) \
    X(CreateDevice) X(DestroyInstance) X(DestroySurfaceKHR) X(EnumeratePhysicalDevices) X(GetDeviceProcAddr) \
    X(GetPhysicalDeviceFeatures) X(GetPhysicalDeviceMemoryProperties) X(GetPhysicalDeviceProperties) X(GetPhysicalDeviceProperties2) \
    X(GetPhysicalDeviceQueueFamilyProperties) X(GetPhysicalDeviceSurfaceCapabilitiesKHR) \
    X(GetPhysicalDeviceSurfaceFormatsKHR) X(GetPhysicalDeviceSurfacePresentModesKHR) X(GetPhysicalDeviceSurfaceSupportKHR)

void check(VkResult r, const char* what) {
    if (r != VK_SUCCESS) throw std::runtime_error(std::string("Vulkan: ") + what + " failed (" + std::to_string(r) + ")");
}

// What make_device() asks of a card.
bool can_draw(const VkPhysicalDeviceProperties& p, const VkPhysicalDeviceFeatures& f) {
    return p.apiVersion >= VK_API_VERSION_1_1 && f.depthClamp && f.shaderClipDistance;
}

struct ReadyVertex {
    float pos[4];
    uint32_t rgba;
    float u, v, fog, near;
    uint32_t level;  // as level_bits()
    float part[4];   // of the texture a 2D picture shows
};
// The vertices of a draw in one part, at most: with four ReadyVertex each they still fit an empty buffer.
constexpr uint32_t kPart = 32766;
static_assert(VkDeviceSize{kPart} * 4 * sizeof(ReadyVertex) + 64 <= kVertexBytes && VkDeviceSize{kPart} * 24 <= kIndexBytes);

struct Texture {
    VkImage image = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
    VkDescriptorSet set = VK_NULL_HANDLE;
    uint32_t width = 0, height = 0, levels = 0;
    VkDeviceMemory memory = VK_NULL_HANDLE;  // its own, when the image is destroyed on release
};
// A guest texture. CLUT4 levels are at least 32x8, so the last ones are often no half of the one before, as Vulkan
// wants them: those lie below each other in `odd`.
struct GuestTexture {
    Texture chain, odd;
    uint32_t levels = 0;
    uint32_t odd_sizes[2] = {};  // GeDraw::colour_test[2..3]
    bool hd = false;             // TextureUpload::hd
    bool drawing = false;        // TextureUpload::drawing, share_u, share_v
    bool bc7 = false;            // TextureUpload::bc7
    float share[2] = {1, 1};
};

// Something to draw into, and what the passes of post.frag need of it.
struct Surface {
    Texture colour, depth;
    VkFramebuffer framebuffer = VK_NULL_HANDLE, colour_only = VK_NULL_HANDLE;  // the second for post.frag
    VkImageView depth_only = VK_NULL_HANDLE;
    VkDescriptorSet set = VK_NULL_HANDLE;
};

struct Buffer {
    VkBuffer handle = VK_NULL_HANDLE;
    uint8_t* data = nullptr;
    VkDeviceSize used = 0;
};

uint32_t canonical(uint32_t address) { return address & 0x001FFFFFu; }

void rgba(uint32_t c, float out[4]) {
    for (int i = 0; i < 4; ++i) out[i] = static_cast<float>(c >> (8 * i) & 255u) / 255.0f;
}

// A 4x3 matrix of the GE (columns of three) as rows with the translation last.
void rows(const std::array<float, 12>& m, float out[3][4]) {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c) out[r][c] = m[static_cast<size_t>(c * 3 + r)];
}

struct Blend {
    bool enable = false;
    VkBlendOp op = VK_BLEND_OP_ADD;
    VkBlendFactor src = VK_BLEND_FACTOR_ONE, dst = VK_BLEND_FACTOR_ZERO;
    uint32_t shader_factor = ~0u;  // source factor the fragment shader applies
    uint32_t alpha = 0x100;        // GeDraw::flags[1]
};

Blend blend_of(const ge::GeState& s) {
    Blend b;
    if (!s.blend_enable) return b;
    b.enable = true;
    static constexpr VkBlendOp ops[6] = {VK_BLEND_OP_ADD, VK_BLEND_OP_SUBTRACT, VK_BLEND_OP_REVERSE_SUBTRACT, VK_BLEND_OP_MIN,
                                         VK_BLEND_OP_MAX, VK_BLEND_OP_SUBTRACT};  // 5, |a - b|, has no equivalent
    b.op = ops[std::min<uint32_t>(s.blend_equation, 5u)];
    if (s.blend_equation == 3 || s.blend_equation == 4) {
        b.dst = VK_BLEND_FACTOR_ONE;
        return b;
    }
    const bool twice = s.blend_dst == 6 || s.blend_dst == 7;
    b.alpha = twice ? 0x200 : 0x100;
    switch (s.blend_dst) {
    case 0: b.dst = VK_BLEND_FACTOR_SRC_COLOR; break;
    case 1: b.dst = VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR; break;
    case 2: case 6: b.dst = VK_BLEND_FACTOR_SRC_ALPHA; break;
    case 3: case 7: b.dst = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA; break;
    case 4: case 8: b.dst = VK_BLEND_FACTOR_DST_ALPHA; break;
    case 5: case 9: b.dst = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; break;
    default: b.dst = VK_BLEND_FACTOR_CONSTANT_COLOR; break;
    }
    switch (s.blend_src) {
    case 0: b.src = VK_BLEND_FACTOR_DST_COLOR; break;
    case 1: b.src = VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR; break;
    case 4: case 8: b.src = VK_BLEND_FACTOR_DST_ALPHA; break;
    case 5: case 9: b.src = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; break;
    default: b.shader_factor = s.blend_src; break;
    }
    if (s.blend_dst <= 1 && b.shader_factor != ~0u) {  // the destination factor needs the plain source colour
        if (s.blend_src == 6 || s.blend_src == 7) b.alpha = 0x200;
        b.src = s.blend_src == 10 ? VK_BLEND_FACTOR_ONE
                : s.blend_src == 3 || s.blend_src == 7 ? VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA : VK_BLEND_FACTOR_SRC_ALPHA;
        b.shader_factor = ~0u;
    }
    return b;
}

VkCompareOp compare_op(uint32_t f) {
    static constexpr VkCompareOp ops[8] = {VK_COMPARE_OP_NEVER, VK_COMPARE_OP_ALWAYS, VK_COMPARE_OP_EQUAL, VK_COMPARE_OP_NOT_EQUAL,
                                           VK_COMPARE_OP_LESS, VK_COMPARE_OP_LESS_OR_EQUAL, VK_COMPARE_OP_GREATER,
                                           VK_COMPARE_OP_GREATER_OR_EQUAL};
    return ops[f & 7u];
}
VkStencilOp stencil_op(uint32_t op) {
    static constexpr VkStencilOp ops[8] = {VK_STENCIL_OP_KEEP, VK_STENCIL_OP_ZERO, VK_STENCIL_OP_REPLACE, VK_STENCIL_OP_INVERT,
                                           VK_STENCIL_OP_INCREMENT_AND_CLAMP, VK_STENCIL_OP_DECREMENT_AND_CLAMP,
                                           VK_STENCIL_OP_KEEP, VK_STENCIL_OP_KEEP};
    return ops[op & 7u];
}

// What a pipeline is made for; everything else is dynamic or in GeDraw.
struct PipelineKey {
    // The vertices of a display list, ReadyVertex, a display list's of a car under modern light; from kCar on those of a car's
    // own model and what gpu_car.frag does.
    enum : uint8_t { kRaw, kReady, kGamesCar, kCar, kCarCut, kCarGlass, kCarBlur, kCarShadow, kCarUnder };
    uint8_t kind = kRaw;
    uint8_t topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    uint8_t cull = 0, write_mask = 0, depth_test = 0, depth_write = 0, depth_func = 0, clamp = 0;
    uint8_t stencil_test = 0, stencil_func = 0, stencil_fail = 0, stencil_zfail = 0, stencil_pass = 0;
    uint8_t blend = 0, blend_op = 0, blend_src = 0, blend_dst = 0;
    auto operator<=>(const PipelineKey&) const = default;
};
// The ones the game uses, as draws have reported them. A pipeline takes 20 ms to make on some drivers, a visible
// stall in the middle of a race, so these are made while the game starts.
constexpr PipelineKey kKnownPipelines[] = {
#include "platform/gpu_ge_pipelines.inc"
};

} // namespace

struct GpuGe::Impl {
#define X(N) PFN_vk##N N = nullptr;
    GT_VK_FUNCTIONS(X)
    GT_VK_INSTANCE_FUNCTIONS(X)
#undef X
    const GuestView& guest;
    Window* window;
    uint32_t scale, anisotropy, upscale;  // photo() draws with others
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkPhysicalDevice physical = VK_NULL_HANDLE;
    VkPhysicalDeviceProperties properties{};
    VkPhysicalDeviceMemoryProperties memory{};
    VkDevice device = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
    uint32_t family = 0;
    VkRenderPass pass = VK_NULL_HANDLE;
    VkDescriptorSetLayout frame_layout = VK_NULL_HANDLE, texture_layout = VK_NULL_HANDLE, car_layout = VK_NULL_HANDLE;
    VkPipelineLayout layout = VK_NULL_HANDLE, games_car_layout = VK_NULL_HANDLE;  // the second with what a car reflects as set 2
    VkDescriptorPool frame_pool = VK_NULL_HANDLE, texture_pool = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE, drawing_sampler = VK_NULL_HANDLE;
    VkShaderModule raw_vert = VK_NULL_HANDLE, ready_vert = VK_NULL_HANDLE, frag = VK_NULL_HANDLE;
    VkShaderModule car_vert = VK_NULL_HANDLE, car_frag = VK_NULL_HANDLE, games_car_vert = VK_NULL_HANDLE, games_car_frag = VK_NULL_HANDLE;
    std::mutex pipelines_lock;
    std::map<PipelineKey, VkPipeline> pipelines;
    std::jthread warm_up;

    struct Frame {
        VkCommandBuffer cmd = VK_NULL_HANDLE, upload_cmd = VK_NULL_HANDLE;
        VkCommandBuffer keep_cmd = VK_NULL_HANDLE;  // before both, when keep_shown() has filled it
        bool keeps = false;
        VkImageView shade = VK_NULL_HANDLE;  // what use_shade() has put into `set`
        VkFence fence = VK_NULL_HANDLE;
        VkSemaphore acquired = VK_NULL_HANDLE;
        VkDescriptorSet set = VK_NULL_HANDLE;
        Buffer vertices, indices, draws, uploads;
        Buffer poses;                            // the time, then Motion::from
        VkCommandBuffer again = VK_NULL_HANDLE;  // draws the frame once more, between the frame before and itself
        bool again_recorded = false;
        std::vector<GuestTexture> free_textures;  // to be reused once this frame's commands are done
        uint64_t freed_after = 0;                 // kept_frames then: that game frame may still be drawn again with them
    };
    std::array<Frame, kFrames> frames;
    uint32_t current = 0;
    bool recording = false;

    // The benchmark's clock (GpuGe::start_timing): two time stamps per frame slot.
    VkQueryPool queries = VK_NULL_HANDLE;
    bool timing = false;
    uint32_t stamp_bits = 0;
    std::array<uint64_t, kFrames> stamped{};  // 1 + the presented frame a slot's stamps belong to; 0: none
    uint64_t presented = 0;
    std::vector<float> card_ms;
    double waited_ms = 0;

    struct Waiting {  // adds its own life to waited_ms
        Impl& impl;
        std::chrono::steady_clock::time_point from = std::chrono::steady_clock::now();
        ~Waiting() {
            if (impl.most_per_second == 0)
                impl.waited_ms += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
        }
    };
    void stamp_first() {
        if (!timing || queries == VK_NULL_HANDLE) return;
        const VkCommandBuffer c = frames[current].upload_cmd;
        CmdResetQueryPool(c, queries, current * 2, 2);
        CmdWriteTimestamp(c, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, queries, current * 2);
        stamped[current] = presented + 1;
    }
    void read_stamps(uint32_t slot) {
        if (stamped[slot] == 0) return;
        uint64_t t[2] = {};
        check(GetQueryPoolResults(device, queries, slot * 2, 2, sizeof t, t, sizeof *t, VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WAIT_BIT),
              "vkGetQueryPoolResults");
        const size_t frame = stamped[slot] - 1;
        if (frame >= card_ms.size()) card_ms.resize(frame + 1, 0.0f);
        const uint64_t mask = stamp_bits >= 64 ? ~0ull : (1ull << stamp_bits) - 1;
        card_ms[frame] += static_cast<float>(static_cast<double>((t[1] - t[0]) & mask) * properties.limits.timestampPeriod / 1e6);
        stamped[slot] = 0;
    }

    struct Car;
    // One command of a game frame.
    struct Step {
        VkPipeline pipeline = VK_NULL_HANDLE;  // none: a clear
        VkDescriptorSet texture = VK_NULL_HANDLE;
        VkRect2D area{};
        uint32_t draw = 0, first_index = 0, count = 0;  // for a clear, count is that of `clear`
        float blend[4] = {};
        uint32_t stencil[3] = {};  // reference, compare and write mask
        bool host = false;         // of draw_layers()
        const Car* car = nullptr;  // whose vertices it draws; none: the frame's own
        std::shared_ptr<const GpuTracks::View> track;  // the scenery of a mod's track; `draw` has its matrices
        uint32_t material = 0, lamp = 0;  // of the car: CarModel::Draw
        VkDescriptorSet reflection = VK_NULL_HANDLE;  // of a car of the game under modern light, whose `material` is kCarTwoSided...
        VkClearAttachment clear[2] = {};
    };
    // A game frame, to be drawn again with other matrices.
    struct Kept {
        FrameDraws batches;
        std::vector<Step> steps;
        size_t scene_end = 0;    // of the steps, those before this one make the 3D scene; 0: there is none
        uint32_t effects = 0;    // of post.frag, applied at scene_end
        bool flat_first = false;
        uint32_t slot = ~0u;     // whose vertices, indices and descriptor sets it uses
        uint32_t target = ~0u;
        bool whole = true;       // it can be drawn again: one framebuffer, nothing from the CPU, all in one submit
    };
    Kept now, newer, older;  // being recorded, and the last two
    Motion motion;           // from `older` to `newer`, once can_draw_between() was asked
    bool motion_known = false;
    bool motion_follows = false;  // the last one found led to `older`

    // A picture between two game frames.
    struct Out {
        VkCommandBuffer cmd = VK_NULL_HANDLE;
        VkFence fence = VK_NULL_HANDLE;
        VkSemaphore acquired = VK_NULL_HANDLE;
        uint32_t slot = ~0u;  // of the game frame it draws again
    };
    std::array<Out, kOuts> outs;
    using Clock = std::chrono::steady_clock;
    // With in-between pictures a thread of its own shows them; `gpu` guards what it shares with the game's: the queue,
    // `newer`, `motion`, the swapchain and what follows here.
    std::recursive_mutex gpu;
    std::atomic<int> game_waits{0};
    // How the game's thread takes `gpu`: the other one lets it go first, or it would starve the game when showing
    // pictures takes longer than their time.
    struct GameLock {
        explicit GameLock(Impl& i) : impl(i) {
            ++impl.game_waits;
            impl.gpu.lock();
            --impl.game_waits;
        }
        ~GameLock() { impl.gpu.unlock(); }
        GameLock(const GameLock&) = delete;
        GameLock& operator=(const GameLock&) = delete;
        Impl& impl;
    };
    VkImage shown = VK_NULL_HANDLE;    // the framebuffer on display, or `kept`
    Texture kept;                      // its picture, while the game already draws the next one into it
    uint32_t shown_address = ~0u;
    Clock::time_point newer_since{};
    Clock::duration newer_lasts{};     // as long as the frame before it did
    WindowSize window_size{};
    std::string show_error;
    uint32_t pictures = 0, pictures_between = 0;
    uint32_t most_per_second;    // pictures; 0: the game's frames only
    // Game frames kept so far: what the thread that shows pictures waits for when it is timed by them.
    std::mutex arrival_lock;
    std::condition_variable_any arrived;
    uint64_t kept_frames = 0;
    std::atomic<bool> follow_frames{false};
    // GT_PICTURE_LOG=FILE: "frame N" per game frame, "cut ..." and "shown MS N T" per picture (T -1: a game frame as it is).
    // FILE.rgba gets those pictures, 240x136 each.
    std::FILE *picture_log = nullptr, *picture_file = nullptr;
    float shown_t = -1.0f;
    std::jthread show_thread;
    uint32_t next_out = 0;
    Surface out;

    struct Block {
        VkDeviceMemory memory = VK_NULL_HANDLE;
        VkDeviceSize size = 0, used = 0;
    };
    std::map<uint32_t, Block> blocks;  // by memory type

    struct Target {
        Texture colour, picture;  // `picture`: what the CPU wrote, on its way to `colour`
        ge::PixelFormat format = ge::PixelFormat::Rgba8888;
        uint64_t guest_hash = 0;  // of the guest memory last taken over or put back
        bool looked = false;      // for CPU writes, since the last submit
        bool drawn = false;       // since guest memory last held the picture
        std::map<uint32_t, Surface> surfaces;  // by depth address
    };
    std::map<uint32_t, Target> targets;
    std::map<uint32_t, Texture> depths;
    std::unordered_map<ge::TextureHandle, GuestTexture> textures;
    // Making an image takes a millisecond on some drivers: textures no longer used wait for one of the same shape.
    using Shape = std::array<uint32_t, 5>;  // width, height, levels of the chain; width, height of `odd`
    std::map<Shape, std::vector<GuestTexture>> spare;
    std::vector<VkDescriptorSet> hd_sets;  // of released HD pictures
    GuestTexture white;
    ge::TextureHandle next_texture = 1;

    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    std::vector<VkImage> swap_images;
    std::vector<VkSemaphore> rendered;  // one per swapchain image
    VkExtent2D extent{};
    WindowSize made_for{};  // the window's size then, where the surface has none of its own (Wayland); else 0x0

    // The batch being collected, and what is drawn into.
    ge::GeState state{};
    uint32_t fb_addr = 0;
    ge::PixelFormat fb_format = ge::PixelFormat::Rgba8888;
    GeDraw draw{};
    const uint32_t* transformed = nullptr;  // registers `draw` was made from
    const GuestTexture* texture = nullptr;
    PipelineKey key{};
    Blend blend{};
    bool stale_state = true;
    uint32_t first_index = 0, index_count = 0, next_vertex = 0;
    uint64_t batch_id = 0, batch_contents = 0;  // see FrameDraws
    bool batch_scene = false, batch_flat = false;  // it is in perspective, or a 2D picture
    // What is drawn into one surface is collected in now.steps, from pass_begin on, until end_pass().
    uint32_t bound_target = ~0u, bound_depth = ~0u;
    Surface* bound_surface = nullptr;
    size_t pass_begin = 0;
    bool flat_first = false;  // a 2D picture lies behind the scene
    bool scene_over = false;  // a 2D picture lies on top of it

    // Effects on the scene. The images are shared by all frames: the GPU makes one picture after the other.
    enum PostPass { kEdges, kWeights, kBright, kBlur, kFinal, kPostPasses };
    Effects effects;
    bool scene_only = false, host_draws = false;
    struct HostPicture {
        uint64_t version = 0;
        ge::TextureHandle texture = ge::kNoTexture;
    };
    std::vector<HostPicture> host_pictures;  // of draw_layers(), by place in the list
    uint32_t photo_taps = 0;  // samples of the blur in a photo; 0: none is being drawn
    std::string wanted_card;  // Options::device
    bool require_hardware;    // Options::require_hardware
    VkRenderPass post_pass = VK_NULL_HANDLE, edge_pass = VK_NULL_HANDLE;
    VkDescriptorSetLayout post_set_layout = VK_NULL_HANDLE;
    VkPipelineLayout post_layout = VK_NULL_HANDLE;
    VkDescriptorPool post_pool = VK_NULL_HANDLE;
    VkSampler smooth = VK_NULL_HANDLE;
    std::array<VkPipeline, kPostPasses> post_pipelines{};
    struct PostImage {
        Texture image;
        VkFramebuffer framebuffer = VK_NULL_HANDLE;
    };
    PostImage scene_copy, edges, weights, glow[2];
    struct PostPush {  // of post.frag
        uint32_t size[2], what, second_blur;
        float exposure, colour, warmth, vignette, grain, blur, focus;
        float depth[2];  // of what is w away: depth[0] + depth[1] / w
        uint32_t taps;
    };

    std::vector<ge::GeVertex> decoded;
    GpuGeStats counted;

    Impl(const GuestView& g, Window* w, const Options& o)
        : most_per_second(o.pictures_per_second), guest(g), window(w), scale(std::clamp(o.scale, 1u, 8u)),
          anisotropy(std::clamp(o.anisotropy, 1u, 16u)), upscale(o.upscale_textures),
          effects(o.effects), wanted_card(o.device), require_hardware(o.require_hardware) {
        if (const char* path = std::getenv("GT_PICTURE_LOG")) {
            picture_log = std::fopen(path, "w");
            picture_file = std::fopen((std::string(path) + ".rgba").c_str(), "wb");
        }
        make_device();
        make_layouts();
        warm_up = std::jthread([this](const std::stop_token& stop) {
            for (const PipelineKey& k : kKnownPipelines)
                if (!stop.stop_requested()) (void)pipeline(k);
        });
        for (Frame& f : frames) make_frame(f);
        make_no_shade();
        tracks.emplace(TrackCard{GetDeviceProcAddr, device, memory, properties.limits, has_bc, has_anisotropy, pass, frame_layout, kFrames});
        begin();
        const uint32_t pixel = ~0u;
        const ge::TextureLevel level{reinterpret_cast<const uint8_t*>(&pixel), 1, 1};
        white = make_texture({&level, 1, 0, 0});
        make_outs();
    }
    ~Impl() {
        show_thread = {};
        warm_up = {};
        // Device and instance end with the process, as the whole renderer does: destroying them unloads the
        // driver, whose own threads may still be compiling the pipelines of warm_up (dzn with NVIDIA's library
        // jumped into unmapped code when the window closed in its first second).
        if (device != VK_NULL_HANDLE) DeviceWaitIdle(device);
        if (picture_log != nullptr) std::fclose(picture_log);
        if (picture_file != nullptr) std::fclose(picture_file);
    }

    // ---- device and fixed objects -------------------------------------------------------------------------
    void make_device() {
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO) || !SDL_Vulkan_LoadLibrary(nullptr))
            throw std::runtime_error(std::string("Vulkan: ") + SDL_GetError());
        const auto get = reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr());
        const auto create = reinterpret_cast<PFN_vkCreateInstance>(get(nullptr, "vkCreateInstance"));
        VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
        app.pApplicationName = "GT Beyond";
        app.apiVersion = VK_API_VERSION_1_1;
        VkInstanceCreateInfo ii{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
        ii.pApplicationInfo = &app;
        SDL_Window* const shown = window != nullptr ? window->handle() : nullptr;
        if (shown != nullptr) ii.ppEnabledExtensionNames = SDL_Vulkan_GetInstanceExtensions(&ii.enabledExtensionCount);
        check(create(&ii, nullptr, &instance), "vkCreateInstance");
#define X(N) N = reinterpret_cast<PFN_vk##N>(get(instance, "vk" #N));
        GT_VK_INSTANCE_FUNCTIONS(X)
#undef X
        if (shown != nullptr && !SDL_Vulkan_CreateSurface(shown, instance, nullptr, &surface))
            throw std::runtime_error(std::string("Vulkan surface: ") + SDL_GetError());

        uint32_t count = 0;
        EnumeratePhysicalDevices(instance, &count, nullptr);
        std::vector<VkPhysicalDevice> devices(count);
        EnumeratePhysicalDevices(instance, &count, devices.data());
        const auto lower = [](std::string s) {
            for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            return s;
        };
        const std::string wanted = lower(wanted_card);
        int best = -1;
        for (VkPhysicalDevice pd : devices) {
            VkPhysicalDeviceProperties p;
            GetPhysicalDeviceProperties(pd, &p);
            VkPhysicalDeviceFeatures f;
            GetPhysicalDeviceFeatures(pd, &f);
            if (!can_draw(p, f)) continue;
            uint32_t n = 0;
            GetPhysicalDeviceQueueFamilyProperties(pd, &n, nullptr);
            std::vector<VkQueueFamilyProperties> families(n);
            GetPhysicalDeviceQueueFamilyProperties(pd, &n, families.data());
            for (uint32_t i = 0; i < n; ++i) {
                VkBool32 presents = VK_TRUE;
                if (surface != VK_NULL_HANDLE) GetPhysicalDeviceSurfaceSupportKHR(pd, i, surface, &presents);
                if ((families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) == 0 || !presents) continue;
                const int score = !wanted.empty() && lower(p.deviceName).find(wanted) != std::string::npos ? 4
                                  : p.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 3
                                  : p.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 2
                                  : p.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU ? 0 : 1;
                if (score <= best) continue;
                best = score;
                physical = pd;
                properties = p;
                family = i;
            }
        }
        if (best < 0 || (require_hardware && best < 4 && properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU)) {
            if (surface != VK_NULL_HANDLE) DestroySurfaceKHR(instance, surface, nullptr);  // the fallback makes its own
            throw std::runtime_error(best < 0 ? "Vulkan: no usable device"
                                              : std::string("Vulkan: only a software device, ") + properties.deviceName);
        }
        GetPhysicalDeviceMemoryProperties(physical, &memory);

        const float priority = 1.0f;
        VkDeviceQueueCreateInfo qi{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
        qi.queueFamilyIndex = family;
        qi.queueCount = 1;
        qi.pQueuePriorities = &priority;
        VkPhysicalDeviceFeatures features{};
        features.depthClamp = features.shaderClipDistance = VK_TRUE;
        VkPhysicalDeviceFeatures has;
        GetPhysicalDeviceFeatures(physical, &has);
        has_bc = (features.textureCompressionBC = has.textureCompressionBC) != 0;
        has_anisotropy = (features.samplerAnisotropy = has.samplerAnisotropy) != 0;
        const char* const swap = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
        VkDeviceCreateInfo di{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
        di.queueCreateInfoCount = 1;
        di.pQueueCreateInfos = &qi;
        di.pEnabledFeatures = &features;
        di.enabledExtensionCount = surface != VK_NULL_HANDLE ? 1 : 0;
        di.ppEnabledExtensionNames = &swap;
        check(CreateDevice(physical, &di, nullptr, &device), "vkCreateDevice");
#define X(N) N = reinterpret_cast<PFN_vk##N>(GetDeviceProcAddr(device, "vk" #N));
        GT_VK_FUNCTIONS(X)
#undef X
        GetDeviceQueue(device, family, 0, &queue);
        uint32_t families = 0;
        GetPhysicalDeviceQueueFamilyProperties(physical, &families, nullptr);
        std::vector<VkQueueFamilyProperties> of(families);
        GetPhysicalDeviceQueueFamilyProperties(physical, &families, of.data());
        stamp_bits = properties.limits.timestampPeriod > 0 ? of[family].timestampValidBits : 0;
    }

    VkDescriptorSetLayout set_layout(std::initializer_list<VkDescriptorType> types, VkShaderStageFlags stages) {
        std::vector<VkDescriptorSetLayoutBinding> b;
        for (VkDescriptorType t : types) b.push_back({static_cast<uint32_t>(b.size()), t, 1, stages, nullptr});
        VkDescriptorSetLayoutCreateInfo i{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        i.bindingCount = static_cast<uint32_t>(b.size());
        i.pBindings = b.data();
        VkDescriptorSetLayout l;
        check(CreateDescriptorSetLayout(device, &i, nullptr, &l), "vkCreateDescriptorSetLayout");
        return l;
    }
    VkDescriptorPool descriptor_pool(VkDescriptorType type, uint32_t sets, uint32_t each) {
        const VkDescriptorPoolSize size{type, sets * each};
        VkDescriptorPoolCreateInfo i{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
        i.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        i.maxSets = sets;
        i.poolSizeCount = 1;
        i.pPoolSizes = &size;
        VkDescriptorPool p;
        check(CreateDescriptorPool(device, &i, nullptr, &p), "vkCreateDescriptorPool");
        return p;
    }
    template <size_t N>
    VkShaderModule shader(const uint32_t (&code)[N]) {
        VkShaderModuleCreateInfo i{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        i.codeSize = sizeof code;
        i.pCode = code;
        VkShaderModule m;
        check(CreateShaderModule(device, &i, nullptr, &m), "vkCreateShaderModule");
        return m;
    }

    void make_layouts() {
        VkAttachmentDescription at[2]{};
        for (VkAttachmentDescription& a : at) {
            a.samples = VK_SAMPLE_COUNT_1_BIT;
            a.loadOp = a.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
            a.storeOp = a.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
        }
        at[0].format = kColour;
        at[0].initialLayout = at[0].finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        at[1].format = kDepth;
        at[1].initialLayout = at[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        const VkAttachmentReference colour{0, at[0].finalLayout}, depth{1, at[1].finalLayout};
        VkSubpassDescription sub{};
        sub.colorAttachmentCount = 1;
        sub.pColorAttachments = &colour;
        sub.pDepthStencilAttachment = &depth;
        const VkPipelineStageFlags stages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                                            VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        const VkAccessFlags access = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                                     VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        const VkSubpassDependency dep{VK_SUBPASS_EXTERNAL, 0, stages, stages, access, access, 0};
        VkRenderPassCreateInfo ri{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
        ri.attachmentCount = 2;
        ri.pAttachments = at;
        ri.subpassCount = 1;
        ri.pSubpasses = &sub;
        ri.dependencyCount = 1;
        ri.pDependencies = &dep;
        check(CreateRenderPass(device, &ri, nullptr, &pass), "vkCreateRenderPass");

        const VkShaderStageFlags both = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        frame_layout = set_layout({VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
                                   VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}, both);
        texture_layout = set_layout({VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER}, VK_SHADER_STAGE_FRAGMENT_BIT);
        const VkDescriptorType picture = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        car_layout = set_layout({picture, picture, picture, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}, VK_SHADER_STAGE_FRAGMENT_BIT);
        const VkDescriptorSetLayout sets[3] = {frame_layout, texture_layout, car_layout};
        const VkPushConstantRange push{both, 0, 24};
        VkPipelineLayoutCreateInfo li{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        li.setLayoutCount = 3;
        li.pSetLayouts = sets;
        li.pushConstantRangeCount = 1;
        li.pPushConstantRanges = &push;
        check(CreatePipelineLayout(device, &li, nullptr, &layout), "vkCreatePipelineLayout");
        const VkDescriptorSetLayout games_car[3] = {frame_layout, texture_layout, texture_layout};
        li.pSetLayouts = games_car;
        check(CreatePipelineLayout(device, &li, nullptr, &games_car_layout), "vkCreatePipelineLayout");
        const VkDescriptorPoolSize of_frames[2] = {{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, kFrames * 4}, {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, kFrames}};
        VkDescriptorPoolCreateInfo fi{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
        fi.maxSets = kFrames;
        fi.poolSizeCount = 2;
        fi.pPoolSizes = of_frames;
        check(CreateDescriptorPool(device, &fi, nullptr, &frame_pool), "vkCreateDescriptorPool");
        texture_pool = descriptor_pool(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 16384, 2);
        raw_vert = shader(kGpuGeVertexSpirv);
        ready_vert = shader(kGpuGeReadyVertexSpirv);
        frag = shader(kGpuGeFragmentSpirv);
        car_vert = shader(kGpuCarVertexSpirv);
        car_frag = shader(kGpuCarFragmentSpirv);
        games_car_vert = shader(kGpuGeCarVertexSpirv);
        games_car_frag = shader(kGpuGeCarFragmentSpirv);
        VkSamplerCreateInfo si{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        si.maxLod = VK_LOD_CLAMP_NONE;
        check(CreateSampler(device, &si, nullptr, &sampler), "vkCreateSampler");
        si.magFilter = si.minFilter = VK_FILTER_LINEAR;
        si.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        check(CreateSampler(device, &si, nullptr, &drawing_sampler), "vkCreateSampler");
        si.anisotropyEnable = has_anisotropy;
        si.maxAnisotropy = has_anisotropy ? std::min(properties.limits.maxSamplerAnisotropy, 8.0f) : 1.0f;
        check(CreateSampler(device, &si, nullptr, &car_sampler), "vkCreateSampler");
        si.anisotropyEnable = VK_FALSE;
        si.addressModeU = si.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        check(CreateSampler(device, &si, nullptr, &ball_sampler), "vkCreateSampler");
    }

    uint32_t memory_type(uint32_t allowed, VkMemoryPropertyFlags wanted) const {
        for (uint32_t i = 0; i < memory.memoryTypeCount; ++i)
            if ((allowed >> i & 1u) != 0 && (memory.memoryTypes[i].propertyFlags & wanted) == wanted) return i;
        if ((wanted & VK_MEMORY_PROPERTY_HOST_CACHED_BIT) != 0) return memory_type(allowed, wanted & ~VkMemoryPropertyFlags{VK_MEMORY_PROPERTY_HOST_CACHED_BIT});
        throw std::runtime_error("Vulkan: no suitable memory type");
    }
    // `extra`: HOST_CACHED for a buffer the CPU reads. The others are slow to read, by a factor of 50 and more.
    // `own`: gets the memory, to be given back.
    Buffer make_buffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags extra = 0, VkDeviceMemory* own = nullptr) {
        VkBufferCreateInfo i{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        i.size = size;
        i.usage = usage;
        Buffer b;
        check(CreateBuffer(device, &i, nullptr, &b.handle), "vkCreateBuffer");
        VkMemoryRequirements need;
        GetBufferMemoryRequirements(device, b.handle, &need);
        VkMemoryAllocateInfo a{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        a.allocationSize = need.size;
        a.memoryTypeIndex =
            memory_type(need.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | extra);
        VkDeviceMemory m;
        const VkResult r = AllocateMemory(device, &a, nullptr, &m);
        if (r != VK_SUCCESS) DestroyBuffer(device, b.handle, nullptr);
        check(r, "vkAllocateMemory");
        if (own != nullptr) *own = m;
        check(BindBufferMemory(device, b.handle, m, 0), "vkBindBufferMemory");
        void* p;
        check(MapMemory(device, m, 0, VK_WHOLE_SIZE, 0, &p), "vkMapMemory");
        b.data = static_cast<uint8_t*>(p);
        return b;
    }
    template <size_t N>
    std::array<VkCommandBuffer, N> command_buffers() {
        VkCommandPoolCreateInfo pi{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
        pi.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        pi.queueFamilyIndex = family;
        VkCommandPool pool;
        check(CreateCommandPool(device, &pi, nullptr, &pool), "vkCreateCommandPool");
        VkCommandBufferAllocateInfo ai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
        ai.commandPool = pool;
        ai.commandBufferCount = N;
        std::array<VkCommandBuffer, N> c;
        check(AllocateCommandBuffers(device, &ai, c.data()), "vkAllocateCommandBuffers");
        return c;
    }
    VkFence signalled_fence() {
        VkFenceCreateInfo fi{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
        fi.flags = VK_FENCE_CREATE_SIGNALED_BIT;
        VkFence f;
        check(CreateFence(device, &fi, nullptr, &f), "vkCreateFence");
        return f;
    }
    VkDescriptorSet frame_set(const Frame& f) {
        VkDescriptorSetAllocateInfo si{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
        si.descriptorPool = frame_pool;
        si.descriptorSetCount = 1;
        si.pSetLayouts = &frame_layout;
        VkDescriptorSet set;
        check(AllocateDescriptorSets(device, &si, &set), "vkAllocateDescriptorSets");
        const VkDescriptorBufferInfo bi[3] = {
            {f.draws.handle, 0, VK_WHOLE_SIZE}, {f.vertices.handle, 0, VK_WHOLE_SIZE}, {f.poses.handle, 0, VK_WHOLE_SIZE}};
        VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        w.dstSet = set;
        w.descriptorCount = 3;
        w.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        w.pBufferInfo = bi;
        UpdateDescriptorSets(device, 1, &w, 0, nullptr);
        return set;
    }
    void make_frame(Frame& f) {
        const auto c = command_buffers<3>();
        f.cmd = c[0];
        f.upload_cmd = c[1];
        f.keep_cmd = c[2];
        f.again = command_buffers<1>()[0];  // from a pool of its own: another thread records it
        f.fence = signalled_fence();
        f.acquired = semaphore();
        f.vertices = make_buffer(kVertexBytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
        f.indices = make_buffer(kIndexBytes, VK_BUFFER_USAGE_INDEX_BUFFER_BIT);
        f.draws = make_buffer(kDrawBytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
        f.uploads = make_buffer(kUploadBytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT);
        f.poses = make_buffer(kPoseBytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
        f.set = frame_set(f);
    }
    VkSemaphore semaphore() {
        VkSemaphoreCreateInfo i{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        VkSemaphore s;
        check(CreateSemaphore(device, &i, nullptr, &s), "vkCreateSemaphore");
        return s;
    }

    // ---- images -------------------------------------------------------------------------------------------
    Texture make_image(uint32_t w, uint32_t h, uint32_t levels, VkFormat format, VkImageUsageFlags usage, bool own = false) {
        VkImageCreateInfo i{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        i.imageType = VK_IMAGE_TYPE_2D;
        i.format = format;
        i.extent = {w, h, 1};
        i.mipLevels = levels;
        i.arrayLayers = 1;
        i.samples = VK_SAMPLE_COUNT_1_BIT;
        i.usage = usage;
        Texture t;
        t.width = w;
        t.height = h;
        t.levels = levels;
        check(CreateImage(device, &i, nullptr, &t.image), "vkCreateImage");
        VkMemoryRequirements need;
        GetImageMemoryRequirements(device, t.image, &need);
        // Images live as long as the backend, so memory is only ever handed out, from large blocks: an allocation of
        // its own for each takes over half a millisecond on some drivers.
        const uint32_t type = memory_type(need.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        Block alone;  // HD pictures: given back when they are released
        Block& block = own ? alone : blocks[type];
        VkDeviceSize at = (block.used + need.alignment - 1) / need.alignment * need.alignment;
        if (at + need.size > block.size) {
            VkMemoryAllocateInfo a{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
            a.allocationSize = block.size = own ? need.size : std::max<VkDeviceSize>(need.size, 32u << 20);
            a.memoryTypeIndex = type;
            const VkResult r = AllocateMemory(device, &a, nullptr, &block.memory);
            if (r != VK_SUCCESS) DestroyImage(device, t.image, nullptr), block = {};
            check(r, "vkAllocateMemory");
            at = 0;
        }
        block.used = at + need.size;
        t.memory = own ? block.memory : VK_NULL_HANDLE;
        check(BindImageMemory(device, t.image, block.memory, at), "vkBindImageMemory");
        VkImageViewCreateInfo v{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        v.image = t.image;
        v.viewType = VK_IMAGE_VIEW_TYPE_2D;
        v.format = format;
        v.subresourceRange = {aspect(format), 0, levels, 0, 1};
        check(CreateImageView(device, &v, nullptr, &t.view), "vkCreateImageView");
        return t;
    }
    static VkImageAspectFlags aspect(VkFormat f) {
        return f == kDepth ? VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    }
    void barrier(VkCommandBuffer c, VkImage image, VkImageAspectFlags as, VkImageLayout from, VkImageLayout to) {
        VkImageMemoryBarrier b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
        b.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
        b.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
        b.oldLayout = from;
        b.newLayout = to;
        b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        b.image = image;
        b.subresourceRange = {as, 0, VK_REMAINING_MIP_LEVELS, 0, 1};
        CmdPipelineBarrier(c, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, nullptr, 0, nullptr, 1, &b);
    }

    static Shape shape(const Texture& chain, const Texture& odd) { return {chain.width, chain.height, chain.levels, odd.width, odd.height}; }

    static VkDeviceSize level_bytes(const ge::TextureLevel& l, bool bc7) {
        return bc7 ? VkDeviceSize{(l.width + 3) / 4} * ((l.height + 3) / 4) * 16 : VkDeviceSize{l.width} * l.height * 4;
    }

    // Copies levels to `t`, or to a new image when it is empty: as its mip levels, or below each other.
    Texture upload(Texture t, const ge::TextureLevel* levels, uint32_t count, bool stacked, bool bc7 = false) {
        uint32_t height = levels[0].height, width = levels[0].width;
        for (uint32_t i = 1; i < count && stacked; ++i) {
            height += levels[i].height;
            width = std::max(width, levels[i].width);
        }
        if (t.image == VK_NULL_HANDLE)
            t = make_image(width, height, stacked ? 1 : count, kColour, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT);
        Frame& f = frames[current];
        if (bc7) f.uploads.used = (f.uploads.used + 15) & ~VkDeviceSize{15};
        std::array<VkBufferImageCopy, 13> regions{};
        int32_t y = 0;
        for (uint32_t i = 0; i < count && levels[i].rgba8 != nullptr; ++i) {
            const ge::TextureLevel& l = levels[i];
            if (bc7) f.uploads.used = (f.uploads.used + 15) & ~VkDeviceSize{15};
            const size_t n = static_cast<size_t>(level_bytes(l, bc7));
            std::memcpy(f.uploads.data + f.uploads.used, l.rgba8, n);
            regions[i].bufferOffset = f.uploads.used;
            regions[i].imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, stacked ? 0 : i, 0, 1};
            if (stacked) regions[i].imageOffset.y = y;
            regions[i].imageExtent = {l.width, l.height, 1};
            f.uploads.used += n;
            y += static_cast<int32_t>(l.height);
        }
        f.uploads.used = (f.uploads.used + 511) & ~VkDeviceSize{511};
        barrier(f.upload_cmd, t.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        if (levels[0].rgba8 != nullptr)
            CmdCopyBufferToImage(f.upload_cmd, f.uploads.handle, t.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, count, regions.data());
        barrier(f.upload_cmd, t.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        return t;
    }

    GuestTexture make_texture(const ge::TextureUpload& up) {
        const ge::TextureLevel* const l = up.levels;
        const uint32_t count = std::min(up.level_count, 8u);
        VkDeviceSize bytes = 1024;
        for (uint32_t i = 0; i < count; ++i) bytes += VkDeviceSize{l[i].width} * l[i].height * 4;
        reserve(0, 0, 0, bytes);
        uint32_t regular = 1;
        while (regular < count && std::max(l[0].width, l[0].height) >> regular != 0 &&
               l[regular].width == std::max(l[0].width >> regular, 1u) && l[regular].height == std::max(l[0].height >> regular, 1u))
            ++regular;
        Shape need{l[0].width, l[0].height, regular, 0, 0};
        for (uint32_t i = regular; i < count; ++i) {
            need[3] = std::max(need[3], l[i].width);
            need[4] += l[i].height;
        }
        GuestTexture t;
        if (const auto it = spare.find(need); it != spare.end() && !it->second.empty()) {
            t = it->second.back();
            it->second.pop_back();
        }
        t.levels = count;
        t.odd_sizes[0] = t.odd_sizes[1] = 0;
        t.chain = upload(t.chain, l, regular, false);
        if (regular < count) t.odd = upload(t.odd, l + regular, count - regular, true);
        for (uint32_t i = regular; i < count; ++i)
            t.odd_sizes[i / 4] |= static_cast<uint32_t>(std::countr_zero(l[i].width) | std::countr_zero(l[i].height) << 4) << (8 * (i % 4));
        ++counted.uploads;
        if (t.chain.set != VK_NULL_HANDLE) return t;
        describe(t, regular < count ? t.odd.view : t.chain.view, sampler);
        return t;
    }

    // A picture of an HD pack or a drawing: levels that halve down to 1x1, the larger ones in memory of their own.
    // A letter or an icon is small and one of many: those are kept and used again like the game's textures.
    GuestTexture make_hd_texture(const ge::TextureUpload& up) {
        const uint32_t count = std::min(up.level_count, 13u);
        VkDeviceSize bytes = 1024;
        for (uint32_t i = 0; i < count; ++i) bytes += level_bytes(up.levels[i], up.bc7);
        reserve(0, 0, 0, up.levels[0].rgba8 != nullptr ? bytes : 1024);
        const bool own = !up.drawing || bytes > kKeptDrawing;
        GuestTexture t;
        if (const auto it = spare.find({up.levels[0].width, up.levels[0].height, count, ~0u, 0}); !own && it != spare.end() && !it->second.empty()) {
            t = it->second.back();
            it->second.pop_back();
        }
        t.hd = true;
        t.levels = count;
        t.drawing = up.drawing;
        t.bc7 = up.bc7;
        t.share[0] = up.share_u;
        t.share[1] = up.share_v;
        if (t.chain.image == VK_NULL_HANDLE)
            t.chain = make_image(up.levels[0].width, up.levels[0].height, count, up.bc7 ? kColourBlock : kColour,
                                 VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT, own);
        t.chain = upload(t.chain, up.levels, count, false, up.bc7);
        ++counted.uploads;
        if (t.chain.set != VK_NULL_HANDLE) return t;
        if (!hd_sets.empty()) {
            t.chain.set = hd_sets.back();
            hd_sets.pop_back();
        }
        describe(t, t.chain.view, up.drawing ? drawing_sampler : sampler);
        return t;
    }
    void upload_rows(const GuestTexture& t, uint32_t level, uint32_t first_row, const ge::TextureLevel& rows) {
        const VkDeviceSize n = level_bytes(rows, t.bc7);
        reserve(0, 0, 0, n + 1024);
        Frame& f = frames[current];
        if (t.bc7) f.uploads.used = (f.uploads.used + 15) & ~VkDeviceSize{15};
        std::memcpy(f.uploads.data + f.uploads.used, rows.rgba8, n);
        VkBufferImageCopy region{};
        region.bufferOffset = f.uploads.used;
        region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, level, 0, 1};
        region.imageOffset.y = static_cast<int32_t>(first_row);
        region.imageExtent = {rows.width, rows.height, 1};
        f.uploads.used = (f.uploads.used + n + 511) & ~VkDeviceSize{511};
        const VkImageLayout to = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, read = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        barrier(f.upload_cmd, t.chain.image, VK_IMAGE_ASPECT_COLOR_BIT, read, to);
        CmdCopyBufferToImage(f.upload_cmd, f.uploads.handle, t.chain.image, to, 1, &region);
        barrier(f.upload_cmd, t.chain.image, VK_IMAGE_ASPECT_COLOR_BIT, to, read);
    }

    // The set a draw binds for `t`, allocated unless it has one to reuse.
    void describe(GuestTexture& t, VkImageView odd, VkSampler with) {
        if (t.chain.set == VK_NULL_HANDLE) {
            VkDescriptorSetAllocateInfo si{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
            si.descriptorPool = texture_pool;
            si.descriptorSetCount = 1;
            si.pSetLayouts = &texture_layout;
            check(AllocateDescriptorSets(device, &si, &t.chain.set), "vkAllocateDescriptorSets");
        }
        const VkImageLayout read = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        const VkDescriptorImageInfo ii[2] = {{with, t.chain.view, read}, {with, odd, read}};
        VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        w.dstSet = t.chain.set;
        w.descriptorCount = 2;
        w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        w.pImageInfo = ii;
        UpdateDescriptorSets(device, 1, &w, 0, nullptr);
    }

    static constexpr VkImageUsageFlags kColourUse = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
                                                    VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    static constexpr VkImageUsageFlags kDepthUse =
        VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    Texture make_colour(VkCommandBuffer c) {
        const Texture t = make_image(kWidth * scale, kHeight * scale, 1, kColour, kColourUse);
        barrier(c, t.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        return t;
    }
    Texture make_depth(VkCommandBuffer c) {
        const Texture t = make_image(kWidth * scale, kHeight * scale, 1, kDepth, kDepthUse);
        clear_depth(c, t.image);
        return t;
    }
    void clear_depth(VkCommandBuffer c, VkImage image) {
        barrier(c, image, aspect(kDepth), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        const VkClearDepthStencilValue zero{};
        const VkImageSubresourceRange all{aspect(kDepth), 0, 1, 0, 1};
        CmdClearDepthStencilImage(c, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &zero, 1, &all);
        barrier(c, image, aspect(kDepth), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
    }
    VkFramebuffer make_framebuffer(VkRenderPass rp, std::initializer_list<VkImageView> views, uint32_t width, uint32_t height) {
        VkFramebufferCreateInfo i{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
        i.renderPass = rp;
        i.attachmentCount = static_cast<uint32_t>(views.size());
        i.pAttachments = views.begin();
        i.width = width;
        i.height = height;
        i.layers = 1;
        VkFramebuffer fb;
        check(CreateFramebuffer(device, &i, nullptr, &fb), "vkCreateFramebuffer");
        return fb;
    }
    Surface make_surface(const Texture& colour, const Texture& depth) {
        return {colour, depth, make_framebuffer(pass, {colour.view, depth.view}, kWidth * scale, kHeight * scale)};
    }

    // The framebuffer image at a guest address, with what the CPU wrote there since (movies, transfers). To be called
    // before drawing: the GPU does not write to guest memory, so later changes there are the CPU's.
    Target& target(uint32_t address, ge::PixelFormat format) {
        const auto [it, made] = targets.try_emplace(canonical(address));
        Target& t = it->second;
        if (t.format != format) {
            t.format = format;
            if (!made) t.guest_hash = guest_hash(t, canonical(address));  // the same memory, but another part of it
        }
        if (made) {
            t.colour = make_colour(frames[current].upload_cmd);
        }
        if (!t.looked) take_picture(t, canonical(address));
        return t;
    }
    static uint32_t target_bytes(const Target& t) { return kWidth * kHeight * (t.format == ge::PixelFormat::Rgba8888 ? 4u : 2u); }
    static uint64_t hash(const uint8_t* p, uint32_t bytes) {
        uint64_t h = 0xCBF29CE484222325ull;
        for (uint32_t i = 0; i < bytes; i += 8) {
            uint64_t v;
            std::memcpy(&v, p + i, 8);
            h = std::rotl((h ^ v) * 0x9E3779B97F4A7C15ull, 31);
        }
        return h;
    }
    uint64_t guest_hash(const Target& t, uint32_t address) const {
        const uint8_t* const p = guest.ptr(0x04000000u | address, target_bytes(t));
        return p != nullptr ? hash(p, target_bytes(t)) : 0;
    }
    void take_picture(Target& t, uint32_t address) {
        const uint32_t bytes = target_bytes(t), size = bytes / (kWidth * kHeight);
        const ge::PixelFormat format = t.format;
        const uint8_t* const p = guest.ptr(0x04000000u | address, bytes);
        t.looked = true;
        if (p == nullptr) return;
        const uint64_t found = hash(p, bytes);
        if (found == t.guest_hash) return;
        t.guest_hash = found;
        t.drawn = false;
        now.whole = false;
        std::vector<uint32_t> px(size_t{kWidth} * kHeight);
        for (size_t i = 0; i < px.size(); ++i) px[i] = guest_pixel(p + i * size, format);
        const ge::TextureLevel level{reinterpret_cast<const uint8_t*>(px.data()), kWidth, kHeight};
        const Texture& from = t.picture = upload(t.picture, &level, 1, false);
        Frame& f = frames[current];
        const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier(f.upload_cmd, from.image, colour, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        barrier(f.upload_cmd, t.colour.image, colour, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageBlit b{};
        b.srcSubresource = b.dstSubresource = {colour, 0, 0, 1};
        b.srcOffsets[1] = {static_cast<int32_t>(kWidth), static_cast<int32_t>(kHeight), 1};
        b.dstOffsets[1] = {static_cast<int32_t>(kWidth * scale), static_cast<int32_t>(kHeight * scale), 1};
        CmdBlitImage(f.upload_cmd, from.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, t.colour.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                     1, &b, VK_FILTER_NEAREST);
        barrier(f.upload_cmd, t.colour.image, colour, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    }

    // Puts what was drawn into guest memory, before something reads or changes this range.
    bool guest_access(uint32_t address, uint32_t bytes, bool write) {
        if ((address & 0x1C000000u) != 0x04000000u) return false;
        address = canonical(address);
        bool any = false;
        for (auto& [at, t] : targets) {
            const uint32_t size = target_bytes(t);
            if (address >= at + size || at >= address + bytes) continue;
            if (t.drawn) {
                uint8_t* const p = guest.ptr(0x04000000u | at, size);
                end_pass();
                t.drawn = false;
                if (p != nullptr && hash(p, size) == t.guest_hash) {  // else the CPU uses the memory for something new
                    const std::vector<uint32_t> px = read(at, t.format, 1);
                    for (uint32_t y = 0; y < 272; ++y)
                        for (uint32_t x = 0; x < 480; ++x)
                            put_guest_pixel(p + size_t{y * kWidth + x} * (size / (kWidth * kHeight)), t.format,
                                            px[size_t{y} * 480 + x], state.dither_enable ? state.dither_matrix[(y & 3) * 4 + (x & 3)] : 0);
                    t.guest_hash = hash(p, size);
                    any = true;
                }
            }
            if (write) t.looked = false;
        }
        return any;
    }
    // Stores a colour as the GE does: dithered, unless the format can hold it as it is.
    static void put_guest_pixel(uint8_t* p, ge::PixelFormat format, uint32_t c, int dither) {
        if (format == ge::PixelFormat::Rgba8888) {
            std::memcpy(p, &c, 4);
            return;
        }
        const auto part = [&](int shift, int bits) {
            const int v = static_cast<int>(c >> shift & 255u), stored = v >> (8 - bits);
            const int shown = stored << (8 - bits) | stored >> std::max(2 * bits - 8, 0);
            return static_cast<uint32_t>(bits == 1 || shown == v ? stored : std::clamp(v + dither, 0, 255) >> (8 - bits));
        };
        const uint32_t v = format == ge::PixelFormat::Rgb565     ? part(0, 5) | part(8, 6) << 5 | part(16, 5) << 11
                           : format == ge::PixelFormat::Rgba5551 ? part(0, 5) | part(8, 5) << 5 | part(16, 5) << 10 | part(24, 1) << 15
                                                                 : part(0, 4) | part(8, 4) << 4 | part(16, 4) << 8 | part(24, 4) << 12;
        const uint16_t half = static_cast<uint16_t>(v);
        std::memcpy(p, &half, 2);
    }
    static uint32_t guest_pixel(const uint8_t* p, ge::PixelFormat format) {
        const uint32_t v = static_cast<uint32_t>(p[0] | p[1] << 8);
        const auto widen = [](uint32_t c, uint32_t max) { return c * 255u / max; };
        switch (format) {
        case ge::PixelFormat::Rgb565: return widen(v & 31, 31) | widen(v >> 5 & 63, 63) << 8 | widen(v >> 11, 31) << 16 | 0xFF000000u;
        case ge::PixelFormat::Rgba5551:
            return widen(v & 31, 31) | widen(v >> 5 & 31, 31) << 8 | widen(v >> 10 & 31, 31) << 16 | (v >> 15) * 0xFF000000u;
        case ge::PixelFormat::Rgba4444: return (v & 15) * 17 | (v >> 4 & 15) * 17 << 8 | (v >> 8 & 15) * 17 << 16 | (v >> 12) * 17 << 24;
        default: return v | static_cast<uint32_t>(p[2]) << 16 | static_cast<uint32_t>(p[3]) << 24;
        }
    }
    Surface& surface_at(uint32_t depth_address) {
        Target& t = target(fb_addr, fb_format);
        const uint32_t at = canonical(depth_address);
        Surface& s = t.surfaces[at];
        if (s.framebuffer != VK_NULL_HANDLE) return s;
        const auto [it, made] = depths.try_emplace(at);
        if (made) it->second = make_depth(frames[current].upload_cmd);
        return s = make_surface(t.colour, it->second);
    }

    // ---- recording ----------------------------------------------------------------------------------------
    void begin() {
        for (const Out& o : outs)  // pictures of older game frames, which may use what is reused now
            if (o.slot != ~0u && o.slot != newer.slot) check(WaitForFences(device, 1, &o.fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
        Frame& f = frames[current];
        {
            const Waiting waiting{*this};
            check(WaitForFences(device, 1, &f.fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
        }
        read_stamps(current);
        if (most_per_second == 0 || f.freed_after != kept_frames) {
            for (const GuestTexture& t : f.free_textures) {
                if (t.chain.memory == VK_NULL_HANDLE) {
                    spare[t.hd ? Shape{t.chain.width, t.chain.height, t.chain.levels, ~0u, 0} : shape(t.chain, t.odd)].push_back(t);
                    continue;
                }
                DestroyImageView(device, t.chain.view, nullptr);
                DestroyImage(device, t.chain.image, nullptr);
                FreeMemory(device, t.chain.memory, nullptr);
                hd_sets.push_back(t.chain.set);
            }
            f.free_textures.clear();
        }
        f.vertices.used = f.indices.used = f.draws.used = f.uploads.used = 0;
        VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        check(BeginCommandBuffer(f.upload_cmd, &bi), "vkBeginCommandBuffer");
        check(BeginCommandBuffer(f.cmd, &bi), "vkBeginCommandBuffer");
        stamp_first();
        if (tracks) {
            tracks->begin_frame(current, f.upload_cmd);
            use_shade(f);
        }
        bound_target = bound_depth = ~0u;
        counted = {};
        if (now.steps.empty()) {
            now.whole = true;
            now.scene_end = 0;
            flat_first = scene_over = false;
            now.effects = 0;
        }
        for (auto& [at, t] : targets) t.looked = false;
        ++frame_number;
    }
    // Records what was collected for the bound surface. `finished`: nothing more comes into it, so a scene
    // in it gets its effects now, before anything is drawn elsewhere: another surface may have the same picture.
    void end_pass(bool finished = false) {
        flush_batch();
        draw_glass();
        const bool effects_now = now.scene_end != 0 && now.effects == 0 && (finished || scene_over) && wanted_effects() != 0;
        if (bound_target == ~0u && !effects_now) return;
        bound_target = ~0u;
        if (effects_now) {
            now.scene_end = std::max(now.scene_end, pass_begin);  // when the frame took more than one submit
            now.effects = wanted_effects();
            prepare_post(*bound_surface);
            prepare_post(out);
        }
        if (scene_only && now.scene_end != 0) {
            const auto first = now.steps.begin() + static_cast<std::ptrdiff_t>(std::max(now.scene_end, pass_begin));
            now.steps.erase(std::remove_if(first, now.steps.end(), [](const Step& s) { return !s.host; }), now.steps.end());
        }
        const Frame& f = frames[current];
        record(f.cmd, f, *bound_surface, std::span(now.steps).subspan(pass_begin), now.scene_end - std::min(now.scene_end, pass_begin),
               effects_now ? now.effects : 0, false, now.batches.draws);
        pass_begin = now.steps.size();
    }
    // Draws the steps; `what` of post.frag comes after the first `scene` of them.
    void record(VkCommandBuffer c, const Frame& f, const Surface& s, std::span<const Step> steps, size_t scene, uint32_t what, bool again,
                std::span<const GeDraw> draws) {
        const auto draw_steps = [&](std::span<const Step> part) {
            if (part.empty()) return;
            CmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &f.set, 0, nullptr);
            begin_pass(c, s.framebuffer);
            Step last;
            for (const Step& k : part) run(c, f, k, last, again);
            CmdEndRenderPass(c);
        };
        if (what == 0) return draw_steps(steps);
        draw_steps(steps.first(scene));
        draw_effects(c, s, what, draws);
        draw_steps(steps.subspan(scene));
    }

    // ---- effects ------------------------------------------------------------------------------------------
    enum : uint32_t { kFxaa = 1, kSmaa = 2, kGrade = 4, kBloom = 8, kVignette = 16, kLook = 32 };  // post.frag
    uint32_t wanted_effects() const { return wanted_effects_of(flat_first); }
    uint32_t wanted_effects_of(bool behind) const {
        const bool cheap = tracks && tracks->track() != nullptr && tracks->detail() == TrackDetail::Lower;
        const uint32_t smooth_edges = effects.antialiasing == Antialiasing::Off ? 0u : effects.antialiasing == Antialiasing::Fxaa || cheap ? kFxaa : kSmaa;
        // A car in front of a menu's picture is not to change that picture.
        return behind ? smooth_edges : smooth_edges | (effects.colour_grade ? kGrade : 0u) | (effects.bloom ? kBloom : 0u) | (effects.vignette ? kVignette : 0u) |
                                           (effects.look != Look{} ? kLook : 0u);
    }
    PostImage post_image(VkFormat format, uint32_t width, uint32_t height, VkImageUsageFlags usage = 0, bool own = false) {
        PostImage p;
        p.image = make_image(width, height, 1, format, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | usage, own);
        return p;
    }
    // Those as large as the picture. `own`: with memory that can be given back.
    void make_post_images(bool own) {
        const uint32_t w = kWidth * scale, h = kHeight * scale;
        scene_copy = post_image(kColour, w, h, VK_IMAGE_USAGE_TRANSFER_DST_BIT, own);
        edges = post_image(VK_FORMAT_R8G8_UNORM, w, h, 0, own);
        edges.framebuffer = make_framebuffer(edge_pass, {edges.image.view}, w, h);
        weights = post_image(kColour, w, h, 0, own);
        weights.framebuffer = make_framebuffer(post_pass, {weights.image.view}, w, h);
    }
    void make_post() {
        for (const VkFormat format : {VK_FORMAT_R8G8_UNORM, kColour}) {
            VkAttachmentDescription at{};
            at.format = format;
            at.samples = VK_SAMPLE_COUNT_1_BIT;
            at.loadOp = at.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;  // every pass covers its image
            at.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
            at.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
            at.finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            const VkAttachmentReference colour{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
            VkSubpassDescription sub{};
            sub.colorAttachmentCount = 1;
            sub.pColorAttachments = &colour;
            const VkPipelineStageFlags write = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, read = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
            const VkSubpassDependency deps[2] = {
                {VK_SUBPASS_EXTERNAL, 0, write | read, write, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, 0},
                {0, VK_SUBPASS_EXTERNAL, write, read, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT, 0}};
            VkRenderPassCreateInfo ri{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
            ri.attachmentCount = 1;
            ri.pAttachments = &at;
            ri.subpassCount = 1;
            ri.pSubpasses = &sub;
            ri.dependencyCount = 2;
            ri.pDependencies = deps;
            check(CreateRenderPass(device, &ri, nullptr, format == kColour ? &post_pass : &edge_pass), "vkCreateRenderPass");
        }
        const VkDescriptorType sampled = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        post_set_layout = set_layout({sampled, sampled, sampled, sampled, sampled, sampled}, VK_SHADER_STAGE_FRAGMENT_BIT);
        post_pool = descriptor_pool(sampled, 64, 6);
        const VkPushConstantRange push{VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(PostPush)};
        VkPipelineLayoutCreateInfo li{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        li.setLayoutCount = 1;
        li.pSetLayouts = &post_set_layout;
        li.pushConstantRangeCount = 1;
        li.pPushConstantRanges = &push;
        check(CreatePipelineLayout(device, &li, nullptr, &post_layout), "vkCreatePipelineLayout");
        VkSamplerCreateInfo si{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        si.magFilter = si.minFilter = VK_FILTER_LINEAR;
        si.addressModeU = si.addressModeV = si.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        check(CreateSampler(device, &si, nullptr, &smooth), "vkCreateSampler");

        make_post_images(false);
        for (PostImage& g : glow) {
            g = post_image(kColour, 480, 272);
            g.framebuffer = make_framebuffer(post_pass, {g.image.view}, 480, 272);
        }
        const VkShaderModule vert = shader(kFullscreenVertexSpirv);
        const VkShaderModule frags[kPostPasses] = {shader(kPost_EDGESSpirv), shader(kPost_WEIGHTSSpirv), shader(kPost_BRIGHTSpirv),
                                                   shader(kPost_BLURSpirv), shader(kPost_FINALSpirv)};
        for (int i = 0; i < kPostPasses; ++i) post_pipelines[static_cast<size_t>(i)] = make_post_pipeline(vert, frags[i], i == kEdges ? edge_pass : post_pass);
    }
    VkPipeline make_post_pipeline(VkShaderModule vert, VkShaderModule fragment, VkRenderPass rp) {
        VkPipelineShaderStageCreateInfo stages[2]{};
        for (VkPipelineShaderStageCreateInfo& s : stages) {
            s.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
            s.pName = "main";
        }
        stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
        stages[0].module = vert;
        stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        stages[1].module = fragment;
        const VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkPipelineViewportStateCreateInfo vp{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
        vp.viewportCount = vp.scissorCount = 1;
        VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        rs.lineWidth = 1.0f;
        VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineColorBlendAttachmentState at{};
        at.colorWriteMask = 15;
        VkPipelineColorBlendStateCreateInfo cb{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
        cb.attachmentCount = 1;
        cb.pAttachments = &at;
        static constexpr VkDynamicState dynamic[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
        VkPipelineDynamicStateCreateInfo dy{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
        dy.dynamicStateCount = std::size(dynamic);
        dy.pDynamicStates = dynamic;
        VkGraphicsPipelineCreateInfo gi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        gi.stageCount = 2;
        gi.pStages = stages;
        gi.pVertexInputState = &vi;
        gi.pInputAssemblyState = &ia;
        gi.pViewportState = &vp;
        gi.pRasterizationState = &rs;
        gi.pMultisampleState = &ms;
        gi.pColorBlendState = &cb;
        gi.pDynamicState = &dy;
        gi.layout = post_layout;
        gi.renderPass = rp;
        VkPipeline p = VK_NULL_HANDLE;
        check(CreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &gi, nullptr, &p), "vkCreateGraphicsPipelines");
        return p;
    }
    void prepare_post(Surface& s) {
        if (s.set != VK_NULL_HANDLE) return;
        if (post_pass == VK_NULL_HANDLE) make_post();
        s.colour_only = make_framebuffer(post_pass, {s.colour.view}, kWidth * scale, kHeight * scale);
        VkImageViewCreateInfo v{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        v.image = s.depth.image;
        v.viewType = VK_IMAGE_VIEW_TYPE_2D;
        v.format = kDepth;
        v.subresourceRange = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1};
        check(CreateImageView(device, &v, nullptr, &s.depth_only), "vkCreateImageView");
        VkDescriptorSetAllocateInfo si{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
        si.descriptorPool = post_pool;
        si.descriptorSetCount = 1;
        si.pSetLayouts = &post_set_layout;
        check(AllocateDescriptorSets(device, &si, &s.set), "vkAllocateDescriptorSets");
        const VkImageLayout read = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        const VkDescriptorImageInfo ii[6] = {{smooth, scene_copy.image.view, read}, {sampler, s.depth_only, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL},
                                             {sampler, edges.image.view, read},     {sampler, weights.image.view, read},
                                             {smooth, glow[0].image.view, read},    {smooth, glow[1].image.view, read}};
        VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        w.dstSet = s.set;
        w.descriptorCount = 6;
        w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        w.pImageInfo = ii;
        UpdateDescriptorSets(device, 1, &w, 0, nullptr);
    }
    // How the scene's depth follows from the distance, from the last thing drawn over the whole picture in perspective.
    static void depth_of(std::span<const GeDraw> draws, float out[2]) {
        out[0] = 1.0f;
        out[1] = 0.0f;
        for (const GeDraw& d : std::views::reverse(draws)) {
            if (d.proj[2][3] == 0.0f || d.vp_scale[0] < 239.0f) continue;
            const float turn = d.proj[2][2] / d.proj[2][3];  // clip z = turn * w + proj[3][2]
            out[0] = (d.vp_scale[2] * turn + d.vp_centre[2]) / 65535.0f;
            out[1] = d.vp_scale[2] * d.proj[3][2] / 65535.0f;
            return;
        }
    }
    void draw_effects(VkCommandBuffer c, const Surface& s, uint32_t what, std::span<const GeDraw> draws) {
        const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        const VkImageLayout read = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, depth_read = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
        barrier(c, s.colour.image, colour, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        barrier(c, s.depth.image, aspect(kDepth), VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, depth_read);
        barrier(c, scene_copy.image.image, colour, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageCopy all{};
        all.srcSubresource = all.dstSubresource = {colour, 0, 0, 1};
        all.extent = {kWidth * scale, kHeight * scale, 1};
        CmdCopyImage(c, s.colour.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, scene_copy.image.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &all);
        barrier(c, scene_copy.image.image, colour, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, read);

        CmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, post_layout, 0, 1, &s.set, 0, nullptr);
        const auto cover = [&](PostPass which, VkFramebuffer fb, uint32_t width, uint32_t height, uint32_t second_blur = 0) {
            VkRenderPassBeginInfo ri{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
            ri.renderPass = which == kEdges ? edge_pass : post_pass;
            ri.framebuffer = fb;
            ri.renderArea.extent = {width, height};
            CmdBeginRenderPass(c, &ri, VK_SUBPASS_CONTENTS_INLINE);
            const VkViewport v{0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), 0.0f, 1.0f};
            CmdSetViewport(c, 0, 1, &v);
            CmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, post_pipelines[which]);
            const Look& l = effects.look;
            PostPush push{{480 * scale, 272 * scale}, what, second_blur, l.exposure, l.colour, l.warmth, l.vignette, l.grain, l.blur, l.focus, {},
                          photo_taps != 0 ? photo_taps : 48};
            if ((what & kLook) != 0) depth_of(draws, push.depth);
            CmdPushConstants(c, post_layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof push, &push);
            // A photo in pieces: Windows ends a program whose card is busy with one thing for two seconds.
            const uint32_t piece = photo_taps != 0 ? 512 : std::max(width, height);
            for (uint32_t y = 0; y < height; y += piece)
                for (uint32_t x = 0; x < width; x += piece) {
                    const VkRect2D part{{static_cast<int32_t>(x), static_cast<int32_t>(y)}, {std::min(piece, width - x), std::min(piece, height - y)}};
                    CmdSetScissor(c, 0, 1, &part);
                    CmdDraw(c, 3, 1, 0, 0);
                }
            CmdEndRenderPass(c);
        };
        const uint32_t w = kWidth * scale, h = kHeight * scale;
        if ((what & kSmaa) != 0) {
            cover(kEdges, edges.framebuffer, w, h);
            cover(kWeights, weights.framebuffer, w, h);
        }
        if ((what & kBloom) != 0) {
            cover(kBright, glow[0].framebuffer, 480, 272);
            cover(kBlur, glow[1].framebuffer, 480, 272);
            cover(kBlur, glow[0].framebuffer, 480, 272, 1);
        }
        barrier(c, s.colour.image, colour, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        cover(kFinal, s.colour_only, w, h);
        barrier(c, s.colour.image, colour, read, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        barrier(c, s.depth.image, aspect(kDepth), depth_read, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
    }
    void submit(VkSemaphore wait = VK_NULL_HANDLE, VkSemaphore signal = VK_NULL_HANDLE) {
        const GameLock lock(*this);
        end_pass();
        now.whole = false;  // unless keep_frame() has just taken it
        Frame& f = frames[current];
        if (tracks) {
            for (const CarSeen& car : track_cars)
                if (frame_number - car.frame < 30) tracks->add_car({car.place, car.night});
            tracks->end_frame(current);
        }
        if (stamped[current] != 0) CmdWriteTimestamp(f.cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, queries, current * 2 + 1);
        check(EndCommandBuffer(f.upload_cmd), "vkEndCommandBuffer");
        check(EndCommandBuffer(f.cmd), "vkEndCommandBuffer");
        const VkCommandBuffer c[3] = {f.keep_cmd, f.upload_cmd, f.cmd};
        submit_commands(std::span(c).subspan(std::exchange(f.keeps, false) ? 0 : 1), f.fence, wait, signal);
    }
    // In the middle of a game frame. The game flips right after a vblank, so what it draws from then on goes into the
    // framebuffer that present() has just put on display: the thread that shows pictures gets a copy from before.
    void submit_part() {
        const GameLock lock(*this);
        if (most_per_second != 0 && shown != VK_NULL_HANDLE && shown != kept.image) keep_shown();
        submit();
    }
    void keep_shown() {
        Frame& f = frames[current];
        const VkCommandBuffer c = f.keep_cmd;
        const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        check(BeginCommandBuffer(c, &bi), "vkBeginCommandBuffer");
        if (kept.image == VK_NULL_HANDLE) kept = make_colour(c);
        barrier(c, shown, colour, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        barrier(c, kept.image, colour, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageCopy all{};
        all.srcSubresource = all.dstSubresource = {colour, 0, 0, 1};
        all.extent = {480 * scale, 272 * scale, 1};
        CmdCopyImage(c, shown, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, kept.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &all);
        barrier(c, shown, colour, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        barrier(c, kept.image, colour, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        check(EndCommandBuffer(c), "vkEndCommandBuffer");
        f.keeps = true;
        shown = kept.image;
    }
    void submit_commands(std::span<const VkCommandBuffer> c, VkFence fence, VkSemaphore wait, VkSemaphore signal) {
        const VkPipelineStageFlags stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO};
        si.commandBufferCount = static_cast<uint32_t>(c.size());
        si.pCommandBuffers = c.data();
        si.waitSemaphoreCount = wait != VK_NULL_HANDLE;
        si.pWaitSemaphores = &wait;
        si.pWaitDstStageMask = &stage;
        si.signalSemaphoreCount = signal != VK_NULL_HANDLE;
        si.pSignalSemaphores = &signal;
        ResetFences(device, 1, &fence);
        check(QueueSubmit(queue, 1, &si, fence), "vkQueueSubmit");
    }
    void next_frame() {
        const GameLock lock(*this);
        do current = (current + 1) % kFrames;
        while (current == newer.slot);
        begin();
        // In the middle of a car, whose mirror may show a picture just drawn: the first part of it went as it is.
        for (NewStrip& s : new_strips) s.vertices = nullptr;
        car_draws.clear();
        if (!cars.empty() || !old_cars.empty()) look_after_cars();
    }

    // Makes room in the frame's buffers, by submitting what is recorded if it must. take_picture() runs in the middle
    // of a batch, when that is not possible: its room is always kept.
    bool reserve(VkDeviceSize vertices, VkDeviceSize indices, VkDeviceSize draws, VkDeviceSize uploads) {
        const Frame& f = frames[current];
        // Room for two GeDraw: the batch being collected and the one this begins.
        if (f.vertices.used + vertices <= kVertexBytes && f.indices.used + indices <= kIndexBytes &&
            f.draws.used + draws + 2 * sizeof(GeDraw) <= kDrawBytes && f.uploads.used + uploads + kPictureBytes <= kUploadBytes &&
            f.free_textures.size() < 1024)
            return false;
        submit_part();
        next_frame();
        return true;
    }

    void use_state(uint8_t kind, VkPrimitiveTopology topology, bool may_cull = true) {
        const uint8_t cull = state.cull_enable && may_cull ? (state.cull_front_ccw ? 1 : 2) : 0;
        if (!stale_state && key.kind == kind && key.topology == topology && key.cull == cull) return;
        flush_batch();
        stale_state = false;
        const ge::GeState& s = state;
        blend = blend_of(s);
        // The alpha channel only changes where a stencil operation or a clear writes it.
        const bool stores = s.stencil_test_enable && !s.blend_enable && s.mask_alpha != 0xFF &&
                            (s.stencil_zpass_op == 1 || s.stencil_zpass_op == 2);
        uint8_t mask = s.color_write_mask & 7u;
        if (s.clear_mode ? (s.color_write_mask & 8u) != 0 : stores) mask |= 8u;
        key = {};
        key.kind = kind;
        key.topology = static_cast<uint8_t>(topology);
        key.cull = cull;
        key.write_mask = mask;
        key.depth_test = s.depth_test_enable || (s.clear_mode && s.depth_write_enable);
        key.depth_write = s.depth_write_enable;
        key.depth_func = !key.depth_test || s.clear_mode ? 1 : s.depth_func;
        key.clamp = s.depth_clamp_enable;
        key.stencil_test = s.stencil_test_enable || (s.clear_mode && (mask & 8u) != 0);
        key.stencil_func = s.clear_mode ? 1 : s.stencil_func;
        key.stencil_fail = s.clear_mode ? 0 : s.stencil_fail_op;
        key.stencil_zfail = s.clear_mode ? 0 : s.stencil_zfail_op;
        key.stencil_pass = s.clear_mode ? 2 : s.stencil_zpass_op;
        if (!key.stencil_test) key.stencil_func = key.stencil_fail = key.stencil_zfail = key.stencil_pass = 0;
        key.blend = blend.enable;
        key.blend_op = static_cast<uint8_t>(blend.op);
        key.blend_src = static_cast<uint8_t>(blend.src);
        key.blend_dst = static_cast<uint8_t>(blend.dst);
        texture = &white;
        if (s.texture_enable)
            if (const auto it = textures.find(s.texture); it != textures.end()) texture = &it->second;

        uint32_t f = 0;
        if (s.texture_enable && texture != &white) f |= 1u;
        if (s.tex_use_alpha) f |= 2u;
        if (s.tex_double_color) f |= 4u;
        if (s.fog_enable) f |= 8u;
        if (s.clear_mode) f |= 16u;
        if (!s.blend_enable && fb_format != ge::PixelFormat::Rgba8888) f |= 1u << 27;  // for photo()
        if (s.dither_enable) f |= 1u << 28;
        if (scale == 1) f |= f >> 22 & 96u;
        if (s.alpha_test_enable) f |= 128u;
        if (s.tex_wrap_u != 0) f |= 256u;
        if (s.tex_wrap_v != 0) f |= 512u;
        if (s.color_test_enable) f |= 1024u;
        if (s.flat_shading) f |= 2048u;
        if (texture->hd) f |= 32768u;
        if (texture->drawing) f |= 1u << 26;
        f |= uint32_t{s.tex_func} << 12 | uint32_t{s.alpha_test_func} << 16 | uint32_t{s.color_test_func} << 20 |
             static_cast<uint32_t>(fb_format) << 24;
        const auto depth16 = [](float v) { return static_cast<uint32_t>(std::lround(v * 65535.0f)); };
        const uint32_t alpha = s.clear_mode ? 0x100u : !stores ? blend.alpha : s.stencil_zpass_op == 1 ? 0u : s.stencil_ref;
        const uint32_t flags[4] = {f, alpha, blend.shader_factor, depth16(s.depth_range_min) | depth16(s.depth_range_max) << 16};
        const uint32_t colour[4] = {s.fog_color, s.tex_env_color, s.blend_fix_src,
                                    uint32_t{s.alpha_test_ref} | uint32_t{s.alpha_test_mask} << 8};
        // Of a drawing the size the whole texture would have.
        const uint32_t tex[4] = {static_cast<uint32_t>(std::lround(static_cast<float>(texture->chain.width) / texture->share[0])),
                                 static_cast<uint32_t>(std::lround(static_cast<float>(texture->chain.height) / texture->share[1])),
                                 (texture->hd ? texture->levels - 1 : std::min<uint32_t>(s.tex_max_level, texture->levels - 1)) | texture->chain.levels << 8,
                                 texture->hd ? 0x107u : s.tex_filter_word};  // HD: linear, between two levels
        const int32_t lod[4] = {static_cast<int32_t>(std::bit_cast<uint32_t>(s.tex_lod_slope) >> 19 & 0xFFFu) - 127 * 16};
        std::memcpy(draw.flags, flags, sizeof flags);
        std::memcpy(draw.colour, colour, sizeof colour);
        std::memcpy(draw.tex, tex, sizeof tex);
        std::memcpy(draw.lod, lod, sizeof lod);
        for (int y = 0; y < 4; ++y) {
            draw.dither[y] = 0;
            for (int x = 0; x < 4; ++x) draw.dither[y] |= (static_cast<uint32_t>(s.dither_matrix[y * 4 + x]) & 15u) << (4 * x);
        }
        draw.colour_test[0] = s.color_test_ref & 0xFFFFFFu;
        draw.colour_test[1] = s.color_test_mask & 0xFFFFFFu;
        if (texture->drawing) std::memcpy(draw.colour_test + 2, texture->share, sizeof texture->share);
        else std::memcpy(draw.colour_test + 2, texture->odd_sizes, sizeof texture->odd_sizes);
        draw.vp_scale[3] = scale == 1 ? 1.0f : 0.0f;
    }

    // The registers and matrices vertices are transformed with.
    void use_transform(const ge::GeRawVertices& r) {
        const uint32_t type = r.layout->type;
        if (transformed == r.cmd && draw.vertex[2] == type && (draw.vertex[3] >> 15 & 1u) == (state.depth_clamp_enable ? 0u : 1u)) return;
        GeDraw before = draw;
        transformed = r.cmd;
        const uint32_t* c = r.cmd;
        const auto f = [&](uint32_t n) { return ge::decode_float24(c[n]); };
        const auto rgb = [&](uint32_t n, float a, float out[4]) { rgba(c[n], out); out[3] = a; };
        rows(r.transform->world, draw.world);
        rows(r.transform->view, draw.view);
        std::memcpy(draw.proj, r.transform->projection.data(), sizeof draw.proj);
        rows(r.transform->texture, draw.texm);
        for (uint32_t i = 0; i < 3; ++i) {
            draw.vp_scale[i] = f(0x42 + i);
            draw.vp_centre[i] = f(0x45 + i);
        }
        for (uint32_t i = 0; i < 4; ++i) draw.uv[i] = f(0x48 + i);
        draw.fog[0] = f(0xCD);
        draw.fog[1] = f(0xCE);
        draw.fog[2] = static_cast<float>(c[0x4C] & 0xFFFFu) / 16.0f;
        draw.fog[3] = static_cast<float>(c[0x4D] & 0xFFFFu) / 16.0f;
        const bool lighting = (c[0x17] & 1u) != 0;
        const uint32_t texgen = (c[0xC0] & 3u) == 3u ? 0u : c[0xC0] & 3u;
        draw.vertex[1] = r.layout->stride;
        draw.vertex[2] = type;
        draw.vertex[3] = (lighting ? 1u : 0u) | (c[0x51] & 1u) << 1 | (c[0x1F] & 1u) << 2 | texgen << 4 | (c[0xC0] >> 8 & 3u) << 6 |
                         (c[0xC1] & 3u) << 8 | (c[0xC1] >> 8 & 3u) << 10 |
                         (r.layout->color_type >= 4 ? c[0x53] & 7u : 0u) << 12 | (state.depth_clamp_enable ? 0u : 1u) << 15;
        draw.offset[0] = r.layout->tc_offset;
        draw.offset[1] = r.layout->color_offset;
        draw.offset[2] = r.layout->normal_offset;
        draw.offset[3] = r.layout->position_offset;
        const float alpha = static_cast<float>(c[0x58] & 255u) / 255.0f;
        rgb(0x55, alpha, draw.material);
        rgb(0x54, 0.0f, draw.emissive);
        rgb(0x55, alpha, draw.mat_amb);
        rgb(0x56, alpha, draw.mat_dif);
        rgb(0x57, std::max(f(0x5B), 0.0f), draw.mat_spec);
        rgb(0x5C, static_cast<float>(c[0x5D] & 255u) / 255.0f, draw.ambient);
        for (uint32_t l = 0; l < 4; ++l) {
            GpuLight& q = draw.light[l];
            const uint32_t kind = c[0x5F + l] >> 8 & 3u;
            for (uint32_t i = 0; i < 3; ++i) {
                q.vec[i] = f(0x63 + l * 3 + i);
                q.spot[i] = f(0x6F + l * 3 + i);
                q.att[i] = f(0x7B + l * 3 + i);
            }
            if (kind == 0) normalise(q.vec);
            normalise(q.spot);
            q.vec[3] = static_cast<float>(kind);
            q.att[3] = static_cast<float>(c[0x5F + l] & 3u);
            q.spot[3] = f(0x8B + l);
            rgb(0x8F + l * 3, f(0x87 + l), q.amb);
            rgb(0x90 + l * 3, lighting && (c[0x18 + l] & 1u) != 0 ? 1.0f : 0.0f, q.dif);
            rgb(0x91 + l * 3, 0.0f, q.spec);
        }
        before.vertex[0] = draw.vertex[0];
        light_modern_car(r);
        light_car();
        if (index_count != 0 && std::memcmp(&before, &draw, sizeof draw) != 0) {
            std::swap(before, draw);
            flush_batch();
            std::swap(before, draw);
        }
    }
    static void normalise(float v[4]) {
        const float l = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
        if (!std::isfinite(l) || l <= 1e-30f) {
            v[0] = v[1] = 0.0f;
            v[2] = 1.0f;
            return;
        }
        for (int i = 0; i < 3; ++i) v[i] /= std::sqrt(l);
    }

    // TEXLEVEL as the vertex shaders take it: mode, bias << 2.
    uint32_t level_bits() const { return (state.tex_level_word & 3u) | (state.tex_level_word >> 16 & 255u) << 2; }

    // Indices of a primitive's triangles; the last vertex first, whose colour flat shading takes.
    void add_triangles(ge::Primitive prim, uint32_t base, uint32_t count) {
        Buffer& b = frames[current].indices;
        auto* out = reinterpret_cast<uint32_t*>(b.data + b.used);
        const uint32_t* const start = out;
        const auto put = [&](uint32_t a, uint32_t c, uint32_t e) {
            *out++ = base + e;
            *out++ = base + a;
            *out++ = base + c;
        };
        if (prim == ge::Primitive::Triangles) {
            for (uint32_t i = 0; i + 2 < count; i += 3) put(i, i + 1, i + 2);
        } else if (prim == ge::Primitive::TriangleStrip) {
            for (uint32_t i = 2; i < count; ++i) (i & 1u) != 0 ? put(i - 1, i - 2, i) : put(i - 2, i - 1, i);
        } else if (prim == ge::Primitive::TriangleFan) {
            for (uint32_t i = 2; i < count; ++i) put(0, i - 1, i);
        }
        added(static_cast<uint32_t>(out - start));
        counted.triangles += static_cast<uint32_t>(out - start) / 3;
    }
    void added(uint32_t indices) {
        Buffer& b = frames[current].indices;
        if (index_count == 0) first_index = static_cast<uint32_t>(b.used / 4);
        b.used += VkDeviceSize{indices} * 4;
        index_count += indices;
    }

    // A mesh is told by where its vertices are; the viewport keeps the mirror's apart.
    uint64_t mesh_id(const ge::GeRawVertices& r, uint32_t count) const {
        uint64_t h = reinterpret_cast<uintptr_t>(r.vertices);
        for (uint32_t v : {count, r.layout->type, std::bit_cast<uint32_t>(draw.vp_scale[0]), std::bit_cast<uint32_t>(draw.vp_centre[0])})
            h = std::rotl((h ^ v) * 0x9E3779B97F4A7C15ull, 31);
        return h | 1;
    }

    void draw_raw(ge::Primitive prim, const ge::GeRawVertices& r) {
        if (is_track_mark(r)) return draw_track(r);
        uint8_t kind = PipelineKey::kRaw;
        if (modern_car) {
            const Take take = take_strip(prim, r);
            if (take == Take::LeaveOut) return;
            if (take == Take::Yes) kind = PipelineKey::kGamesCar;
            if (kind != key.kind) transformed = nullptr;
        }
        const uint32_t stride = r.layout->stride, count = r.count, copied = kind == PipelineKey::kGamesCar ? stride + 4 : stride;
        uint32_t vertices = count;
        if (r.indices != nullptr) {
            vertices = 0;
            for (uint32_t i = 0; i < count; ++i) vertices = std::max(vertices, index_at(r, i) + 1);
        }
        if (reserve(VkDeviceSize{vertices} * copied + copied + 4, VkDeviceSize{count} * 12, 0, 0)) transformed = nullptr;
        use_state(kind, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
        use_transform(r);
        Buffer& b = frames[current].vertices;
        if (index_count == 0) {
            b.used = (b.used + 3) & ~VkDeviceSize{3};
            draw.vertex[0] = static_cast<uint32_t>(b.used);
            next_vertex = 0;
            batch_id = mesh_id(r, count);
            batch_contents = hash(static_cast<const uint8_t*>(r.vertices), std::min(vertices * stride, 256u) & ~7u);
        }
        if (kind == PipelineKey::kGamesCar) copy_strip(b.data + b.used, r);
        else std::memcpy(b.data + b.used, r.vertices, size_t{vertices} * stride);
        b.used += VkDeviceSize{vertices} * copied;
        const uint32_t base = next_vertex | level_bits() << 22;
        next_vertex += vertices;
        if (r.indices == nullptr) {
            add_triangles(prim, base, count);
        } else {
            Buffer& x = frames[current].indices;
            auto* const out = reinterpret_cast<uint32_t*>(x.data + x.used);
            const uint32_t before = index_count;
            add_triangles(prim, 0, count);
            for (uint32_t i = 0; i < index_count - before; ++i) out[i] = base + index_at(r, out[i]);
        }
        ++counted.draws;
    }
    static uint32_t index_at(const ge::GeRawVertices& r, uint32_t i) {
        const uint32_t size = r.layout->index_size();
        const uint8_t* p = r.indices + size_t{i} * size;
        return size == 1 ? p[0] : static_cast<uint32_t>(p[0] | p[1] << 8);
    }

    ReadyVertex ready(const ge::GeVertex& g) const {
        ReadyVertex v;
        v.level = level_bits();
        std::fill_n(v.part, 4, 0.0f);
        v.rgba = g.rgba;
        v.u = g.s_raw;
        v.v = g.t_raw;
        v.fog = static_cast<float>(g.fog8) / 256.0f;
        v.pos[3] = g.through ? 1.0f : g.w;
        v.near = g.through ? 1.0f : g.clip_z + g.w;
        if (g.through) {
            v.pos[0] = static_cast<float>(g.x16) / (16.0f * 240.0f) - 1.0f;
            v.pos[1] = static_cast<float>(g.y16) / (16.0f * 136.0f) - 1.0f;
            v.pos[2] = static_cast<float>(g.z) / 65535.0f;
            return v;
        }
        const float ox = static_cast<float>(state.vp_xoffset) / 16.0f, oy = static_cast<float>(state.vp_yoffset) / 16.0f;
        v.pos[0] = (g.clip_x * state.vp_xscale + (state.vp_xcenter - ox) * g.w) / 240.0f - g.w;
        v.pos[1] = (g.clip_y * state.vp_yscale + (state.vp_ycenter - oy) * g.w) / 136.0f - g.w;
        v.pos[2] = (g.clip_z * state.vp_zscale + state.vp_zcenter * g.w) / 65535.0f;
        return v;
    }
    // Four corners of a GE rectangle; colour, depth and fog are the second vertex's.
    void sprite(const ge::GeVertex& a, const ge::GeVertex& b, ReadyVertex out[4]) const {
        const ReadyVertex p = ready(a), q = ready(b);
        const float x[2] = {p.pos[0] / p.pos[3], q.pos[0] / q.pos[3]}, y[2] = {p.pos[1] / p.pos[3], q.pos[1] / q.pos[3]};
        const float u[2] = {p.u, q.u}, v[2] = {p.v, q.v};
        const bool turned = (x[0] < x[1]) != (y[0] < y[1]);
        for (int i = 0; i < 4; ++i) {
            const int cx = i == 1 || i == 2, cy = i >= 2;
            out[i] = q;
            out[i].pos[0] = x[cx];
            out[i].pos[1] = y[cy];
            out[i].pos[2] = q.pos[2] / q.pos[3];
            out[i].pos[3] = 1.0f;
            out[i].u = u[turned ? cy : cx];
            out[i].v = v[turned ? cx : cy];
            out[i].near = 1.0f;
            show_part(out[i], {&p, &q});
        }
    }
    static void show_part(ReadyVertex& v, std::initializer_list<const ReadyVertex*> corners) {
        v.part[0] = v.part[1] = 1e9f;
        v.part[2] = v.part[3] = -1e9f;
        for (const ReadyVertex* c : corners) {
            v.part[0] = std::min(v.part[0], c->u);
            v.part[1] = std::min(v.part[1], c->v);
            v.part[2] = std::max(v.part[2], c->u);
            v.part[3] = std::max(v.part[3], c->v);
        }
    }
    // Triangles of a 2D picture, each with vertices of its own that know the part of the texture it shows. The two
    // halves of a rectangle show the same part.
    void draw_flat_triangles(ge::Primitive prim, const ge::GeVertex* v, uint32_t count) {
        if (count < 3) return;
        if (count > kPart)
            return draw_in_parts(prim, v, count, kPart, [&](const ge::GeVertex* p, uint32_t m) { draw_flat_triangles(prim, p, m); });
        const uint32_t n = prim == ge::Primitive::Triangles ? count / 3 : count - 2;
        reserve(VkDeviceSize{n} * 3 * sizeof(ReadyVertex) + 64, VkDeviceSize{n} * 12, 0, 0);
        use_state(PipelineKey::kReady, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
        transformed = nullptr;
        Buffer& b = frames[current].vertices;
        b.used = (b.used + sizeof(ReadyVertex) - 1) / sizeof(ReadyVertex) * sizeof(ReadyVertex);
        const uint32_t base = static_cast<uint32_t>(b.used / sizeof(ReadyVertex));
        auto* out = reinterpret_cast<ReadyVertex*>(b.data + b.used);
        for (uint32_t i = 0; i < n; ++i) {
            uint32_t a = i * 3, c = a + 1, e = a + 2;
            if (prim == ge::Primitive::TriangleStrip) a = (i & 1u) != 0 ? i + 1 : i, c = (i & 1u) != 0 ? i : i + 1, e = i + 2;
            if (prim == ge::Primitive::TriangleFan) a = 0, c = i + 1, e = i + 2;
            ReadyVertex corner[3] = {ready(v[a]), ready(v[c]), ready(v[e])};
            const ReadyVertex whole = corner[0], second = corner[1], third = corner[2];
            for (ReadyVertex& k : corner) {
                show_part(k, {&whole, &second, &third});
                *out++ = k;
            }
        }
        b.used += VkDeviceSize{n} * 3 * sizeof(ReadyVertex);
        add_triangles(ge::Primitive::Triangles, base, n * 3);
        ++counted.draws;
    }
    void draw_ready(ge::Primitive prim, const ge::GeVertex* v, uint32_t count) {
        if (count > kPart)
            return draw_in_parts(prim, v, count, kPart, [&](const ge::GeVertex* p, uint32_t m) { draw_ready(prim, p, m); });
        reserve(VkDeviceSize{count} * 4 * sizeof(ReadyVertex) + 64, VkDeviceSize{count} * 24, 0, 0);
        const bool lines = prim == ge::Primitive::Lines || prim == ge::Primitive::LineStrip;
        const bool wide = lines && scale > 1;  // as rectangles: GPU lines are one pixel wide at any resolution
        use_state(PipelineKey::kReady, prim == ge::Primitive::Points ? VK_PRIMITIVE_TOPOLOGY_POINT_LIST
                        : lines && !wide ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST, !wide);
        transformed = nullptr;
        Buffer& b = frames[current].vertices;
        b.used = (b.used + sizeof(ReadyVertex) - 1) / sizeof(ReadyVertex) * sizeof(ReadyVertex);
        const uint32_t base = static_cast<uint32_t>(b.used / sizeof(ReadyVertex));
        auto* out = reinterpret_cast<ReadyVertex*>(b.data + b.used);
        auto* ix = reinterpret_cast<uint32_t*>(frames[current].indices.data + frames[current].indices.used);
        uint32_t made = count, indices = 0;
        if (prim == ge::Primitive::Sprites) {
            made = count / 2 * 4;
            for (uint32_t i = 0; i < count / 2; ++i) {
                sprite(v[i * 2], v[i * 2 + 1], out + size_t{i} * 4);
                for (uint32_t k : {0u, 1u, 2u, 0u, 2u, 3u}) ix[indices++] = base + i * 4 + k;
            }
            added(indices);
            counted.triangles += count;
        } else if (wide) {
            made = 0;
            for (uint32_t i = 0; i + 1 < count; i += prim == ge::Primitive::Lines ? 2 : 1, made += 4) {
                const ReadyVertex a = ready(v[i]), b = ready(v[i + 1]);
                const float dx = (b.pos[0] / b.pos[3] - a.pos[0] / a.pos[3]) * 240.0f, dy = (b.pos[1] / b.pos[3] - a.pos[1] / a.pos[3]) * 136.0f;
                const int across = std::fabs(dx) >= std::fabs(dy) ? 1 : 0;  // the GE lights one pixel per column or row
                const float half = 0.5f / (across == 1 ? 136.0f : 240.0f);
                for (int k = 0; k < 4; ++k) {
                    ReadyVertex& o = out[made + static_cast<uint32_t>(k)] = k < 2 ? a : b;
                    o.pos[across] += (k == 0 || k == 3 ? -half : half) * o.pos[3];
                }
                for (uint32_t k : {0u, 1u, 2u, 0u, 2u, 3u}) ix[indices++] = base + made + k;
            }
            added(indices);
        } else {
            // On the edge between two pixels a line lights the right or lower one, a GPU the other.
            const float nudge = lines || prim == ge::Primitive::Points ? 1.0f / 64.0f : 0.0f;
            for (uint32_t i = 0; i < count; ++i) {
                out[i] = ready(v[i]);
                out[i].pos[0] += nudge / 240.0f * out[i].pos[3];
                out[i].pos[1] += nudge / 136.0f * out[i].pos[3];
            }
            if (prim == ge::Primitive::Points) {
                for (uint32_t i = 0; i < count; ++i) ix[indices++] = base + i;
                added(indices);
            } else if (lines) {
                const uint32_t step = prim == ge::Primitive::Lines ? 2 : 1;
                for (uint32_t i = 0; i + 1 < count; i += step) {
                    ix[indices++] = base + i;
                    ix[indices++] = base + i + 1;
                }
                added(indices);
            } else {
                add_triangles(prim, base, count);
            }
        }
        b.used += VkDeviceSize{made} * sizeof(ReadyVertex);
        ++counted.draws;
    }

    // ---- cars with a model of their own ---------------------------------------------------------------------
    // One on the card. The game's thread fills it, a piece per frame, and gives it back when nothing draws it any more.
    struct Car {
        std::shared_ptr<const CarModel> model;
        Buffer vertices, indices, materials;
        VkDeviceMemory memory[4] = {};  // of the three, and of all pictures
        std::vector<Texture> pictures;
        VkDescriptorPool pool = VK_NULL_HANDLE;
        std::vector<VkDescriptorSet> sets;  // of each material
        size_t next = 0;                    // what is to be copied next: vertices, indices, materials, the sizes of the pictures
        VkDeviceSize done = 0;              // bytes of it
        bool ready = false;
        uint64_t left = 0;                  // the frame it was given back in
    };
    std::map<uint32_t, std::unique_ptr<Car>> cars;  // by CarMark::model
    std::vector<std::unique_ptr<Car>> old_cars;
    uint32_t next_car = 1;
    uint64_t car_frames = 0;
    VkSampler car_sampler = VK_NULL_HANDLE, ball_sampler = VK_NULL_HANDLE;
    bool has_bc = false, has_anisotropy = false;

    Buffer make_static(VkDeviceSize size, VkBufferUsageFlags usage, VkDeviceMemory& own) {
        VkBufferCreateInfo i{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        i.size = size;
        i.usage = usage | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
        Buffer b;
        check(CreateBuffer(device, &i, nullptr, &b.handle), "vkCreateBuffer");
        VkMemoryRequirements need;
        GetBufferMemoryRequirements(device, b.handle, &need);
        VkMemoryAllocateInfo a{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        a.allocationSize = need.size;
        a.memoryTypeIndex = memory_type(need.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        const VkResult r = AllocateMemory(device, &a, nullptr, &own);
        if (r != VK_SUCCESS) DestroyBuffer(device, b.handle, nullptr);
        check(r, "vkAllocateMemory");
        check(BindBufferMemory(device, b.handle, own, 0), "vkBindBufferMemory");
        return b;
    }
    void make_pictures(Car& car) {
        VkDeviceSize size = 0;
        uint32_t types = ~0u;
        std::vector<VkDeviceSize> at;
        for (const CarModel::Picture& p : car.model->pictures) {
            VkImageCreateInfo i{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
            i.imageType = VK_IMAGE_TYPE_2D;
            i.format = p.is.format == gt::car::PictureFormat::Colour ? VK_FORMAT_BC7_SRGB_BLOCK : VK_FORMAT_BC5_UNORM_BLOCK;
            i.extent = {p.is.width, p.is.height, 1};
            i.mipLevels = p.is.sizes;
            i.arrayLayers = 1;
            i.samples = VK_SAMPLE_COUNT_1_BIT;
            i.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
            Texture& t = car.pictures.emplace_back();
            check(CreateImage(device, &i, nullptr, &t.image), "vkCreateImage");
            VkMemoryRequirements need;
            GetImageMemoryRequirements(device, t.image, &need);
            size = (size + need.alignment - 1) / need.alignment * need.alignment;
            at.push_back(size);
            size += need.size;
            types &= need.memoryTypeBits;
        }
        if (size == 0) return;
        VkMemoryAllocateInfo a{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        a.allocationSize = size;
        a.memoryTypeIndex = memory_type(types, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        check(AllocateMemory(device, &a, nullptr, &car.memory[3]), "vkAllocateMemory");
        for (size_t n = 0; n < at.size(); ++n) {
            const gt::car::Picture& is = car.model->pictures[n].is;
            check(BindImageMemory(device, car.pictures[n].image, car.memory[3], at[n]), "vkBindImageMemory");
            VkImageViewCreateInfo v{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
            v.image = car.pictures[n].image;
            v.viewType = VK_IMAGE_VIEW_TYPE_2D;
            v.format = is.format == gt::car::PictureFormat::Colour ? VK_FORMAT_BC7_SRGB_BLOCK : VK_FORMAT_BC5_UNORM_BLOCK;
            v.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, is.sizes, 0, 1};
            check(CreateImageView(device, &v, nullptr, &car.pictures[n].view), "vkCreateImageView");
        }
    }
    void make_sets(Car& car) {
        const auto count = static_cast<uint32_t>(car.model->materials.size());
        const VkDescriptorPoolSize sizes[2] = {{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, count * 3}, {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, count}};
        VkDescriptorPoolCreateInfo i{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
        i.maxSets = count;
        i.poolSizeCount = 2;
        i.pPoolSizes = sizes;
        check(CreateDescriptorPool(device, &i, nullptr, &car.pool), "vkCreateDescriptorPool");
        const std::vector<VkDescriptorSetLayout> layouts(count, car_layout);
        VkDescriptorSetAllocateInfo si{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
        si.descriptorPool = car.pool;
        si.descriptorSetCount = count;
        si.pSetLayouts = layouts.data();
        car.sets.resize(count);
        check(AllocateDescriptorSets(device, &si, car.sets.data()), "vkAllocateDescriptorSets");
        const VkImageLayout read = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        const VkDescriptorBufferInfo materials{car.materials.handle, 0, VK_WHOLE_SIZE};
        for (uint32_t n = 0; n < count; ++n) {
            VkDescriptorImageInfo ii[3];
            for (size_t k = 0; k < 3; ++k) {
                const uint32_t p = car.model->used[n][k];
                ii[k] = {car_sampler, p != gt::car::kNone ? car.pictures[p].view : white.chain.view, read};
            }
            VkWriteDescriptorSet w[2]{};
            for (VkWriteDescriptorSet& one : w) one.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, one.dstSet = car.sets[n];
            w[0].descriptorCount = 3;
            w[0].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            w[0].pImageInfo = ii;
            w[1].dstBinding = 3;
            w[1].descriptorCount = 1;
            w[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
            w[1].pBufferInfo = &materials;
            UpdateDescriptorSets(device, 2, w, 0, nullptr);
        }
    }
    void destroy(Car& car) {
        for (Texture& t : car.pictures) destroy(t);
        for (const Buffer& b : {car.vertices, car.indices, car.materials})
            if (b.handle != VK_NULL_HANDLE) DestroyBuffer(device, b.handle, nullptr);
        for (const VkDeviceMemory m : car.memory)
            if (m != VK_NULL_HANDLE) FreeMemory(device, m, nullptr);
        if (car.pool != VK_NULL_HANDLE) DestroyDescriptorPool(device, car.pool, nullptr);
    }

    uint32_t add_car(std::shared_ptr<const CarModel> model, std::string& why) {
        if (!has_bc) return why = "this graphics card cannot read its pictures (BC7 and BC5)", 0;
        auto car = std::make_unique<Car>();
        car->model = std::move(model);
        try {
            const CarModel& m = *car->model;
            car->vertices = make_static(m.vertices.size() * sizeof m.vertices[0], VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, car->memory[0]);
            car->indices = make_static(m.indices.size() * sizeof m.indices[0], VK_BUFFER_USAGE_INDEX_BUFFER_BIT, car->memory[1]);
            car->materials = make_static(m.materials.size() * sizeof m.materials[0], VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, car->memory[2]);
            make_pictures(*car);
            make_sets(*car);
        } catch (const std::exception& e) {
            destroy(*car);
            return why = e.what(), 0;
        }
        cars.emplace(next_car, std::move(car));
        return next_car++;
    }
    void drop_car(uint32_t number) {
        const auto it = cars.find(number);
        if (it == cars.end()) return;
        it->second->left = car_frames;
        old_cars.push_back(std::move(it->second));
        cars.erase(it);
    }
    // Copies what fits this frame's upload buffer. A large car takes some frames until it is there.
    void feed(Car& car) {
        const CarModel& m = *car.model;
        Frame& f = frames[current];
        const VkDeviceSize kept_free = kUploadBytes / 2;  // for the game's own pictures
        const auto room = [&] { return f.uploads.used < kUploadBytes - kept_free ? kUploadBytes - kept_free - f.uploads.used : VkDeviceSize{0}; };
        const auto staged = [&](const void* data, VkDeviceSize n) {
            const VkDeviceSize at = f.uploads.used;
            std::memcpy(f.uploads.data + at, data, n);
            f.uploads.used = (at + n + 511) & ~VkDeviceSize{511};
            return at;
        };
        const std::pair<const Buffer*, std::span<const uint8_t>> buffers[3] = {
            {&car.vertices, {reinterpret_cast<const uint8_t*>(m.vertices.data()), m.vertices.size() * sizeof m.vertices[0]}},
            {&car.indices, {reinterpret_cast<const uint8_t*>(m.indices.data()), m.indices.size() * sizeof m.indices[0]}},
            {&car.materials, {reinterpret_cast<const uint8_t*>(m.materials.data()), m.materials.size() * sizeof m.materials[0]}}};
        for (; car.next < 3; ++car.next, car.done = 0) {
            const auto& [buffer, bytes] = buffers[car.next];
            while (car.done < bytes.size()) {
                const VkDeviceSize n = std::min<VkDeviceSize>(bytes.size() - car.done, room() & ~VkDeviceSize{3});
                if (n == 0) return;
                const VkBufferCopy part{staged(bytes.data() + car.done, n), car.done, n};
                CmdCopyBuffer(f.upload_cmd, f.uploads.handle, buffer->handle, 1, &part);
                car.done += n;
            }
            VkBufferMemoryBarrier done{VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER};
            done.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            done.dstAccessMask = VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_INDEX_READ_BIT | VK_ACCESS_SHADER_READ_BIT;
            done.srcQueueFamilyIndex = done.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            done.buffer = buffer->handle;
            done.size = VK_WHOLE_SIZE;
            CmdPipelineBarrier(f.upload_cmd, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0,
                               nullptr, 1, &done, 0, nullptr);
        }
        const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        const VkImageLayout to = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        for (; car.next - 3 < m.pictures.size(); ++car.next, car.done = 0) {
            const CarModel::Picture& p = m.pictures[car.next - 3];
            const VkImage image = car.pictures[car.next - 3].image;
            // `done`: blocks. The large sizes come in rows of blocks.
            VkDeviceSize first = 0;
            for (uint32_t size = 0; size < p.is.sizes; ++size) {
                const uint32_t w = std::max(p.is.width >> size, 1u), h = std::max(p.is.height >> size, 1u);
                const VkDeviceSize across = (w + 3) / 4, down = (h + 3) / 4;
                while (car.done < first + across * down) {
                    const VkDeviceSize row = (car.done - first) / across, rows = std::min(down - row, room() / (across * 16));
                    if (rows == 0) return;
                    if (car.done == 0) barrier(f.upload_cmd, image, colour, VK_IMAGE_LAYOUT_UNDEFINED, to);
                    VkBufferImageCopy part{};
                    part.bufferOffset = staged(p.blocks.data() + car.done, across * rows * 16);
                    part.imageSubresource = {colour, size, 0, 1};
                    part.imageOffset.y = static_cast<int32_t>(row * 4);
                    part.imageExtent = {w, std::min(static_cast<uint32_t>(rows * 4), h - static_cast<uint32_t>(row * 4)), 1};
                    CmdCopyBufferToImage(f.upload_cmd, f.uploads.handle, image, to, 1, &part);
                    car.done += across * rows;
                }
                first += across * down;
            }
            barrier(f.upload_cmd, image, colour, to, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        }
        car.ready = true;
    }
    // At the beginning of every frame.
    void look_after_cars() {
        ++car_frames;
        for (auto& [number, car] : cars)
            if (!car->ready) feed(*car);
        if (old_cars.empty()) return;
        // Frames on their way, and the last two of the game, which may be drawn once more.
        const auto drawn = [&](const Car* car) {
            for (const Kept* k : {&now, &newer, &older})
                for (const Step& s : k->steps)
                    if (s.car == car) return true;
            return false;
        };
        const GameLock lock(*this);
        std::erase_if(old_cars, [&](const std::unique_ptr<Car>& car) {
            if (car_frames < car->left + 2 * kFrames || drawn(car.get())) return false;
            destroy(*car);
            return true;
        });
    }

    // What a car reflects, by the bytes of the game's picture: few, a course has at most four.
    std::vector<std::pair<uint64_t, GuestTexture>> reflections;
    VkDescriptorSet reflection_of(const ge::CarMark& mark) {
        const uint32_t side = mark.reflection_size;
        if (mark.reflection == nullptr || side < 8 || side > 256 || !std::has_single_bit(side)) return white.chain.set;
        const uint64_t found = hash(mark.reflection, side * side / 2);
        for (const auto& [of, texture] : reflections)
            if (of == found) return texture.chain.set;
        if (reflections.size() == 64) return reflections.back().second.chain.set;
        const std::vector<std::vector<uint32_t>> sizes = reflection_sizes(mark.reflection, side);
        std::vector<ge::TextureLevel> levels;
        for (const auto& px : sizes) {
            const auto across = static_cast<uint32_t>(std::lround(std::sqrt(px.size())));
            levels.push_back({reinterpret_cast<const uint8_t*>(px.data()), across, across});
        }
        GuestTexture t = make_texture({levels.data(), static_cast<uint32_t>(levels.size()), 0, 0});
        describe(t, t.chain.view, ball_sampler);
        return reflections.emplace_back(found, t).second.chain.set;
    }

    // Glass is drawn over everything else of a view, the farthest car's first: the game draws its cars one after the other,
    // and one behind a window may come after it.
    struct Glass {
        float distance;
        Step step;
    };
    std::vector<Glass> glass;
    float glass_view[3] = {};  // the viewport it is for

    void add_step(const Step& step, bool scene) {
        now.steps.push_back(step);
        if (scene && state.vp_xscale > 239.0f && step.area.extent.width == 480 * scale && step.area.extent.height == 272 * scale) {
            now.scene_end = now.steps.size();
            scene_over = false;
        }
    }
    void draw_glass() {
        if (glass.empty()) return;
        std::ranges::stable_sort(glass, std::greater{}, &Glass::distance);
        const bool whole_view = glass_view[0] > 239.0f;
        for (const Glass& g : glass) {
            now.steps.push_back(g.step);
            if (whole_view) now.scene_end = now.steps.size();
        }
        glass.clear();
    }

    // Keeps what is drawn with and gives its number. `id` and `contents`: see FrameDraws.
    uint32_t add_draw(const GeDraw& d, uint64_t id, uint64_t contents) {
        Frame& f = frames[current];
        const auto number = static_cast<uint32_t>(f.draws.used / sizeof(GeDraw));
        std::memcpy(f.draws.data + f.draws.used, &d, sizeof d);
        f.draws.used += sizeof d;
        now.batches.draws.push_back(d);
        now.batches.ids.push_back(id);
        now.batches.contents.push_back(contents);
        return number;
    }

    // The side of a triangle that is seen: a mirror turns it round, and so does the camera of the mirror's picture.
    static bool counter_clockwise(const GeDraw& d) {
        const auto turns = [](const float m[3][4]) {
            return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
                   m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
        };
        return turns(d.world) * turns(d.view) * (d.proj[0][0] * d.vp_scale[0]) * (d.proj[1][1] * d.vp_scale[1]) * d.proj[2][3] > 0.0f;
    }
    // Depth of a place in the camera's space, and how many pixels a metre there is high.
    std::pair<float, float> seen_at(const GeDraw& d, const float (&p)[3]) const {
        float view[3];
        for (size_t r = 0; r < 3; ++r) view[r] = d.view[r][0] * p[0] + d.view[r][1] * p[1] + d.view[r][2] * p[2] + d.view[r][3];
        const float w = d.proj[0][3] * view[0] + d.proj[1][3] * view[1] + d.proj[2][3] * view[2] + d.proj[3][3];
        return {w, w > 0.01f ? std::fabs(d.proj[1][1] * d.vp_scale[1]) / w * static_cast<float>(scale) : 1e6f};
    }

    bool draw_car(const ge::CarMark& mark, const ge::GeRawVertices& r) {
        using Mark = ge::CarMark;
        if (r.transform->projection[11] == 0.0f) return false;
        begin_car(mark);
        if (mark.model == ge::CarMark::kGames) return false;
        const auto found = cars.find(mark.model);
        if (found == cars.end() || !found->second->ready) return true;  // not there yet: rather no car than another one
        const Car& car = *found->second;
        const CarModel& m = *car.model;
        flush_batch();
        const VkDescriptorSet reflection = reflection_of(mark);
        reserve(0, 0, CarModel::kParts * sizeof(GeDraw), 0);
        const ge::GeState game = state;
        const bool shadow = mark.part == Mark::kShadow || mark.part == Mark::kUnder;
        // The stencil test stays: a ghost is drawn through a mesh of pixels the game has put there.
        state.stencil_fail_op = state.stencil_zfail_op = state.stencil_zpass_op = 0;
        state.blend_enable = state.texture_enable = state.alpha_test_enable = false;
        state.color_test_enable = state.logic_op_enable = state.clear_mode = false;
        state.depth_write_enable = !shadow;
        state.cull_enable = false;
        state.color_write_mask = 7;
        stale_state = true;
        transformed = nullptr;
        use_state(PipelineKey::kCar, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
        use_transform(r);
        // Some parts of the game's car are drawn without light; which of its lamps are on is known all the same.
        for (uint32_t l = 0; l < 4; ++l) draw.light[l].dif[3] = (r.cmd[0x18 + l] & 1u) != 0 ? 1.0f : 0.0f;
        const VkRect2D area = scissor();
        if (area.extent.width == 0 || area.extent.height == 0) return leave_car(game);
        bind_target(state.depth_addr);

        // What the shaders of a car read in place of the game's material: gpu_car.frag.
        const gt::car::Colour& paint = m.colours[std::min<size_t>(mark.colour, m.colours.size() - 1)];
        if (shadow) {
            std::fill_n(draw.material, 3, 0.0f);
            draw.material[3] = mark.darkness;
        } else {
            std::copy_n(paint.paint, 3, draw.material);
            draw.material[3] = paint.metallic;
        }
        std::copy_n(paint.pearl, 3, draw.emissive);
        draw.emissive[3] = paint.pearl_strength;
        // A model without brake lights brakes with its tail lights.
        const float brake = mark.brake ? 1.0f : 0.0f;
        const bool own_brake = std::ranges::any_of(m.draws, [](const CarModel::Draw& d) { return d.lamp == CarModel::kBrake; });
        const float lamps[4] = {mark.night, own_brake ? 0.0f : brake, brake, mark.reverse ? 1.0f : 0.0f};
        std::copy_n(lamps, 4, draw.mat_amb);
        std::copy_n(mark.reflects.data(), 3, draw.ambient);
        draw.ambient[3] = mark.part == Mark::kInside ? 1.0f : 0.0f;
        if (mark.modern) draw.vertex[3] |= kVertexModern;

        // The simplest level that still has about as many triangles as there are pixels to show them.
        float middle[3];
        for (size_t c = 0; c < 3; ++c) middle[c] = mark.body[4 + c] * 0.6f + mark.body[12 + c];
        const auto [distance, metre] = seen_at(draw, middle);
        uint32_t level = 0;
        const float across = m.radius * 2 * metre;
        while (level + 1 < m.triangles.size() && m.triangles[level + 1] != 0 &&
               (shadow || static_cast<float>(m.triangles[level]) > across * across * 0.6f))
            ++level;

        // One GeDraw for everything that moves alike: the triangles of a car are many, its moving parts nine.
        const GeDraw base = draw;
        std::array<uint32_t, CarModel::kParts> number{};
        bool turned = false;
        const uint32_t parts = mark.part == Mark::kInside ? CarModel::kParts : mark.part == Mark::kUnder ? 1u : uint32_t{CarModel::kInterior};
        for (uint32_t part = 0; part < parts; ++part) {
            GeDraw d = base;
            place_part(mark, m, part, d.world);
            const bool wheel = part >= CarModel::kFrontLeft && part <= CarModel::kRearRight;
            std::memset(d.texm, 0, sizeof d.texm);
            if (wheel) {
                d.texm[0][0] = mark.roll[part - 1];
                d.texm[0][1] = mark.rolled[part - 1];
                d.texm[0][2] = m.blurs[part - 1].hollow;
            }
            turned = !counter_clockwise(d);
            uint64_t h = mark.car;
            for (const uint32_t v : {mark.model, part | uint32_t{mark.part} << 8, std::bit_cast<uint32_t>(d.vp_scale[0]), std::bit_cast<uint32_t>(d.vp_centre[0])})
                h = std::rotl((h ^ v) * 0x9E3779B97F4A7C15ull, 31);
            number[part] = add_draw(d, h | 1, 0);
        }

        Step step;
        step.host = host_draws;
        step.car = &car;
        step.area = area;
        step.texture = reflection;
        step.stencil[0] = state.stencil_ref;
        step.stencil[1] = state.stencil_mask;
        step.stencil[2] = state.stencil_write_mask;
        const PipelineKey plain = key;
        const auto put = [&](const PipelineKey& k, uint32_t part, uint32_t material, uint32_t first, uint32_t count, uint32_t lamp = 0) {
            step.pipeline = pipeline(k);
            step.draw = number[part];
            step.material = material;
            step.lamp = lamp;
            step.first_index = first;
            step.count = count;
            add_step(step, true);
            ++counted.batches;
            counted.triangles += count / 3;
        };
        if (shadow) {
            // Once per pixel, however many of its triangles lie there: a bit of the stencil that the game does not use.
            PipelineKey clear = plain, dark = plain;
            clear.kind = mark.part == Mark::kUnder ? PipelineKey::kCarUnder : PipelineKey::kCarShadow;
            clear.stencil_test = 1;
            clear.stencil_func = 1;  // always
            clear.stencil_pass = clear.stencil_zfail = 1;  // to 0
            clear.write_mask = 0;
            clear.depth_write = 0;
            dark = clear;
            dark.stencil_func = 2;  // equal to 0
            dark.stencil_zfail = 0;
            dark.stencil_pass = 3;  // turned round
            dark.write_mask = 7;
            dark.blend = 1;
            dark.blend_op = VK_BLEND_OP_ADD;
            dark.blend_src = VK_BLEND_FACTOR_SRC_ALPHA;
            dark.blend_dst = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            step.stencil[0] = 0;
            step.stencil[1] = step.stencil[2] = 0x40;
            if (mark.part == Mark::kUnder) {
                dark.stencil_test = dark.stencil_func = dark.stencil_pass = 0;
                put(dark, 0, 0, m.under.first_index, m.under.indices);
            } else {
                for (const PipelineKey& k : {clear, dark})
                    for (const CarModel::Draw& d : m.draws)
                        if (d.level == level && d.part < CarModel::kInterior) put(k, d.part, d.material, d.first_index, d.indices);
            }
            return leave_car(game);
        }
        std::vector<Glass> panes;
        for (const CarModel::Draw& d : m.draws) {
            if (d.part >= CarModel::kInterior ? mark.part != Mark::kInside : d.level != level) continue;
            PipelineKey k = plain;
            const uint8_t front = turned ? 1 : 2;  // PipelineKey::cull that hides the back
            k.cull = d.two_sided ? 0 : front;
            if (!d.glass) {
                const bool fades = d.part >= CarModel::kFrontLeft && d.part <= CarModel::kRearRight && std::fabs(mark.rolled[d.part - 1]) >= kBlurFrom;
                k.kind = d.cut_out || fades ? PipelineKey::kCarCut : PipelineKey::kCar;
                put(k, d.part, d.material, d.first_index, d.indices, d.lamp);
                continue;
            }
            k.kind = PipelineKey::kCarGlass;
            k.depth_write = 0;
            k.blend = 1;
            k.blend_op = VK_BLEND_OP_ADD;
            k.blend_src = VK_BLEND_FACTOR_ONE;
            k.blend_dst = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            float centre[3];
            const auto& at = now.batches.draws[number[d.part]].world;
            for (size_t i = 0; i < 3; ++i) centre[i] = at[i][0] * d.centre[0] + at[i][1] * d.centre[1] + at[i][2] * d.centre[2] + at[i][3];
            step.draw = number[d.part];
            step.material = d.material;
            step.lamp = d.lamp;
            step.first_index = d.first_index;
            step.count = d.indices;
            // Its inside, seen through it, comes before its outside.
            for (const uint8_t cull : {static_cast<uint8_t>(3 - front), front}) {
                if (cull != front && !d.two_sided) continue;
                k.cull = cull;
                step.pipeline = pipeline(k);
                panes.push_back({seen_at(base, centre).first + (cull != front ? 0.05f : 0.0f), step});
            }
            ++counted.batches;
            counted.triangles += d.indices / 3;
        }
        if (mark.part == Mark::kOutside)
            for (uint32_t wheel = 0; wheel < 4; ++wheel) {
                // Rolled far within a game frame, the spokes are a blur to the eye.
                if (std::fabs(mark.rolled[wheel]) < kBlurFrom || m.blurs[wheel].indices == 0) continue;
                PipelineKey k = plain;
                k.kind = PipelineKey::kCarBlur;
                k.cull = turned ? 1 : 2;
                k.depth_write = 0;
                k.blend = 1;
                k.blend_op = VK_BLEND_OP_ADD;
                k.blend_src = VK_BLEND_FACTOR_SRC_ALPHA;
                k.blend_dst = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
                put(k, CarModel::kFrontLeft + wheel, 0, m.blurs[wheel].first_index, m.blurs[wheel].indices);
            }
        std::ranges::stable_sort(panes, std::greater{}, &Glass::distance);
        for (Glass& pane : panes) {
            if (game.stencil_test_enable) {  // a ghost: its mesh of pixels is there only now
                add_step(pane.step, true);
                continue;
            }
            pane.distance = distance;
            glass.push_back(pane);
        }
        glass_view[0] = state.vp_xscale;
        glass_view[1] = state.vp_xcenter;
        glass_view[2] = state.vp_ycenter;
        return leave_car(game);
    }
    bool leave_car(const ge::GeState& game) {
        state = game;
        stale_state = true;
        transformed = nullptr;
        return true;
    }

    // ---- a mod's track -------------------------------------------------------------------------------------
    std::optional<GpuTracks> tracks;
    uint64_t frame_number = 0;
    struct CarSeen {
        uint32_t car;
        std::array<float, 16> place;  // car to track, columns first
        float night;
        uint64_t frame;
    };
    std::vector<CarSeen> track_cars;
    const ge::CarMark* lit_car = nullptr;  // the one the game is drawing

    // The game's list draws one triangle of no size in place of the course's scenery: rust/trackmake puts it there, with
    // these colours. Its matrices are the scenery's.
    static bool is_track_mark(const ge::GeRawVertices& r) {
        static constexpr uint32_t kMark[2] = {0x4B525447, 1};  // "GTRK", version
        if (r.count != 3 || r.indices != nullptr || r.layout->stride != 16 || r.layout->color_type != 7) return false;
        uint32_t found[2];
        for (uint32_t i = 0; i < 2; ++i) std::memcpy(found + i, static_cast<const uint8_t*>(r.vertices) + i * 16 + r.layout->color_offset, 4);
        return found[0] == kMark[0] && found[1] == kMark[1];
    }
    void draw_track(const ge::GeRawVertices& r) {
        if (tracks->track() == nullptr) return;
        flush_batch();
        reserve(0, 0, sizeof(GeDraw), 0);
        use_state(PipelineKey::kRaw, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
        use_transform(r);
        const VkRect2D area = scissor();
        if (area.extent.width == 0 || area.extent.height == 0) return;
        bind_target(state.depth_addr);
        const bool whole = draw.vp_scale[0] > 239.0f;
        Step step;
        step.area = area;
        step.track = tracks->see({draw, static_cast<uint32_t>(compare_op(key.depth_test ? key.depth_func : 1)), counter_clockwise(draw), whole, area}, current, frames[current].upload_cmd);
        if (step.track == nullptr) return;
        step.draw = add_draw(draw, whole ? kTrackId : kTrackId + 2, 0);
        add_step(step, true);
        ++counted.batches;
        transformed = nullptr;
        stale_state = true;
    }
    static constexpr uint64_t kTrackId = 0x7472616B;  // of FrameDraws: a number no mesh of the game has

    // What the sun's shadow pictures say of a car needs them where every shader finds them: set 0 of the frame.
    Texture no_shade;
    Buffer no_shade_frame;
    void make_no_shade() {
        VkImageCreateInfo i{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        i.imageType = VK_IMAGE_TYPE_2D;
        i.format = VK_FORMAT_D16_UNORM;
        i.extent = {1, 1, 1};
        i.mipLevels = 1;
        i.arrayLayers = 3;
        i.samples = VK_SAMPLE_COUNT_1_BIT;
        i.usage = VK_IMAGE_USAGE_SAMPLED_BIT;
        check(CreateImage(device, &i, nullptr, &no_shade.image), "vkCreateImage");
        VkMemoryRequirements need;
        GetImageMemoryRequirements(device, no_shade.image, &need);
        VkMemoryAllocateInfo a{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        a.allocationSize = need.size;
        a.memoryTypeIndex = memory_type(need.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        check(AllocateMemory(device, &a, nullptr, &no_shade.memory), "vkAllocateMemory");
        check(BindImageMemory(device, no_shade.image, no_shade.memory, 0), "vkBindImageMemory");
        VkImageViewCreateInfo v{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        v.image = no_shade.image;
        v.viewType = VK_IMAGE_VIEW_TYPE_2D_ARRAY;
        v.format = i.format;
        v.subresourceRange = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 3};
        check(CreateImageView(device, &v, nullptr, &no_shade.view), "vkCreateImageView");
        no_shade_frame = make_buffer(256, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
        std::memset(no_shade_frame.data, 0, 256);
    }
    // The frame's slot is free: nothing on its way uses its set.
    void use_shade(Frame& f) {
        GpuTracks::Shade s = tracks->shade(current);
        if (s.pictures == VK_NULL_HANDLE) s = {no_shade.view, sampler, no_shade_frame.handle};
        if (s.pictures == f.shade) return;
        f.shade = s.pictures;
        const VkDescriptorImageInfo picture{s.sampler, s.pictures, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL};
        const VkDescriptorBufferInfo buffer{s.frame, 0, VK_WHOLE_SIZE};
        VkWriteDescriptorSet w[2]{};
        for (VkWriteDescriptorSet& one : w) one.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, one.dstSet = f.set, one.descriptorCount = 1;
        w[0].dstBinding = 3;
        w[0].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        w[0].pImageInfo = &picture;
        w[1].dstBinding = 4;
        w[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        w[1].pBufferInfo = &buffer;
        UpdateDescriptorSets(device, 2, w, 0, nullptr);
    }

    // From here to end_car() the game draws this car, or a mod's model stands in for it.
    void begin_car(const ge::CarMark& mark) {
        if (mark.part != ge::CarMark::kOutside && mark.part != ge::CarMark::kInside) return;
        flush_batch();
        lit_car = &mark;
        modern_car = mark.modern && mark.model == ge::CarMark::kGames;
        if (modern_car) begin_modern_car(mark);
        transformed = nullptr;
        const auto known = std::ranges::find(track_cars, mark.car, &CarSeen::car);
        const CarSeen seen{mark.car, mark.place, mark.night, frame_number};
        if (known != track_cars.end()) *known = seen;
        else std::erase_if(track_cars, [&](const CarSeen& c) { return frame_number - c.frame > 30; }), track_cars.push_back(seen);
    }
    void end_car() {
        if (lit_car == nullptr) return;
        flush_batch();
        if (std::exchange(modern_car, false)) end_modern_car();
        draw_lamps(*std::exchange(lit_car, nullptr));
        transformed = nullptr;
    }
    // ---- the game's own cars under modern light --------------------------------------------------------------
    // The game draws a car twice: its pictures in the light of its lamps, and over what shines a mirror ball, added up in
    // stored colours and weaker in the corners the car hides. Modern light needs both at once, so the first drawing gets for
    // each vertex how much is mirrored there, told by its place, and the second is left out. What was found is kept: a car's
    // strips stay where they are in memory.
    enum : uint32_t { kCarTwoSided = 1, kCarBlended = 2, kCarInside = 4 };  // Step::material; gpu_ge.frag
    bool modern_car = false;
    VkDescriptorSet car_reflection = VK_NULL_HANDLE;
    struct Strip {
        std::vector<uint8_t> shine;  // of each vertex, 0x80 all of it; empty: none, or it is the second drawing's
        uint64_t car = 0;            // the last one drawn with it, by modern_cars
    };
    std::unordered_map<uint64_t, Strip> strips;  // by strip_id()
    struct NewStrip {
        uint64_t id;
        uint8_t* vertices;  // in the frame's buffer; null: that is on its way
        uint32_t stride;
        bool window;
        std::vector<uint64_t> corners;
    };
    std::vector<NewStrip> new_strips;                 // of the car being drawn
    std::unordered_map<uint64_t, uint8_t> shining;    // corners of the second drawing, while there are new strips
    std::vector<uint32_t> car_draws;                  // GeDraw of the car being drawn, which get the light on the second drawing
    std::map<uint32_t, std::array<float, 3>> shines;  // that light, by CarMark::car
    uint64_t modern_cars = 0;
    bool new_shine = false;

    static uint64_t strip_id(const ge::GeRawVertices& r) {
        const uint32_t bytes = r.count * r.layout->stride, end = std::min(bytes, 32u) & ~7u;
        const auto* v = static_cast<const uint8_t*>(r.vertices);
        return std::rotl(hash(v, end) ^ hash(v + bytes - end, end), 17) ^ reinterpret_cast<uintptr_t>(v) * 0x9E3779B97F4A7C15ull ^ (uint64_t{r.count} << 32 | r.layout->type);
    }
    // Calls f(corner, vertex) with a number for each vertex's place.
    static void corners_of(const ge::GeRawVertices& r, auto&& f) {
        static constexpr uint32_t kBytes[4] = {0, 3, 6, 12};
        const uint32_t bytes = kBytes[r.layout->type >> 7 & 3u];
        const auto* v = static_cast<const uint8_t*>(r.vertices);
        for (uint32_t i = 0; i < r.count; ++i, v += r.layout->stride) {
            uint64_t p[2] = {};
            std::memcpy(p, v + r.layout->position_offset, bytes);
            f(p[0] ^ std::rotl(p[1] * 0x9E3779B97F4A7C15ull, 23), v);
        }
    }
    // The green of a vertex's colour, which is grey: at least 1, as 0 stands for no shine at all.
    static uint8_t shine_of(const ge::GeRawVertices& r, const uint8_t* vertex) {
        uint32_t c = 0x808080;
        const uint32_t format = r.layout->color_type;
        if (format >= 4) std::memcpy(&c, vertex + r.layout->color_offset, format == 7 ? 4 : 2);
        const uint32_t green = format == 4 ? (c >> 5 & 63u) * 255 / 63 : format == 5 ? (c >> 5 & 31u) * 255 / 31 : format == 6 ? (c >> 4 & 15u) * 17 : c >> 8 & 255u;
        return static_cast<uint8_t>(std::max(green, 1u));
    }
    void begin_modern_car(const ge::CarMark& mark) {
        // What is learnt of new strips at the car's end is written into this frame's buffer: better it is still the same one.
        reserve(512u << 10, 512u << 10, 256 * sizeof(GeDraw), 0);
        car_reflection = reflection_of(mark);
        if (strips.size() > 1u << 17) strips.clear(), shines.clear();
        ++modern_cars;
        new_strips.clear();
        shining.clear();
        car_draws.clear();
        shines.try_emplace(mark.car, mark.reflects);
        new_shine = false;
    }
    enum class Take : uint8_t { No, Yes, LeaveOut };  // LeaveOut: nothing is drawn for it
    // Whether modern light takes over this draw of a car.
    Take take_strip(ge::Primitive prim, const ge::GeRawVertices& r) {
        if (r.indices != nullptr || prim != ge::Primitive::TriangleStrip || state.clear_mode) return Take::No;
        const uint32_t texgen = r.cmd[0xC0] & 3u;
        if (texgen == 2u && state.blend_enable && state.depth_func == 2) {
            new_shine |= strips.try_emplace(strip_id(r)).second;
            float light[4];  // no lamp is on for it
            rgba(r.cmd[0x5C], light);
            for (size_t c = 0; c < 3; ++c) shines[lit_car->car][c] = 0.85f * std::pow(light[c], 2.2f);  // of light, as CarMark::reflects
            if (!new_strips.empty() || new_shine) corners_of(r, [&](uint64_t corner, const uint8_t* v) { shining[corner] = shine_of(r, v); });
            return Take::LeaveOut;
        }
        // Light that is added, a flame of the exhaust, is no surface.
        const bool covers = !state.blend_enable || (state.blend_src == 2 && state.blend_dst == 3) || (state.blend_src == 6 && state.blend_dst == 7);
        return texgen == 0u && covers ? Take::Yes : Take::No;
    }
    // The strip's vertices, each followed by how much is mirrored there.
    void copy_strip(uint8_t* out, const ge::GeRawVertices& r) {
        const uint32_t stride = r.layout->stride;
        const uint64_t id = strip_id(r);
        const auto [known, is_new] = strips.try_emplace(id);
        known->second.car = modern_cars;
        const std::vector<uint8_t>& shine = known->second.shine;
        const auto* v = static_cast<const uint8_t*>(r.vertices);
        for (uint32_t i = 0; i < r.count; ++i, v += stride, out += stride + 4) {
            const uint32_t s = i < shine.size() ? shine[i] : 0u;
            std::memcpy(out, v, stride);
            std::memcpy(out + stride, &s, 4);
        }
        if (!is_new) return;
        NewStrip& strip = new_strips.emplace_back(id, out - size_t{r.count} * (stride + 4), stride + 4, state.blend_enable, std::vector<uint64_t>{});
        corners_of(r, [&](uint64_t corner, const uint8_t*) { strip.corners.push_back(corner); });
    }
    void end_modern_car() {
        for (const uint32_t number : car_draws)
            std::memcpy(frames[current].draws.data + number * sizeof(GeDraw) + offsetof(GeDraw, texm[2]), shines[lit_car->car].data(), 12);
        const auto known_in = [](const NewStrip& s, const auto& corners) { return static_cast<size_t>(std::ranges::count_if(s.corners, [&](uint64_t c) { return corners.contains(c); })); };
        // The second drawing may leave out an end of a strip that is hidden.
        const auto shines_in = [&](const NewStrip& s) { return 2 * known_in(s, shining) > s.corners.size(); };
        std::unordered_set<uint64_t> panes;
        for (const NewStrip& s : new_strips)
            if (s.window && shines_in(s)) panes.insert(s.corners.begin(), s.corners.end());
        for (const NewStrip& s : new_strips) {
            // Behind a window there is often its like in solid black: that is no paint, and the window shines already.
            if (!shines_in(s) || (!s.window && known_in(s, panes) == s.corners.size())) continue;
            std::vector<uint8_t>& shine = strips[s.id].shine;
            for (const uint64_t corner : s.corners) {
                const auto found = shining.find(corner);
                const uint32_t much = found != shining.end() ? found->second : 1u;
                if (s.vertices != nullptr) std::memcpy(s.vertices + (shine.size() + 1) * s.stride - 4, &much, 4);
                shine.push_back(static_cast<uint8_t>(much));
            }
        }
        // Strips known from a view without the second drawing: they are looked at anew in the next picture.
        if (new_shine) std::erase_if(strips, [&](const auto& strip) { return strip.second.car == modern_cars && strip.second.shine.empty(); });
        new_strips.clear();
    }
    // What gpu_ge.frag wants to know of a car, where such a draw has nothing: it makes no texture coordinates.
    void light_modern_car(const ge::GeRawVertices& r) {
        if (key.kind != PipelineKey::kGamesCar) return;
        draw.vertex[1] += 4;  // copy_strip()
        std::copy_n(lit_car->body.data() + 4, 3, draw.texm[1]);
        std::copy_n(shines[lit_car->car].data(), 3, draw.texm[2]);
        // Some of its parts are drawn without light; which of the lamps are on is known all the same.
        for (uint32_t l = 0; l < 2; ++l) draw.light[l].dif[3] = (r.cmd[0x18 + l] & 1u) != 0 ? 1.0f : 0.0f;
    }
    uint32_t car_material() const {
        return (key.cull == 0 ? kCarTwoSided : 0u) | (blend.enable ? kCarBlended : 0u) | (lit_car->part == ge::CarMark::kInside ? kCarInside : 0u);
    }
    // Those of the game's cars never shine.
    void draw_lamps(const ge::CarMark& mark) {
        if (mark.model != ge::CarMark::kGames || mark.part != ge::CarMark::kOutside || mark.night <= 0 || mark.axles[0] <= 0) return;
        const VkRect2D area = scissor();
        if (area.extent.width == 0 || area.extent.height == 0) return;
        Step step;
        step.area = area;
        step.track = tracks->see_lamps(static_cast<uint32_t>(compare_op(key.depth_test ? key.depth_func : 1)), area);
        if (step.track == nullptr) return;
        reserve(0, 0, sizeof(GeDraw), 0);
        bind_target(state.depth_addr);
        GeDraw d = draw;
        for (size_t r = 0; r < 3; ++r)
            for (size_t c = 0; c < 4; ++c) d.world[r][c] = mark.body[c * 4 + r];
        std::copy_n(mark.axles.begin(), 3, d.track[0]);
        d.track[0][3] = mark.night;
        d.track[1][0] = mark.brake ? 1.0f : 0.0f;
        step.draw = add_draw(d, kTrackId + 4 + mark.car * 4ull + (d.vp_scale[0] > 239.0f ? 0 : 2), 0);
        add_step(step, true);
        ++counted.batches;
        stale_state = true;
    }
    // The light on a car where it is: the game knows its course's sun alone. The lamps of a mod's track take the place of
    // the game's two lights, and what the sun's shadow pictures say is asked by the shaders.
    void light_car() {
        draw.vertex[3] &= ~kVertexShade;
        if (lit_car == nullptr) return;
        const TrackModel* const track = tracks->track();
        if (track == nullptr) return;
        // The way back from the camera to the track, by the car's two places.
        const auto& to_camera = lit_car->body;
        const auto& to_track = lit_car->place;
        for (size_t r = 0; r < 3; ++r) {
            for (size_t c = 0; c < 3; ++c) draw.track[r][c] = to_track[r] * to_camera[c] + to_track[4 + r] * to_camera[4 + c] + to_track[8 + r] * to_camera[8 + c];
            draw.track[r][3] = to_track[12 + r] - (draw.track[r][0] * to_camera[12] + draw.track[r][1] * to_camera[13] + draw.track[r][2] * to_camera[14]);
        }
        if (tracks->shade(current).pictures != VK_NULL_HANDLE) draw.vertex[3] |= kVertexShade;
        if (track->lamps.empty()) return;
        const float at[3] = {to_track[12], to_track[13] + 0.6f, to_track[14]};
        const CarLamps lamps = lamps_on(*track, at);
        if (lamps.count == 0) return;
        const auto linear = [](float v) { return std::pow(std::max(v, 0.0f), 2.2f); };
        const auto stored = [](float v) { return std::pow(std::max(v, 0.0f), 1 / 2.2f); };
        // The game adds its lights up at half strength, in stored colours, and doubles the sum: the lamps' light goes in backwards.
        float around[3], sun[3];
        const float height = std::max(track->light.sun[1], 0.0f);
        for (size_t c = 0; c < 3; ++c) {
            around[c] = linear(draw.light[0].amb[c] * 2) + lamps.others[c] * 0.4f;
            sun[c] = track->light.sun_colour[c];
        }
        const bool by_sun = std::max({sun[0], sun[1], sun[2]}) * height > std::max({lamps.strongest[1].colour[0], lamps.strongest[1].colour[1], lamps.strongest[1].colour[2]});
        for (size_t i = 0; i < 2; ++i) {
            // At dusk the sun keeps the game's first light, and only one lamp is a light of its own.
            if (by_sun && i == 0) {
                for (size_t c = 0; c < 3; ++c) draw.light[0].amb[c] = stored(around[c]) * 0.5f;
                continue;
            }
            const size_t n = by_sun ? 0 : i;
            GpuLight& q = draw.light[i];
            const bool there = n < lamps.count;
            for (size_t c = 0; c < 3; ++c) {
                q.amb[c] = i == 0 ? stored(around[c]) * 0.5f : 0.0f;
                q.dif[c] = there ? 0.5f * std::max(stored(around[c] + lamps.strongest[n].colour[c] * 1.3f) - stored(around[c]), 0.0f) : 0.0f;
                q.spec[c] = std::min(1.6f * q.dif[c], 1.0f);
            }
            q.dif[3] = there || i == 0 ? draw.light[0].dif[3] : 0.0f;
            q.att[3] = draw.light[0].att[3];
            q.amb[3] = draw.light[0].amb[3];
            q.vec[3] = 0;
            const std::array<float, 3>& to = lamps.strongest[n].to;
            for (size_t c = 0; c < 3; ++c) q.vec[c] = draw.track[0][c] * to[0] + draw.track[1][c] * to[1] + draw.track[2][c] * to[2];
            if (i == 0) draw.vertex[3] &= ~kVertexShade;  // that is the sun's
        }
    }

    // Opens the surface the next step draws into.
    void bind_target(uint32_t depth_address) {
        if (bound_target == canonical(fb_addr) && bound_depth == canonical(depth_address)) return;
        Surface& next = surface_at(depth_address);
        end_pass(&next != bound_surface);
        // shortcut: a scene that comes back to a picture after another one gets the effects twice; no recording does it.
        if (bound_surface != nullptr && next.colour.image != bound_surface->colour.image) {
            now.scene_end = 0;
            now.effects = 0;
            flat_first = scene_over = false;
        }
        bound_surface = &next;
        pass_begin = now.steps.size();
        bound_target = canonical(fb_addr);
        targets.at(bound_target).drawn = true;
        if (now.steps.empty()) now.target = bound_target;
        now.whole &= now.target == bound_target;
        bound_depth = canonical(depth_address);
    }
    void begin_pass(VkCommandBuffer c, VkFramebuffer fb) {
        VkRenderPassBeginInfo ri{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
        ri.renderPass = pass;
        ri.framebuffer = fb;
        ri.renderArea.extent = {kWidth * scale, kHeight * scale};
        CmdBeginRenderPass(c, &ri, VK_SUBPASS_CONTENTS_INLINE);
        const VkViewport v{0.0f, 0.0f, 480.0f * static_cast<float>(scale), 272.0f * static_cast<float>(scale), 0.0f, 1.0f};
        CmdSetViewport(c, 0, 1, &v);
    }
    VkRect2D scissor() const {
        const auto clip = [](int32_t v, uint32_t max) { return static_cast<uint32_t>(std::clamp(v, 0, static_cast<int32_t>(max))); };
        const uint32_t x0 = clip(state.scissor_x0, kWidth), x1 = clip(state.scissor_x1, kWidth);
        const uint32_t y0 = clip(state.scissor_y0, kHeight), y1 = clip(state.scissor_y1, kHeight);
        return {{static_cast<int32_t>(x0 * scale), static_cast<int32_t>(y0 * scale)},
                {x1 > x0 ? (x1 - x0) * scale : 0, y1 > y0 ? (y1 - y0) * scale : 0}};
    }

    void bind_vertices(VkCommandBuffer c, const Buffer& vertices, const Buffer& indices) {
        const VkDeviceSize zero = 0;
        CmdBindIndexBuffer(c, indices.handle, 0, VK_INDEX_TYPE_UINT32);
        CmdBindVertexBuffers(c, 0, 1, &vertices.handle, &zero);
    }
    // `last` is what the command buffer has bound: a Step{} at the beginning of a pass, then the last batch.
    void run(VkCommandBuffer c, const Frame& f, const Step& s, Step& last, bool again = false) {
        if (s.pipeline == VK_NULL_HANDLE && s.track == nullptr) {
            const VkClearRect rect{s.area, 0, 1};
            CmdClearAttachments(c, s.count, s.clear, 1, &rect);
            return;
        }
        if (s.track != nullptr) {
            tracks->draw(c, static_cast<uint32_t>(&f - frames.data()), *s.track, {s.draw, scale, anisotropy, again, upscale}, f.set);
            last = Step{};
            return;
        }
        const bool first = last.pipeline == VK_NULL_HANDLE;
        if (s.pipeline != last.pipeline) CmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, s.pipeline);
        if (s.texture != last.texture) CmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 1, 1, &s.texture, 0, nullptr);
        if (first || std::memcmp(&s.area, &last.area, sizeof s.area) != 0) CmdSetScissor(c, 0, 1, &s.area);
        if (first || std::memcmp(s.blend, last.blend, sizeof s.blend) != 0) CmdSetBlendConstants(c, s.blend);
        if (first || std::memcmp(s.stencil, last.stencil, sizeof s.stencil) != 0) {
            CmdSetStencilReference(c, VK_STENCIL_FACE_FRONT_AND_BACK, s.stencil[0]);
            CmdSetStencilCompareMask(c, VK_STENCIL_FACE_FRONT_AND_BACK, s.stencil[1]);
            CmdSetStencilWriteMask(c, VK_STENCIL_FACE_FRONT_AND_BACK, s.stencil[2]);
        }
        // Anew in every pass: a driver may lose them over the passes of the effects, which have no vertices.
        if (first || s.car != last.car) bind_vertices(c, s.car != nullptr ? s.car->vertices : f.vertices, s.car != nullptr ? s.car->indices : f.indices);
        if (s.car != nullptr && (s.car != last.car || s.material != last.material))
            CmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 2, 1, &s.car->sets[s.material], 0, nullptr);
        if (s.reflection != VK_NULL_HANDLE && s.reflection != last.reflection)
            CmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, games_car_layout, 2, 1, &s.reflection, 0, nullptr);
        last = s;
        const uint32_t push[6] = {s.draw, scale, anisotropy, again, upscale, s.material | s.lamp << 16};
        CmdPushConstants(c, layout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof push, push);
        CmdDrawIndexed(c, s.count, 1, s.first_index, 0, 0);
    }

    // ---- between game frames ------------------------------------------------------------------------------
    // The frame just recorded becomes the newer one. To be called right before it is submitted.
    void keep_frame() {
        end_pass(true);
        if (now.steps.empty()) return;  // the game has drawn nothing: the last one still stands
        now.slot = current;
        now.flat_first = flat_first;
        motion_follows &= motion_known;
        motion_known = false;
        std::swap(older, newer);
        std::swap(newer, now);
        frames[newer.slot].again_recorded = false;
        const Clock::time_point since = Clock::now();
        newer_lasts = std::clamp<Clock::duration>(since - newer_since, std::chrono::milliseconds(10), std::chrono::milliseconds(70));
        newer_since = since;
        {
            const std::scoped_lock l(arrival_lock);
            ++kept_frames;
        }
        arrived.notify_one();
        now.steps.clear();
        now.batches.draws.clear();
        now.batches.ids.clear();
        now.batches.contents.clear();
        now.slot = ~0u;
    }
    bool can_draw_between() {
        if (newer.slot == ~0u || older.steps.empty() || !newer.whole || !older.whole) return false;
        if (!motion_known) {
            motion_known = true;
            motion = find_motion(older.batches, newer.batches, motion_follows ? &motion : nullptr);
            motion_follows = true;
            std::memcpy(frames[newer.slot].poses.data + 16, motion.from.data(), motion.from.size() * sizeof(Pose));
            if (motion.cut && picture_log != nullptr)
                std::fprintf(picture_log, "cut %llu angle %.3f move %.2f matched %u of %zu\n", static_cast<unsigned long long>(kept_frames),
                             static_cast<double>(motion.angle), static_cast<double>(std::hypot(motion.move[0], motion.move[1], motion.move[2])),
                             motion.matched, motion.from.size());
        }
        return !motion.cut;
    }

    void make_outs() {
        out = make_surface(make_colour(frames[current].upload_cmd), make_depth(frames[current].upload_cmd));
        for (Out& o : outs) {
            o.cmd = command_buffers<1>()[0];
            o.fence = signalled_fence();
            o.acquired = semaphore();
        }
    }
    // The next Out, free and with its command buffer begun.
    Out& begin_out() {
        Out& o = outs[next_out];
        next_out = (next_out + 1) % kOuts;
        check(WaitForFences(device, 1, &o.fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
        VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        check(BeginCommandBuffer(o.cmd, &bi), "vkBeginCommandBuffer");
        return o;
    }
    void submit_out(Out& o, VkSemaphore wait = VK_NULL_HANDLE, VkSemaphore signal = VK_NULL_HANDLE) {
        check(EndCommandBuffer(o.cmd), "vkEndCommandBuffer");
        if (o.slot == ~0u) return submit_commands({&o.cmd, 1}, o.fence, wait, signal);
        const VkCommandBuffer c[2] = {frames[o.slot].again, o.cmd};
        submit_commands(c, o.fence, wait, signal);
    }
    // Makes `o` begin with the picture at t between the last two game frames, in out.colour. The commands stay the
    // same for a game frame; only the time in its buffer changes, so the picture before must be done with it.
    void draw_between(Out& o, float t) {
        Frame& f = frames[newer.slot];
        if (!f.again_recorded) record_again(f);
        for (const Out& other : outs)
            if (other.slot == newer.slot) check(WaitForFences(device, 1, &other.fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
        o.slot = newer.slot;
        std::memcpy(f.poses.data, &t, sizeof t);
    }
    void record_again(Frame& f) {
        f.again_recorded = true;
        const VkCommandBuffer c = f.again;
        const VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        check(BeginCommandBuffer(c, &bi), "vkBeginCommandBuffer");
        record(c, f, out, newer.steps, newer.scene_end, newer.effects, true, newer.batches.draws);
        check(EndCommandBuffer(c), "vkEndCommandBuffer");
    }

    void flush_batch() {
        if (index_count == 0) return;
        const uint32_t count = std::exchange(index_count, 0);
        const VkRect2D area = scissor();
        if (area.extent.width == 0 || area.extent.height == 0) return;
        bind_target(state.depth_addr);
        if (!glass.empty() && (batch_flat || state.vp_xscale != glass_view[0] || state.vp_xcenter != glass_view[1] || state.vp_ycenter != glass_view[2]))
            draw_glass();
        Step step;
        step.pipeline = pipeline(key);
        step.texture = texture->chain.set;
        step.host = host_draws;
        step.area = area;
        step.first_index = first_index;
        step.count = count;
        if (blend.enable) rgba(state.blend_fix_dst, step.blend);
        step.stencil[0] = state.stencil_ref;
        step.stencil[1] = state.stencil_mask;
        step.stencil[2] = state.stencil_write_mask;
        step.draw = add_draw(draw, std::exchange(batch_id, 0), batch_contents);
        if (key.kind == PipelineKey::kGamesCar) {
            step.reflection = car_reflection;
            step.material = car_material();
            car_draws.push_back(step.draw);
        }
        const bool scene = std::exchange(batch_scene, false);
        const size_t before = now.scene_end;
        add_step(step, scene);
        if (now.scene_end == before && batch_flat) (now.scene_end == 0 ? flat_first : scene_over) = true;
        batch_flat = false;
        ++counted.batches;
    }

    VkPipeline pipeline(const PipelineKey& k) {
        {
            const std::scoped_lock lock(pipelines_lock);
            if (const auto it = pipelines.find(k); it != pipelines.end()) return it->second;
        }
        if (k.kind < PipelineKey::kCar && std::ranges::find(kKnownPipelines, k) == std::end(kKnownPipelines))
            std::fprintf(stderr, "[gpu] not in gpu_ge_pipelines.inc: {%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d},\n",
                         k.kind, k.topology, k.cull, k.write_mask, k.depth_test, k.depth_write, k.depth_func, k.clamp, k.stencil_test,
                         k.stencil_func, k.stencil_fail, k.stencil_zfail, k.stencil_pass, k.blend, k.blend_op, k.blend_src, k.blend_dst);
        const VkPipeline p = make_pipeline(k);
        const std::scoped_lock lock(pipelines_lock);
        return pipelines.try_emplace(k, p).first->second;
    }
    VkPipeline make_pipeline(const PipelineKey& k) {
        VkPipelineShaderStageCreateInfo stages[2]{};
        for (VkPipelineShaderStageCreateInfo& s : stages) {
            s.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
            s.pName = "main";
        }
        stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
        stages[0].module = k.kind >= PipelineKey::kCar ? car_vert : k.kind == PipelineKey::kGamesCar ? games_car_vert : k.kind == PipelineKey::kReady ? ready_vert : raw_vert;
        stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        stages[1].module = k.kind >= PipelineKey::kCar ? car_frag : k.kind == PipelineKey::kGamesCar ? games_car_frag : frag;
        const uint32_t what = k.kind - PipelineKey::kCar;  // kWhat of gpu_car.frag
        const VkSpecializationMapEntry entry{0, 0, sizeof what};
        const VkSpecializationInfo special{1, &entry, sizeof what, &what};
        if (k.kind >= PipelineKey::kCar) stages[1].pSpecializationInfo = &special;
        const bool car = k.kind >= PipelineKey::kCar;
        const VkVertexInputBindingDescription binding{0, car ? uint32_t{sizeof(gt::car::Vertex)} : uint32_t{sizeof(ReadyVertex)}, VK_VERTEX_INPUT_RATE_VERTEX};
        const VkVertexInputAttributeDescription attributes[5] = {{0, 0, VK_FORMAT_R32G32B32A32_SFLOAT, 0},
                                                                 {1, 0, VK_FORMAT_R8G8B8A8_UNORM, 16},
                                                                 {2, 0, VK_FORMAT_R32G32B32A32_SFLOAT, 20},
                                                                 {3, 0, VK_FORMAT_R32_UINT, 36},
                                                                 {4, 0, VK_FORMAT_R32G32B32A32_SFLOAT, 40}};
        const VkVertexInputAttributeDescription car_attributes[4] = {{0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(gt::car::Vertex, position)},
                                                                     {1, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(gt::car::Vertex, normal)},
                                                                     {2, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(gt::car::Vertex, tangent)},
                                                                     {3, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(gt::car::Vertex, uv)}};
        VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        if (k.kind != PipelineKey::kRaw && k.kind != PipelineKey::kGamesCar) {
            vi.vertexBindingDescriptionCount = 1;
            vi.pVertexBindingDescriptions = &binding;
            vi.vertexAttributeDescriptionCount = car ? 4 : 5;
            vi.pVertexAttributeDescriptions = car ? car_attributes : attributes;
        }
        VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        ia.topology = static_cast<VkPrimitiveTopology>(k.topology);
        VkPipelineViewportStateCreateInfo vp{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
        vp.viewportCount = vp.scissorCount = 1;
        VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        rs.depthClampEnable = k.clamp;
        rs.cullMode = k.cull == 1 ? VK_CULL_MODE_FRONT_BIT : k.cull == 2 ? VK_CULL_MODE_BACK_BIT : VK_CULL_MODE_NONE;
        rs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
        rs.lineWidth = 1.0f;
        VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
        ds.depthTestEnable = k.depth_test;
        ds.depthWriteEnable = k.depth_write;
        ds.depthCompareOp = compare_op(k.depth_func);
        ds.stencilTestEnable = k.stencil_test;
        ds.front.failOp = stencil_op(k.stencil_fail);
        ds.front.depthFailOp = stencil_op(k.stencil_zfail);
        ds.front.passOp = stencil_op(k.stencil_pass);
        // The GE compares reference with stencil, as Vulkan does.
        ds.front.compareOp = compare_op(k.stencil_func);
        ds.back = ds.front;
        VkPipelineColorBlendAttachmentState at{};
        at.blendEnable = k.blend;
        at.srcColorBlendFactor = static_cast<VkBlendFactor>(k.blend_src);
        at.dstColorBlendFactor = static_cast<VkBlendFactor>(k.blend_dst);
        at.colorBlendOp = static_cast<VkBlendOp>(k.blend_op);
        at.colorWriteMask = k.write_mask;
        VkPipelineColorBlendStateCreateInfo cb{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
        cb.attachmentCount = 1;
        cb.pAttachments = &at;
        static constexpr VkDynamicState dynamic[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_BLEND_CONSTANTS,
                                                     VK_DYNAMIC_STATE_STENCIL_REFERENCE, VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK,
                                                     VK_DYNAMIC_STATE_STENCIL_WRITE_MASK};
        VkPipelineDynamicStateCreateInfo dy{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
        dy.dynamicStateCount = std::size(dynamic);
        dy.pDynamicStates = dynamic;
        VkGraphicsPipelineCreateInfo gi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        gi.stageCount = 2;
        gi.pStages = stages;
        gi.pVertexInputState = &vi;
        gi.pInputAssemblyState = &ia;
        gi.pViewportState = &vp;
        gi.pRasterizationState = &rs;
        gi.pMultisampleState = &ms;
        gi.pDepthStencilState = &ds;
        gi.pColorBlendState = &cb;
        gi.pDynamicState = &dy;
        gi.layout = k.kind == PipelineKey::kGamesCar ? games_car_layout : layout;
        gi.renderPass = pass;
        VkPipeline p = VK_NULL_HANDLE;
        check(CreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &gi, nullptr, &p), "vkCreateGraphicsPipelines");
        return p;
    }

    // ---- presentation -------------------------------------------------------------------------------------
    void make_swapchain() {
        VkSurfaceCapabilitiesKHR caps;
        check(GetPhysicalDeviceSurfaceCapabilitiesKHR(physical, surface, &caps), "surface capabilities");
        const auto sized = [](VkExtent2D e) { return WindowSize{e.width, e.height}; };
        const WindowSize size = swapchain_size(sized(caps.currentExtent), sized(caps.minImageExtent), sized(caps.maxImageExtent), window_size);
        if (size.width == 0) return;  // minimised: the swapchain stays as it is until there is a window again
        uint32_t n = 0;
        GetPhysicalDeviceSurfaceFormatsKHR(physical, surface, &n, nullptr);
        std::vector<VkSurfaceFormatKHR> formats(n);
        GetPhysicalDeviceSurfaceFormatsKHR(physical, surface, &n, formats.data());
        VkSurfaceFormatKHR format = formats.at(0);
        for (const VkSurfaceFormatKHR& f : formats)
            if (f.format == VK_FORMAT_B8G8R8A8_UNORM || f.format == VK_FORMAT_R8G8B8A8_UNORM) { format = f; break; }
        GetPhysicalDeviceSurfacePresentModesKHR(physical, surface, &n, nullptr);
        std::vector<VkPresentModeKHR> modes(n);
        GetPhysicalDeviceSurfacePresentModesKHR(physical, surface, &n, modes.data());
        VkPresentModeKHR mode = VK_PRESENT_MODE_FIFO_KHR;  // the emulated vblank paces the game, not the display
        for (VkPresentModeKHR wanted : {VK_PRESENT_MODE_IMMEDIATE_KHR, VK_PRESENT_MODE_MAILBOX_KHR})
            if (std::find(modes.begin(), modes.end(), wanted) != modes.end()) mode = wanted;
        if (const char* sync = std::getenv("GT_VSYNC"); sync != nullptr && *sync == '1') mode = VK_PRESENT_MODE_FIFO_KHR;
        extent = {size.width, size.height};
        made_for = caps.currentExtent.width == UINT32_MAX ? window_size : WindowSize{};
        VkSwapchainCreateInfoKHR i{VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
        i.surface = surface;
        i.minImageCount = std::max(caps.minImageCount, 3u);
        if (caps.maxImageCount != 0) i.minImageCount = std::min(i.minImageCount, caps.maxImageCount);
        i.imageFormat = format.format;
        i.imageColorSpace = format.colorSpace;
        i.imageExtent = extent;
        i.imageArrayLayers = 1;
        i.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
        i.preTransform = caps.currentTransform;
        i.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        i.presentMode = mode;
        i.clipped = VK_TRUE;
        i.oldSwapchain = swapchain;
        DeviceWaitIdle(device);
        VkSwapchainKHR made;
        check(CreateSwapchainKHR(device, &i, nullptr, &made), "vkCreateSwapchainKHR");
        if (swapchain != VK_NULL_HANDLE) DestroySwapchainKHR(device, swapchain, nullptr);
        swapchain = made;
        GetSwapchainImagesKHR(device, swapchain, &n, nullptr);
        swap_images.resize(n);
        GetSwapchainImagesKHR(device, swapchain, &n, swap_images.data());
        for (VkSemaphore s : rendered) DestroySemaphore(device, s, nullptr);
        rendered.clear();
        for (uint32_t k = 0; k < n; ++k) rendered.push_back(semaphore());
    }

    void present(uint32_t address, ge::PixelFormat format) {
        const GameLock lock(*this);
        if (!show_error.empty()) throw std::runtime_error(show_error);
        keep_frame();
        if (surface == VK_NULL_HANDLE) {
            submit();
            ++presented;
            next_frame();
            return;
        }
        shown = target(address, format).colour.image;
        shown_address = canonical(address);
        if (picture_log != nullptr)
            std::fprintf(picture_log, "frame %llu %s steps %zu whole %d\n", static_cast<unsigned long long>(kept_frames),
                         shown_address == newer.target ? "newer" : shown_address == older.target ? "older" : "other",
                         newer.steps.size(), newer.whole);
        window_size = window->drawable_size();
        end_pass();
        if (overlay) shown = painted(address, format);
        if (most_per_second != 0) {
            submit();
            ++presented;
            next_frame();
            if (!show_thread.joinable()) show_thread = std::jthread([this](const std::stop_token& stop) { show_pictures(stop); });
            return;
        }
        uint32_t index = 0;
        bool shows = false;
        {
            const Waiting waiting{*this};
            shows = acquire(frames[current].acquired, index);
        }
        if (shows) {
            blit_to_window(frames[current].cmd, shown, index);
            submit(frames[current].acquired, rendered[index]);
            const Waiting waiting{*this};
            show(index);
        } else {
            submit();
        }
        ++presented;
        next_frame();
    }
    // The next image of the window; false while there is none (minimised).
    bool acquire(VkSemaphore done, uint32_t& index) {
        for (int attempt = 0; attempt < 2; ++attempt) {
            const VkResult r = swapchain == VK_NULL_HANDLE ? VK_ERROR_OUT_OF_DATE_KHR
                                                           : AcquireNextImageKHR(device, swapchain, UINT64_MAX, done, VK_NULL_HANDLE, &index);
            if (r != VK_ERROR_OUT_OF_DATE_KHR) {
                if (r != VK_SUBOPTIMAL_KHR) check(r, "vkAcquireNextImageKHR");
                return true;
            }
            const std::scoped_lock lock(gpu);
            make_swapchain();
        }
        return false;
    }
    void blit_to_window(VkCommandBuffer c, VkImage source, uint32_t index) {
        const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier(c, source, colour, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        barrier(c, swap_images[index], colour, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        const VkClearColorValue black{};
        const VkImageSubresourceRange all{colour, 0, 1, 0, 1};
        CmdClearColorImage(c, swap_images[index], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &black, 1, &all);
        barrier(c, swap_images[index], colour, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        const Rect to = fit_rect(480 * scale, 272 * scale, extent.width, extent.height, window->options().integer_scale);
        VkImageBlit b{};
        b.srcSubresource = b.dstSubresource = {colour, 0, 0, 1};
        b.srcOffsets[1] = {static_cast<int32_t>(480 * scale), static_cast<int32_t>(272 * scale), 1};
        b.dstOffsets[0] = {to.x, to.y, 0};
        b.dstOffsets[1] = {to.x + to.w, to.y + to.h, 1};
        CmdBlitImage(c, source, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, swap_images[index], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &b,
                     window->options().integer_scale ? VK_FILTER_NEAREST : VK_FILTER_LINEAR);
        if (picture_file != nullptr) copy_for_log(c, source);
        barrier(c, source, colour, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        barrier(c, swap_images[index], colour, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    }
    void copy_for_log(VkCommandBuffer c, VkImage source) {
        const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        if (logged.image == VK_NULL_HANDLE) {
            logged = make_image(kLogWidth, kLogHeight, 1, kColour, VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT, true);
            logged_pixels = make_buffer(kLogBytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_HOST_CACHED_BIT);
        }
        barrier(c, logged.image, colour, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageBlit b{};
        b.srcSubresource = b.dstSubresource = {colour, 0, 0, 1};
        b.srcOffsets[1] = {static_cast<int32_t>(480 * scale), static_cast<int32_t>(272 * scale), 1};
        b.dstOffsets[1] = {kLogWidth, kLogHeight, 1};
        CmdBlitImage(c, source, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, logged.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &b, VK_FILTER_LINEAR);
        barrier(c, logged.image, colour, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        VkBufferImageCopy r{};
        r.imageSubresource = {colour, 0, 0, 1};
        r.imageExtent = {kLogWidth, kLogHeight, 1};
        CmdCopyImageToBuffer(c, logged.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, logged_pixels.handle, 1, &r);
    }
    void show(uint32_t index) {
        VkPresentInfoKHR pi{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
        pi.waitSemaphoreCount = 1;
        pi.pWaitSemaphores = &rendered[index];
        pi.swapchainCount = 1;
        pi.pSwapchains = &swapchain;
        pi.pImageIndices = &index;
        const VkResult r = QueuePresentKHR(queue, &pi);
        ++pictures;
        if (picture_log != nullptr)
            std::fprintf(picture_log, "shown %.3f %llu %.3f\n",
                         std::chrono::duration<double, std::milli>(Clock::now().time_since_epoch()).count(),
                         static_cast<unsigned long long>(kept_frames), static_cast<double>(shown_t));
        if (picture_file != nullptr) {
            check(DeviceWaitIdle(device), "vkDeviceWaitIdle");
            std::fwrite(logged_pixels.data, 1, kLogBytes, picture_file);
        }
        if (r != VK_ERROR_OUT_OF_DATE_KHR && r != VK_SUBOPTIMAL_KHR) check(r, "vkQueuePresentKHR");
        // A surface without a size of its own never says that the window has another one.
        const bool resized = made_for.width != 0 && (made_for.width != window_size.width || made_for.height != window_size.height);
        if (r != VK_SUCCESS || resized) make_swapchain();
    }

    void set_rate(uint32_t rate) {
        {
            const GameLock lock(*this);
            if (rate == most_per_second) return;
            most_per_second = rate;
        }
        if (rate == 0) show_thread = {};  // joined without the lock, which it takes
    }

    // Shows up to most_per_second pictures, everything on its way from the frame before to the last one; see
    // picture_time(). A GPU that cannot keep up shows fewer: the time of a picture is taken when it is drawn.
    void show_pictures(const std::stop_token& stop) try {
        Clock::time_point next = Clock::now();
        uint64_t seen = 0;
        while (!stop.stop_requested()) {
            {
                std::unique_lock l(arrival_lock);
                arrived.wait_until(l, stop, next, [&] { return follow_frames && kept_frames != seen; });
            }
            if (stop.stop_requested()) break;
            // All waiting happens here, without the lock.
            for (const Out& out : outs) check(WaitForFences(device, 1, &out.fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
            Out* const o = &begin_out();
            uint32_t index = 0;
            if (!acquire(o->acquired, index)) {  // nothing to show into: look again in a while, not at once
                check(EndCommandBuffer(o->cmd), "vkEndCommandBuffer");
                follow_frames = false;
                next = Clock::now() + std::chrono::milliseconds(16);
                continue;
            }
            while (game_waits != 0) std::this_thread::yield();
            const std::scoped_lock lock(gpu);
            o->slot = ~0u;
            VkImage picture = shown;
            const Clock::time_point now_is = Clock::now();
            const uint32_t rate = std::max(most_per_second, 1u);
            const float since = std::chrono::duration<float>(now_is - newer_since).count();
            const float lasts = std::chrono::duration<float>(newer_lasts).count();
            seen = kept_frames;
            shown_t = -1.0f;
            if (can_draw_between() && (shown_address == newer.target || shown_address == older.target)) {
                shown_t = picture_time(rate, lasts, since);
                draw_between(*o, shown_t);
                picture = out.colour.image;
                ++pictures_between;
            }
            blit_to_window(o->cmd, picture, index);
            submit_out(*o, o->acquired, rendered[index]);
            show(index);
            const Clock::duration period = std::chrono::duration_cast<Clock::duration>(std::chrono::seconds(1)) / rate;
            const uint32_t k = pictures_per_frame(rate, lasts);
            follow_frames = k != 0;
            if (k == 0) {
                next = std::max(next + period, Clock::now());
                continue;
            }
            // The next of this frame's k pictures; after the last one, the next frame (or, without one, a late repeat).
            const long done = std::lround(since * static_cast<float>(rate)) + 1;
            next = done < static_cast<long>(k) ? newer_since + done * period : std::max(newer_since + 2 * newer_lasts, Clock::now() + period);
        }
    } catch (const std::exception& e) {
        const std::scoped_lock lock(gpu);
        show_error = e.what();  // present() throws it
    }

    // The picture at a guest address, 480 * at_scale pixels wide; at_scale is `scale` or 1.
    std::vector<uint32_t> read(uint32_t address, ge::PixelFormat format, uint32_t at_scale) {
        const VkImage source = target(address, format).colour.image;
        end_pass();
        const uint32_t w = 480 * at_scale, h = 272 * at_scale;
        make_readback();
        if (shrunk.image == VK_NULL_HANDLE)
            shrunk = make_image(480, 272, 1, kColour, VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT);
        const VkCommandBuffer c = frames[current].cmd;
        const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier(c, source, colour, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        if (at_scale != scale) {
            barrier(c, shrunk.image, colour, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            VkImageBlit b{};
            b.srcSubresource = b.dstSubresource = {colour, 0, 0, 1};
            b.srcOffsets[1] = {static_cast<int32_t>(480 * scale), static_cast<int32_t>(272 * scale), 1};
            b.dstOffsets[1] = {480, 272, 1};
            CmdBlitImage(c, source, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, shrunk.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &b, VK_FILTER_LINEAR);
            barrier(c, shrunk.image, colour, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        }
        VkBufferImageCopy r{};
        r.imageSubresource = {colour, 0, 0, 1};
        r.imageExtent = {w, h, 1};
        CmdCopyImageToBuffer(c, at_scale != scale ? shrunk.image : source, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, readback.handle, 1, &r);
        barrier(c, source, colour, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        submit_part();
        check(WaitForFences(device, 1, &frames[current].fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
        std::vector<uint32_t> px(size_t{w} * h);
        std::memcpy(px.data(), readback.data, px.size() * 4);
        next_frame();
        return px;
    }
    std::vector<uint32_t> read_between(float t) {
        if (!can_draw_between()) return {};
        const uint32_t w = 480 * scale, h = 272 * scale;
        Out& o = begin_out();
        draw_between(o, t);
        make_readback();
        const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier(o.cmd, out.colour.image, colour, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        VkBufferImageCopy r{};
        r.imageSubresource = {colour, 0, 0, 1};
        r.imageExtent = {w, h, 1};
        CmdCopyImageToBuffer(o.cmd, out.colour.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, readback.handle, 1, &r);
        barrier(o.cmd, out.colour.image, colour, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        submit_out(o);
        check(WaitForFences(device, 1, &o.fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
        std::vector<uint32_t> px(size_t{w} * h);
        std::memcpy(px.data(), readback.data, px.size() * 4);
        return px;
    }
    // ---- photo --------------------------------------------------------------------------------------------
    void destroy(Texture& t) {
        if (t.view != VK_NULL_HANDLE) DestroyImageView(device, t.view, nullptr);
        if (t.image != VK_NULL_HANDLE) DestroyImage(device, t.image, nullptr);
        if (t.memory != VK_NULL_HANDLE) FreeMemory(device, t.memory, nullptr);
        t = {};
    }
    void destroy(PostImage& p) {
        if (p.framebuffer != VK_NULL_HANDLE) DestroyFramebuffer(device, p.framebuffer, nullptr);
        destroy(p.image);
        p = {};
    }
    // The last game frame once more, on a surface of its own; nothing of it stays.
    std::vector<uint32_t> photo(const Photo& p, PhotoFault& fault) {
        const GameLock lock(*this);
        const uint32_t size = p.original ? 1 : std::clamp(p.scale, 1u, 32u);
        if (newer.slot == ~0u || newer.scene_end == 0 || !newer.whole) return fault = PhotoFault::NoPicture, std::vector<uint32_t>{};
        if (size * kWidth > properties.limits.maxImageDimension2D) return fault = PhotoFault::TooLarge, std::vector<uint32_t>{};
        // A card that runs dry in the middle of a picture is lost, and the game with it: the limit is well before that.
        // Per pixel: colour 4 bytes, depth and stencil 8, with effects another 10.
        const uint32_t wanted = p.original ? 0 : wanted_effects_of(newer.flat_first);
        const VkDeviceSize needs = VkDeviceSize{kWidth} * kHeight * size * size * (wanted != 0 ? 22 : 12);
        VkDeviceSize has = 0;
        for (uint32_t i = 0; i < memory.memoryHeapCount; ++i)
            if ((memory.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) != 0) has = std::max(has, memory.memoryHeaps[i].size);
        if (needs > has / 2) return fault = PhotoFault::TooLarge, std::vector<uint32_t>{};
        check(DeviceWaitIdle(device), "vkDeviceWaitIdle");
        Frame& f = frames[newer.slot];
        const uint32_t live = scale, live_anisotropy = anisotropy, live_upscale = upscale;
        const Effects live_effects = effects;
        std::vector<Step> steps(newer.steps.begin(), p.display ? newer.steps.end() : newer.steps.begin() + static_cast<std::ptrdiff_t>(newer.scene_end));
        std::erase_if(steps, [](const Step& s) { return s.host; });
        for (Step& s : steps) {
            s.area.offset = {s.area.offset.x / static_cast<int32_t>(live) * static_cast<int32_t>(size), s.area.offset.y / static_cast<int32_t>(live) * static_cast<int32_t>(size)};
            s.area.extent = {s.area.extent.width / live * size, s.area.extent.height / live * size};
        }
        // At the PSP's own size vertices snap to its pixels and colours are its framebuffer's.
        const std::vector<uint8_t> draws(f.draws.data, f.draws.data + f.draws.used);
        if ((live == 1) != (size == 1))
            for (VkDeviceSize at = 0; at < f.draws.used; at += sizeof(GeDraw)) {
                auto& d = *reinterpret_cast<GeDraw*>(f.draws.data + at);
                d.vp_scale[3] = size == 1 ? 1.0f : 0.0f;
                d.flags[0] = (d.flags[0] & ~96u) | (size == 1 ? d.flags[0] >> 22 & 96u : 0u);
            }
        PostImage live_post[3] = {scene_copy, edges, weights};
        Surface s;
        Buffer pixels;
        VkDeviceMemory pixel_memory = VK_NULL_HANDLE;
        const auto leave = [&] {
            DeviceWaitIdle(device);
            std::memcpy(f.draws.data, draws.data(), draws.size());
            size_t k = 0;
            for (PostImage* image : {&scene_copy, &edges, &weights}) {
                PostImage& own = live_post[k++];
                if (image->image.image != own.image.image) destroy(*image);
                *image = own;
            }
            if (s.set != VK_NULL_HANDLE) FreeDescriptorSets(device, post_pool, 1, &s.set);
            for (const VkFramebuffer fb : {s.framebuffer, s.colour_only})
                if (fb != VK_NULL_HANDLE) DestroyFramebuffer(device, fb, nullptr);
            if (s.depth_only != VK_NULL_HANDLE) DestroyImageView(device, s.depth_only, nullptr);
            destroy(s.colour);
            destroy(s.depth);
            if (pixels.handle != VK_NULL_HANDLE) DestroyBuffer(device, pixels.handle, nullptr);
            if (pixel_memory != VK_NULL_HANDLE) FreeMemory(device, pixel_memory, nullptr);
            scale = live;
            anisotropy = live_anisotropy;
            upscale = live_upscale;
            effects = live_effects;
            photo_taps = 0;
        };
        std::vector<uint32_t> px;
        try {
            if (wanted != 0 && post_pass == VK_NULL_HANDLE) {
                make_post();
                live_post[0] = scene_copy;
                live_post[1] = edges;
                live_post[2] = weights;
            }
            scale = size;
            if (p.original) anisotropy = 1, upscale = 0;
            photo_taps = 256;
            const uint32_t w = kWidth * scale, h = kHeight * scale;
            s.colour = make_image(w, h, 1, kColour, kColourUse, true);
            s.depth = make_image(w, h, 1, kDepth, kDepthUse, true);
            s.framebuffer = make_framebuffer(pass, {s.colour.view, s.depth.view}, w, h);
            if (wanted != 0) {
                scene_copy = edges = weights = {};
                make_post_images(true);
                prepare_post(s);
            }
            pixels = make_buffer(VkDeviceSize{480 * 272 * 4} * scale * scale, VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_HOST_CACHED_BIT, &pixel_memory);
            Out& o = begin_out();
            o.slot = ~0u;
            const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
            const VkImageSubresourceRange all{colour, 0, 1, 0, 1};
            const VkClearColorValue black{};
            barrier(o.cmd, s.colour.image, colour, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            CmdClearColorImage(o.cmd, s.colour.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &black, 1, &all);
            barrier(o.cmd, s.colour.image, colour, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
            clear_depth(o.cmd, s.depth.image);
            record(o.cmd, f, s, steps, newer.scene_end, wanted, false, newer.batches.draws);
            barrier(o.cmd, s.colour.image, colour, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            VkBufferImageCopy r{};
            r.imageSubresource = {colour, 0, 0, 1};
            r.imageExtent = {480 * scale, 272 * scale, 1};
            CmdCopyImageToBuffer(o.cmd, s.colour.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, pixels.handle, 1, &r);
            submit_out(o);
            check(WaitForFences(device, 1, &o.fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
            const auto* from = reinterpret_cast<const uint32_t*>(pixels.data);
            if (!p.original) {
                px.assign(from, from + size_t{480 * 272} * scale * scale);
            } else {
                const size_t k = std::clamp(p.scale, 1u, 32u);
                px.resize(480 * 272 * k * k);
                for (size_t y = 0; y < 272 * k; ++y)
                    for (size_t x = 0; x < 480 * k; ++x) px[y * 480 * k + x] = from[y / k * 480 + x / k];
            }
        } catch (const std::exception& e) {
            std::fprintf(stderr, "[gpu] photo: %s\n", e.what());
            fault = PhotoFault::TooLarge;
            px = {};
        }
        leave();
        return px;
    }
    void make_readback() {
        if (readback.handle == VK_NULL_HANDLE)
            readback = make_buffer(VkDeviceSize{480 * 272 * 4} * scale * scale,
                                   VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_CACHED_BIT);
    }
    // The frame read back, drawn on by the overlay and put in a picture of its own.
    VkImage painted(uint32_t address, ge::PixelFormat format) {
        const uint32_t w = 480 * scale, h = 272 * scale;
        std::vector<uint32_t> px = read(address, format, scale);  // submits and begins the next frame
        overlay(px.data(), w, h);
        std::memcpy(readback.data, px.data(), px.size() * 4);
        if (cover.image == VK_NULL_HANDLE)
            cover = make_image(w, h, 1, kColour, VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
        const VkCommandBuffer c = frames[current].cmd;
        const VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier(c, cover.image, colour, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkBufferImageCopy r{};
        r.imageSubresource = {colour, 0, 0, 1};
        r.imageExtent = {w, h, 1};
        CmdCopyBufferToImage(c, readback.handle, cover.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
        barrier(c, cover.image, colour, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        newer.whole = false;  // no pictures in between: they would not have the drawing
        return cover.image;
    }
    Overlay overlay;
    Texture shrunk, cover;
    Buffer readback;
    static constexpr uint32_t kLogWidth = 240, kLogHeight = 136, kLogBytes = kLogWidth * kLogHeight * 4;
    Texture logged;
    Buffer logged_pixels;
};

GpuGe::GpuGe(const GuestView& guest, Window* window, const Options& options) : d_(std::make_unique<Impl>(guest, window, options)) {}
GpuGe::~GpuGe() = default;

void GpuGe::set_effects(const Effects& effects) { d_->effects = effects; }
void GpuGe::set_pictures_per_second(uint32_t rate) { d_->set_rate(rate); }
void GpuGe::set_overlay(Overlay overlay) { d_->overlay = std::move(overlay); }

bool GpuGe::guest_access(uint32_t address, uint32_t bytes, bool write) { return d_->guest_access(address, bytes, write); }

void GpuGe::begin_frame(uint32_t fb_addr, uint32_t, ge::PixelFormat format) {
    if (fb_addr == d_->fb_addr && format == d_->fb_format) return;
    d_->flush_batch();
    d_->fb_addr = fb_addr;
    d_->fb_format = format;
    d_->stale_state = true;
}

void GpuGe::set_state(const ge::GeState& state) {
    d_->state.tex_level_word = state.tex_level_word;
    d_->state.tex_lod_bias = state.tex_lod_bias;
    if (state == d_->state) return;
    d_->flush_batch();
    d_->state = state;
    d_->stale_state = true;
}

// Every vertex carries it: no new batch.
void GpuGe::set_texture_level(const ge::GeState& state) {
    d_->state.tex_level_word = state.tex_level_word;
    d_->state.tex_lod_bias = state.tex_lod_bias;
}

ge::TextureHandle GpuGe::upload_texture(const ge::TextureUpload& tex) {
    if (tex.levels == nullptr || tex.level_count == 0 || tex.levels[0].width == 0 || tex.levels[0].height == 0) return ge::kNoTexture;
    VkDeviceSize bytes = 0;  // to be copied now; a picture handed over in rows has none
    for (uint32_t i = 0; i < tex.level_count; ++i)
        if (tex.levels[i].rgba8 != nullptr) bytes += Impl::level_bytes(tex.levels[i], tex.bc7);
    if (bytes > kUploadBytes - kPictureBytes - (64u << 10)) return ge::kNoTexture;  // more than a frame's buffer holds
    const ge::TextureHandle handle = d_->next_texture++;
    d_->textures.emplace(handle, tex.hd ? d_->make_hd_texture(tex) : d_->make_texture(tex));
    return handle;
}
bool GpuGe::takes_bc7() const { return d_->has_bc; }
uint64_t GpuGe::video_memory() const {
    uint64_t has = 0;
    for (uint32_t i = 0; i < d_->memory.memoryHeapCount; ++i)
        if ((d_->memory.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) != 0) has = std::max<uint64_t>(has, d_->memory.memoryHeaps[i].size);
    return has;
}

void GpuGe::upload_rows(ge::TextureHandle handle, uint32_t level, uint32_t first_row, const ge::TextureLevel& rows) {
    if (const auto it = d_->textures.find(handle); it != d_->textures.end()) d_->upload_rows(it->second, level, first_row, rows);
}

void GpuGe::release_texture(ge::TextureHandle handle) {
    const auto it = d_->textures.find(handle);
    if (it == d_->textures.end()) return;
    if (d_->texture == &it->second) {
        d_->flush_batch();
        d_->stale_state = true;
    }
    Impl::Frame& f = d_->frames[d_->current];
    f.free_textures.push_back(it->second);
    f.freed_after = d_->kept_frames;
    d_->textures.erase(it);
}

void GpuGe::draw_ge(ge::Primitive prim, const ge::GeVertex* vertices, uint32_t count) { d_->draw_ready(prim, vertices, count); }

void GpuGe::draw_ge_source(ge::Primitive prim, const ge::GeVertexSource* source, uint32_t count) {
    const ge::GeRawVertices r = source->raw();
    const bool two_dimensional = r.transform->projection[11] == 0.0f && r.transform->projection[15] == 1.0f;
    const bool triangles = prim == ge::Primitive::Triangles || prim == ge::Primitive::TriangleStrip || prim == ge::Primitive::TriangleFan;
    // 2D: without perspective. Only when their pictures are to be upscaled does it matter.
    const bool flat = d_->upscale != 0 && triangles && d_->state.texture_enable &&
                      (r.layout->through || two_dimensional);
    const auto drawn = [&] {
        if (r.layout->through) return;  // the frame around the mirror, drawn before the scene
        (two_dimensional ? d_->batch_flat : d_->batch_scene) = true;
    };
    // A longer draw than 16-bit indices reach may not fit the buffers as it is: it goes the decoded way, in parts.
    if (!flat && triangles && !r.layout->through && r.layout->weight_type == 0 && r.layout->morph_count == 1 && count <= 0x10000) {
        d_->draw_raw(prim, r);
        return drawn();
    }
    d_->decoded.resize(count);
    source->decode(d_->decoded.data());
    if (flat) d_->draw_flat_triangles(prim, d_->decoded.data(), count);
    else d_->draw_ready(prim, d_->decoded.data(), count);
    drawn();
}

bool GpuGe::draw_car(const ge::CarMark& mark, const ge::GeVertexSource& first) { return d_->draw_car(mark, first.raw()); }
void GpuGe::end_car() { d_->end_car(); }
void GpuGe::set_track(std::shared_ptr<const TrackModel> track) {
    d_->track_cars.clear();
    d_->tracks->set(std::move(track));
}
TrackRefusal GpuGe::track_refusal(const gt::track::Table& table) const { return d_->tracks->refusal(table); }
void GpuGe::set_track_detail(TrackDetail detail) { d_->tracks->set_detail(detail); }
TrackState GpuGe::track_state(std::string* why) const { return d_->tracks->state(why); }
uint64_t GpuGe::track_bytes() const { return d_->tracks->bytes(); }
uint32_t GpuGe::add_car(std::shared_ptr<const CarModel> model, std::string& why) { return d_->add_car(std::move(model), why); }
void GpuGe::drop_car(uint32_t number) { d_->drop_car(number); }

void GpuGe::clear(const ge::ClearDesc& desc) {
    d_->flush_batch();
    d_->draw_glass();
    const VkRect2D area = d_->scissor();
    if (area.extent.width == 0 || area.extent.height == 0) return;
    d_->reserve(0, 0, 0, 0);
    d_->bind_target(d_->state.depth_addr);
    VkClearAttachment at[2]{};
    uint32_t n = 0;
    if (desc.color && desc.alpha) {
        at[n].aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        rgba(desc.rgba, at[n++].clearValue.color.float32);
    }
    if (desc.depth || desc.alpha) {
        at[n].aspectMask = (desc.depth ? VK_IMAGE_ASPECT_DEPTH_BIT : 0u) | (desc.alpha ? VK_IMAGE_ASPECT_STENCIL_BIT : 0u);
        at[n++].clearValue.depthStencil = {std::clamp(desc.depth_value, 0.0f, 1.0f), desc.rgba >> 24};
    }
    if (n != 0) {
        Impl::Step step;
        step.area = area;
        step.count = n;
        std::copy_n(at, 2, step.clear);
        d_->now.steps.push_back(step);
    }
    if (desc.color == desc.alpha) return;
    // Only some channels: a rectangle over the scissor.
    const ge::GeState saved = d_->state;
    d_->state.clear_mode = true;
    d_->state.color_write_mask = desc.color ? 7 : 8;
    d_->state.depth_write_enable = d_->state.depth_test_enable = d_->state.blend_enable = d_->state.texture_enable = false;
    d_->state.stencil_test_enable = d_->state.cull_enable = false;
    d_->stale_state = true;
    ge::GeVertex corner[2]{};
    for (ge::GeVertex& v : corner) {
        v.through = true;
        v.rgba = desc.rgba;
    }
    corner[1].x16 = static_cast<int32_t>(kWidth) * 16;
    corner[1].y16 = static_cast<int32_t>(kHeight) * 16;
    d_->draw_ready(ge::Primitive::Sprites, corner, 2);
    d_->flush_batch();
    d_->state = saved;
    d_->stale_state = true;
}

void GpuGe::copy(const ge::CopyDesc& c) {
    const auto it = d_->textures.find(c.src);
    if (it == d_->textures.end()) return;
    d_->flush_batch();
    const ge::GeState saved = d_->state;
    d_->state = {};
    d_->state.fb_addr = saved.fb_addr;
    d_->state.fb_format = saved.fb_format;
    d_->state.depth_addr = saved.depth_addr;
    d_->state.scissor_x1 = static_cast<int32_t>(kWidth);
    d_->state.texture_enable = true;
    d_->state.texture = c.src;
    d_->state.tex_func = 3;
    d_->state.alpha_test_mask = 0xFF;
    d_->stale_state = true;
    ge::GeVertex corner[2]{};
    const float w = static_cast<float>(it->second.chain.width), h = static_cast<float>(it->second.chain.height);
    for (int i = 0; i < 2; ++i) {
        const uint32_t dx = i == 0 ? 0 : c.width, dy = i == 0 ? 0 : c.height;
        corner[i].through = true;
        corner[i].x16 = (c.dst_x + static_cast<int32_t>(dx)) * 16;
        corner[i].y16 = (c.dst_y + static_cast<int32_t>(dy)) * 16;
        corner[i].s_raw = static_cast<float>(c.src_x + dx) / w;
        corner[i].t_raw = static_cast<float>(c.src_y + (c.flip_y ? c.height - dy : dy)) / h;
    }
    d_->draw_ready(ge::Primitive::Sprites, corner, 2);
    d_->flush_batch();
    d_->state = saved;
    d_->stale_state = true;
}

void GpuGe::set_scene_only(bool on) { d_->scene_only = on; }

void GpuGe::draw_layers(std::span<const Layer> layers) {
    auto& kept = d_->host_pictures;
    for (size_t i = layers.size(); i < kept.size(); ++i)
        if (kept[i].texture != ge::kNoTexture) release_texture(kept[i].texture);
    kept.resize(layers.size());
    d_->flush_batch();
    if (layers.empty() || d_->now.scene_end == 0) return;
    const ge::GeState saved = d_->state;
    for (size_t i = 0; i < layers.size(); ++i) {
        const Layer& l = layers[i];
        if (kept[i].version != l.version) {
            if (kept[i].texture != ge::kNoTexture) release_texture(kept[i].texture);
            const ge::TextureLevel level{reinterpret_cast<const uint8_t*>(l.rgba), l.across, l.down};
            kept[i] = {l.version, upload_texture({.levels = &level, .level_count = 1})};
        }
        if (kept[i].texture == ge::kNoTexture) continue;  // too large for the upload buffer
        d_->state = {};
        d_->state.fb_addr = saved.fb_addr;
        d_->state.fb_format = saved.fb_format;
        d_->state.depth_addr = saved.depth_addr;
        d_->state.scissor_x1 = 480;
        d_->state.scissor_y1 = static_cast<int32_t>(kHeight);
        d_->state.texture_enable = true;
        d_->state.texture = kept[i].texture;
        d_->state.tex_use_alpha = true;
        d_->state.tex_func = 0;
        d_->state.tex_filter_word = 0x101;  // smooth
        d_->state.tex_wrap_u = d_->state.tex_wrap_v = 1;
        d_->state.alpha_test_mask = 0xFF;
        d_->state.color_write_mask = 7;
        d_->state.blend_enable = true;
        d_->state.blend_src = 2;
        d_->state.blend_dst = 3;
        d_->stale_state = true;
        ge::GeVertex corner[2]{};
        for (int k = 0; k < 2; ++k) {
            corner[k].through = true;
            corner[k].x16 = static_cast<int32_t>((l.x + (k == 0 ? 0.0f : l.width)) * 16.0f);
            corner[k].y16 = static_cast<int32_t>((l.y + (k == 0 ? 0.0f : l.height)) * 16.0f);
            corner[k].s_raw = corner[k].t_raw = static_cast<float>(k);
        }
        d_->host_draws = true;
        d_->draw_ready(ge::Primitive::Sprites, corner, 2);
        d_->flush_batch();
        d_->host_draws = false;
    }
    d_->state = saved;
    d_->stale_state = true;
}

void GpuGe::present(uint32_t disp_addr, uint32_t, ge::PixelFormat format) { d_->present(disp_addr, format); }

std::vector<uint32_t> GpuGe::read_framebuffer(uint32_t fb_addr, ge::PixelFormat format, uint32_t& width, uint32_t& height) {
    width = 480 * d_->scale;
    height = 272 * d_->scale;
    return d_->read(fb_addr, format, d_->scale);
}

std::vector<uint32_t> GpuGe::read_between(float t, Between& info) {
    (void)d_->can_draw_between();
    const Motion& m = d_->motion;
    info = {d_->newer.whole, m.cut, static_cast<uint32_t>(m.from.size()), m.matched, m.angle, std::sqrt(m.move[0] * m.move[0] + m.move[1] * m.move[1] + m.move[2] * m.move[2])};
    return d_->read_between(t);
}
std::vector<uint32_t> GpuGe::photo(const Photo& photo, uint32_t& width, uint32_t& height, PhotoFault& fault) {
    const uint32_t k = std::clamp(photo.scale, 1u, 32u);
    width = 480 * k;
    height = 272 * k;
    return d_->photo(photo, fault);
}
uint32_t GpuGe::last_target() const { return d_->newer.target; }
WindowSize GpuGe::swapchain_extent() const {
    const std::scoped_lock lock(d_->gpu);
    return {d_->extent.width, d_->extent.height};
}
std::vector<std::string> graphics_cards() {
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO) || !SDL_Vulkan_LoadLibrary(nullptr))
        throw std::runtime_error(std::string("Vulkan: ") + SDL_GetError());
    const auto get = reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr());
    const VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO, nullptr, "GT Beyond", 0, nullptr, 0, VK_API_VERSION_1_1};
    VkInstanceCreateInfo ii{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ii.pApplicationInfo = &app;
    VkInstance instance = VK_NULL_HANDLE;
    check(reinterpret_cast<PFN_vkCreateInstance>(get(nullptr, "vkCreateInstance"))(&ii, nullptr, &instance), "vkCreateInstance");
    const auto list = reinterpret_cast<PFN_vkEnumeratePhysicalDevices>(get(instance, "vkEnumeratePhysicalDevices"));
    const auto properties = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(get(instance, "vkGetPhysicalDeviceProperties"));
    const auto features = reinterpret_cast<PFN_vkGetPhysicalDeviceFeatures>(get(instance, "vkGetPhysicalDeviceFeatures"));
    uint32_t count = 0;
    list(instance, &count, nullptr);
    std::vector<VkPhysicalDevice> devices(count);
    list(instance, &count, devices.data());
    std::vector<std::string> names;
    for (VkPhysicalDevice pd : devices) {
        VkPhysicalDeviceProperties p;
        properties(pd, &p);
        VkPhysicalDeviceFeatures f;
        features(pd, &f);
        // Two of a kind cannot be told apart by name.
        if (can_draw(p, f) && std::find(names.begin(), names.end(), p.deviceName) == names.end()) names.emplace_back(p.deviceName);
    }
    return names;  // the instance ends with the process, see ~Impl
}

const char* GpuGe::device_name() const { return d_->properties.deviceName; }
std::string GpuGe::driver_name() const {
    VkPhysicalDeviceDriverProperties driver{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES};
    VkPhysicalDeviceProperties2 properties{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, &driver};
    d_->GetPhysicalDeviceProperties2(d_->physical, &properties);
    if (driver.driverName[0] == '\0') return "version " + std::to_string(d_->properties.driverVersion);
    return std::string(driver.driverName) + " " + driver.driverInfo;
}

void GpuGe::start_timing() {
    const Impl::GameLock lock(*d_);
    if (d_->stamp_bits != 0 && d_->queries == VK_NULL_HANDLE) {
        VkQueryPoolCreateInfo i{VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
        i.queryType = VK_QUERY_TYPE_TIMESTAMP;
        i.queryCount = kFrames * 2;
        check(d_->CreateQueryPool(d_->device, &i, nullptr, &d_->queries), "vkCreateQueryPool");
    }
    d_->timing = true;
    d_->stamped = {};
    d_->presented = 0;
    d_->card_ms.clear();
    d_->waited_ms = 0;
    d_->stamp_first();
}

double GpuGe::take_waited_ms() { return std::exchange(d_->waited_ms, 0.0); }

std::vector<float> GpuGe::stop_timing() {
    const Impl::GameLock lock(*d_);
    d_->timing = false;
    d_->stamped[d_->current] = 0;  // still recording
    d_->DeviceWaitIdle(d_->device);
    for (uint32_t slot = 0; slot < kFrames; ++slot) d_->read_stamps(slot);
    return std::move(d_->card_ms);
}
GpuGeStats GpuGe::stats() const { return d_->counted; }
std::pair<uint32_t, uint32_t> GpuGe::pictures() const {
    const std::scoped_lock lock(d_->gpu);
    return {d_->pictures, d_->pictures_between};
}

} // namespace gt::platform
