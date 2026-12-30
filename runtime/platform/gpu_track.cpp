#include "platform/gpu_track.hpp"

#include "platform_shaders.hpp"

#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <map>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <utility>

namespace gt::platform {
namespace {

#define GT_TRACK_VK(X) \
    X(AllocateDescriptorSets) X(AllocateMemory) X(BindBufferMemory) X(BindImageMemory) X(CmdBeginRenderPass) X(CmdBindDescriptorSets) \
    X(CmdBindIndexBuffer) X(CmdBindPipeline) X(CmdBindVertexBuffers) X(CmdClearDepthStencilImage) X(CmdCopyBuffer) X(CmdCopyBufferToImage) \
    X(CmdDraw) X(CmdDrawIndexed) X(CmdEndRenderPass) X(CmdPipelineBarrier) X(CmdPushConstants) X(CmdSetScissor) X(CmdSetViewport) X(CreateBuffer) \
    X(CreateDescriptorPool) X(CreateDescriptorSetLayout) X(CreateFramebuffer) X(CreateGraphicsPipelines) X(CreateImage) X(CreateImageView) \
    X(CreatePipelineLayout) X(CreateRenderPass) X(CreateSampler) X(CreateShaderModule) X(DestroyBuffer) X(DestroyDescriptorPool) \
    X(DestroyFramebuffer) X(DestroyImage) X(DestroyImageView) X(FreeMemory) X(GetBufferMemoryRequirements) \
    X(GetImageMemoryRequirements) X(MapMemory) X(UpdateDescriptorSets)

constexpr VkDeviceSize kPiece = 16u << 20;     // read at once, and copied to the card in one frame
constexpr uint32_t kPieces = 4, kMostCars = 16;
constexpr uint32_t kSmallSide = 256;           // the sizes of a picture that are there from the beginning
constexpr uint32_t kLampsAtOnce = 24;          // whose shadow pictures are drawn in one frame
constexpr VkDeviceSize kBlock = 256u << 20;    // pictures share memory in blocks of this size

struct OutOfMemory : std::runtime_error {
    OutOfMemory() : std::runtime_error("the graphics card has too little memory for this track") {}
};
void check(VkResult r, const char* what) {
    if (r == VK_ERROR_OUT_OF_DEVICE_MEMORY) throw OutOfMemory();
    if (r != VK_SUCCESS) throw std::runtime_error(std::string("Vulkan: ") + what + " failed (" + std::to_string(r) + ")");
}

// As shaders/gpu_track.glsl has them.
struct Placed {
    float rows[3][4], tint[4];
};
struct Material {
    float tint[4], metal, bump, glow, specular;
    uint32_t flags, unused[3];
};
struct FrameData {
    float sun_shadow[3][16], sun_texel[4], sun[4], sun_colour[4], around[9][4], grid[4];
    uint32_t size[4];
    float sky[4];
    struct {
        float rows[3][4], lights[4];
    } cars[kMostCars];
};
static_assert(sizeof(Placed) == 64 && sizeof(Material) == 48 && sizeof(TrackLamp) == 112);

struct Buffer {
    VkBuffer handle = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    uint8_t* data = nullptr;
    VkDeviceSize size = 0;
};
struct Picture {
    VkImage image = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE, small = VK_NULL_HANDLE;  // all sizes; those that are there from the beginning
    uint32_t width = 0, height = 0, sizes = 0, first_small = 0;
};

// What a pipeline is made for.
struct PipelineKey {
    enum Kind : uint8_t { kDepth, kColour, kSky, kShadow, kHalo } kind = kColour;
    bool cut = false, two_sided = false, front_ccw = true, full = true, sun = true, lamps = false;
    uint8_t depth_func = VK_COMPARE_OP_LESS_OR_EQUAL;
    auto operator<=>(const PipelineKey&) const = default;
};

} // namespace

struct GpuTracks::Impl {
#define X(N) PFN_vk##N N = nullptr;
    GT_TRACK_VK(X)
#undef X
    TrackCard card;
    std::atomic<uint64_t> bytes{0};
    std::atomic<TrackDetail> detail{TrackDetail::Full};
    uint64_t frame = 0;

    // For all tracks: made with the first one.
    std::once_flag made;
    VkRenderPass shadow_pass = VK_NULL_HANDLE;
    VkDescriptorSetLayout track_layout = VK_NULL_HANDLE, material_layout = VK_NULL_HANDLE;
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkSampler picture_sampler = VK_NULL_HANDLE, sky_sampler = VK_NULL_HANDLE, shadow_sampler = VK_NULL_HANDLE;
    VkShaderModule vert = VK_NULL_HANDLE, frag = VK_NULL_HANDLE, shadow_vert = VK_NULL_HANDLE, shadow_frag = VK_NULL_HANDLE, sky_vert = VK_NULL_HANDLE, sky_frag = VK_NULL_HANDLE,
                   halo_vert = VK_NULL_HANDLE, halo_frag = VK_NULL_HANDLE;
    std::mutex pipelines_lock;
    std::map<PipelineKey, VkPipeline> pipelines;

    // One step of putting the track on the card, recorded into a frame's command buffer.
    struct Copy {
        VkBuffer buffer = VK_NULL_HANDLE;  // else a picture's size
        VkImage image = VK_NULL_HANDLE;
        VkDeviceSize from = 0, to = 0, bytes = 0;
        uint32_t level = 0, row = 0, width = 0, rows = 0;  // in pixels
    };
    struct Done {  // what is there once the copies before it are
        enum Kind : uint8_t { kSmallPicture, kWholePicture, kModels, kAll } kind;
        uint32_t picture = 0;
    };
    struct Piece {
        Buffer buffer;
        VkDeviceSize used = 0;
        std::vector<Copy> copies;
        std::vector<Done> done;
        uint64_t copied = 0;  // the frame that copies it; 0: none yet
    };

    struct Loaded {
        Impl& impl;
        std::shared_ptr<const TrackModel> model;
        uint64_t left = 0;  // the frame it was taken away in
        VkDeviceSize own = 0;

        Buffer vertices, indices, fixed;  // fixed: materials, lamps, squares, placed
        VkDeviceSize fixed_at[4] = {}, fixed_bytes[4] = {};
        std::vector<Buffer> seen, frames;  // of each slot
        std::vector<uint32_t> seen_used;
        uint32_t seen_most = 0;
        std::vector<VkDeviceMemory> blocks;
        std::vector<Picture> pictures;
        std::vector<uint8_t> cuts;
        Picture sky, mirrored, white, flat;
        VkImage sun_image = VK_NULL_HANDLE, lamp_image = VK_NULL_HANDLE;
        VkImageView sun_view = VK_NULL_HANDLE, sun_layers[3] = {}, lamp_view = VK_NULL_HANDLE;
        VkFramebuffer sun_targets[3] = {}, lamp_target = VK_NULL_HANDLE;
        uint32_t lamp_side = 0, lamp_across = 1;  // of the picture of all lamps; lamps side by side in it
        VkDescriptorPool pool = VK_NULL_HANDLE;
        std::vector<VkDescriptorSet> track_sets;     // of each slot
        std::vector<VkDescriptorSet> material_sets;  // two of each material: with the small sizes, with all
        std::vector<bool> whole;                     // of each picture

        // Written by the thread that records frames only.
        std::array<SunView, SunView::kViews> suns;
        FrameData now{};
        uint32_t lamps_drawn = 0, cars = 0;
        bool models_there = false, all_there = false;
        std::vector<uint32_t> seen_now;  // scratch
        std::vector<TrackDraw> draws_now;

        // Between the loader's thread and that one.
        mutable std::mutex lock;
        std::condition_variable_any room;
        std::deque<Piece*> full;
        std::vector<std::unique_ptr<Piece>> pieces;
        std::atomic<bool> made{false};  // its objects are: until then all of them are the loader's alone
        TrackState state = TrackState::Loading;
        std::string why;
        std::jthread loader;

        Loaded(Impl& i, std::shared_ptr<const TrackModel> m) : impl(i), model(std::move(m)) {}
        ~Loaded() {
            loader = {};
            impl.destroy(*this);
        }
    };
    std::shared_ptr<Loaded> current;
    std::vector<std::shared_ptr<Loaded>> old;

    // ---- memory and objects ------------------------------------------------------------------------------
    uint32_t memory_type(uint32_t allowed, VkMemoryPropertyFlags wanted) const {
        for (uint32_t i = 0; i < card.memory.memoryTypeCount; ++i)
            if ((allowed >> i & 1u) != 0 && (card.memory.memoryTypes[i].propertyFlags & wanted) == wanted) return i;
        throw std::runtime_error("Vulkan: no suitable memory type");
    }
    // A card shares its memory with the screen and other programs: at most this much is ours, and less when it says no.
    static constexpr double kShare = 0.6;
    uint64_t card_memory() const {
        uint64_t most = 0;
        for (uint32_t i = 0; i < card.memory.memoryHeapCount; ++i)
            if ((card.memory.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) != 0) most = std::max<uint64_t>(most, card.memory.memoryHeaps[i].size);
        return most;
    }
    VkDeviceMemory allocate(Loaded& t, VkDeviceSize size, uint32_t type) {
        VkMemoryAllocateInfo a{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        a.allocationSize = size;
        a.memoryTypeIndex = type;
        VkDeviceMemory m;
        check(AllocateMemory(card.device, &a, nullptr, &m), "vkAllocateMemory");
        t.own += size;
        bytes += size;
        return m;
    }
    Buffer make_buffer(Loaded& t, VkDeviceSize size, VkBufferUsageFlags usage, bool mapped) {
        Buffer b;
        b.size = std::max<VkDeviceSize>(size, 16);
        VkBufferCreateInfo i{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        i.size = b.size;
        i.usage = usage;
        check(CreateBuffer(card.device, &i, nullptr, &b.handle), "vkCreateBuffer");
        try {
            VkMemoryRequirements need;
            GetBufferMemoryRequirements(card.device, b.handle, &need);
            b.memory = allocate(t, need.size, memory_type(need.memoryTypeBits, mapped ? VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
                                                                                      : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT));
            b.size = need.size;  // as it counts
            check(BindBufferMemory(card.device, b.handle, b.memory, 0), "vkBindBufferMemory");
            void* p = nullptr;
            if (mapped) check(MapMemory(card.device, b.memory, 0, VK_WHOLE_SIZE, 0, &p), "vkMapMemory");
            b.data = static_cast<uint8_t*>(p);
        } catch (...) {
            destroy(t, b);
            throw;
        }
        return b;
    }
    void destroy(Loaded& t, Buffer& b) {
        if (b.handle != VK_NULL_HANDLE) DestroyBuffer(card.device, b.handle, nullptr);
        if (b.memory != VK_NULL_HANDLE) {
            FreeMemory(card.device, b.memory, nullptr);
            t.own -= b.size;
            bytes -= b.size;
        }
        b = {};
    }
    VkImage make_image(uint32_t width, uint32_t height, uint32_t sizes, uint32_t layers, VkFormat format, VkImageUsageFlags usage) {
        VkImageCreateInfo i{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        i.imageType = VK_IMAGE_TYPE_2D;
        i.format = format;
        i.extent = {width, height, 1};
        i.mipLevels = sizes;
        i.arrayLayers = layers;
        i.samples = VK_SAMPLE_COUNT_1_BIT;
        i.usage = usage;
        VkImage image;
        check(CreateImage(card.device, &i, nullptr, &image), "vkCreateImage");
        return image;
    }
    VkImageView make_view(VkImage image, VkFormat format, VkImageViewType type, VkImageAspectFlags aspect, uint32_t size, uint32_t sizes, uint32_t layer, uint32_t layers) {
        VkImageViewCreateInfo v{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        v.image = image;
        v.viewType = type;
        v.format = format;
        v.subresourceRange = {aspect, size, sizes, layer, layers};
        VkImageView view;
        check(CreateImageView(card.device, &v, nullptr, &view), "vkCreateImageView");
        return view;
    }
    // Gives all of them their memory, in blocks.
    void bind_images(Loaded& t, std::span<const VkImage> images) {
        struct Need {
            VkImage image;
            VkMemoryRequirements is;
        };
        std::vector<Need> needs;
        for (const VkImage image : images) GetImageMemoryRequirements(card.device, image, &needs.emplace_back(Need{image, {}}).is);
        for (size_t from = 0; from < needs.size();) {
            uint32_t types = ~0u;
            VkDeviceSize size = 0;
            size_t to = from;
            std::vector<VkDeviceSize> at;
            for (; to < needs.size(); ++to) {
                const VkMemoryRequirements& n = needs[to].is;
                const VkDeviceSize begin = (size + n.alignment - 1) / n.alignment * n.alignment;
                if (to != from && (begin + n.size > kBlock || (types & n.memoryTypeBits) == 0)) break;
                at.push_back(begin);
                size = begin + n.size;
                types &= n.memoryTypeBits;
            }
            const VkDeviceMemory block = t.blocks.emplace_back(allocate(t, size, memory_type(types, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)));
            for (size_t i = from; i < to; ++i) check(BindImageMemory(card.device, needs[i].image, block, at[i - from]), "vkBindImageMemory");
            from = to;
        }
    }
    void destroy(Picture& p) {
        if (p.small != VK_NULL_HANDLE && p.small != p.view) DestroyImageView(card.device, p.small, nullptr);
        if (p.view != VK_NULL_HANDLE) DestroyImageView(card.device, p.view, nullptr);
        if (p.image != VK_NULL_HANDLE) DestroyImage(card.device, p.image, nullptr);
        p = {};
    }
    void destroy(Loaded& t) {
        for (Buffer* b : {&t.vertices, &t.indices, &t.fixed}) destroy(t, *b);
        for (auto* list : {&t.seen, &t.frames})
            for (Buffer& b : *list) destroy(t, b);
        for (auto& piece : t.pieces) destroy(t, piece->buffer);
        for (const VkFramebuffer f : {t.sun_targets[0], t.sun_targets[1], t.sun_targets[2], t.lamp_target})
            if (f != VK_NULL_HANDLE) DestroyFramebuffer(card.device, f, nullptr);
        for (const VkImageView v : {t.sun_view, t.sun_layers[0], t.sun_layers[1], t.sun_layers[2], t.lamp_view})
            if (v != VK_NULL_HANDLE) DestroyImageView(card.device, v, nullptr);
        for (const VkImage i : {t.sun_image, t.lamp_image})
            if (i != VK_NULL_HANDLE) DestroyImage(card.device, i, nullptr);
        for (Picture& p : t.pictures) destroy(p);
        for (Picture* p : {&t.sky, &t.mirrored, &t.white, &t.flat}) destroy(*p);
        if (t.pool != VK_NULL_HANDLE) DestroyDescriptorPool(card.device, t.pool, nullptr);
        for (const VkDeviceMemory m : t.blocks) FreeMemory(card.device, m, nullptr);
        bytes -= t.own;
        t.own = 0;
    }

    VkDescriptorSetLayout set_layout(std::initializer_list<VkDescriptorType> types, VkShaderStageFlags stages) {
        std::vector<VkDescriptorSetLayoutBinding> b;
        for (const VkDescriptorType t : types) b.push_back({static_cast<uint32_t>(b.size()), t, 1, stages, nullptr});
        VkDescriptorSetLayoutCreateInfo i{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        i.bindingCount = static_cast<uint32_t>(b.size());
        i.pBindings = b.data();
        VkDescriptorSetLayout l;
        check(CreateDescriptorSetLayout(card.device, &i, nullptr, &l), "vkCreateDescriptorSetLayout");
        return l;
    }
    template <size_t N>
    VkShaderModule shader(const uint32_t (&code)[N]) {
        VkShaderModuleCreateInfo i{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        i.codeSize = sizeof code;
        i.pCode = code;
        VkShaderModule m;
        check(CreateShaderModule(card.device, &i, nullptr, &m), "vkCreateShaderModule");
        return m;
    }
    void make_common() {
        VkAttachmentDescription at{};
        at.format = VK_FORMAT_D16_UNORM;
        at.samples = VK_SAMPLE_COUNT_1_BIT;
        at.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;  // of the lamps' picture only some squares are drawn
        at.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        at.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE, at.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        at.initialLayout = at.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        const VkAttachmentReference depth{0, at.finalLayout};
        VkSubpassDescription sub{};
        sub.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        sub.pDepthStencilAttachment = &depth;
        VkRenderPassCreateInfo ri{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
        ri.attachmentCount = 1, ri.pAttachments = &at, ri.subpassCount = 1, ri.pSubpasses = &sub;
        check(CreateRenderPass(card.device, &ri, nullptr, &shadow_pass), "vkCreateRenderPass");

        const VkShaderStageFlags both = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        const VkDescriptorType buffer = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, picture = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        track_layout = set_layout({buffer, buffer, buffer, buffer, buffer, buffer, picture, picture, picture, picture}, both);
        material_layout = set_layout({picture, picture, picture, picture}, VK_SHADER_STAGE_FRAGMENT_BIT);
        const VkDescriptorSetLayout sets[3] = {card.frame_layout, track_layout, material_layout};
        const VkPushConstantRange push{both, 0, 24};
        VkPipelineLayoutCreateInfo li{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        li.setLayoutCount = 3, li.pSetLayouts = sets, li.pushConstantRangeCount = 1, li.pPushConstantRanges = &push;
        check(CreatePipelineLayout(card.device, &li, nullptr, &layout), "vkCreatePipelineLayout");

        VkSamplerCreateInfo si{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        si.magFilter = si.minFilter = VK_FILTER_LINEAR;
        si.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        si.maxLod = VK_LOD_CLAMP_NONE;
        si.anisotropyEnable = card.anisotropy;
        si.maxAnisotropy = card.anisotropy ? std::min(card.limits.maxSamplerAnisotropy, 8.0f) : 1.0f;
        check(CreateSampler(card.device, &si, nullptr, &picture_sampler), "vkCreateSampler");
        si.anisotropyEnable = VK_FALSE;
        si.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        check(CreateSampler(card.device, &si, nullptr, &sky_sampler), "vkCreateSampler");
        si.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        si.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        si.compareEnable = VK_TRUE;
        si.compareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
        check(CreateSampler(card.device, &si, nullptr, &shadow_sampler), "vkCreateSampler");

        vert = shader(kGpuTrackVertexSpirv), frag = shader(kGpuTrackFragmentSpirv);
        shadow_vert = shader(kGpuTrackShadowVertexSpirv), shadow_frag = shader(kGpuTrackShadowFragmentSpirv);
        sky_vert = shader(kGpuTrackSkyVertexSpirv), sky_frag = shader(kGpuTrackSkyFragmentSpirv);
        halo_vert = shader(kGpuTrackHaloVertexSpirv), halo_frag = shader(kGpuTrackHaloFragmentSpirv);
    }

    VkPipeline pipeline(const PipelineKey& k) {
        {
            const std::scoped_lock l(pipelines_lock);
            if (const auto it = pipelines.find(k); it != pipelines.end()) return it->second;
        }
        const VkPipeline p = make_pipeline(k);
        const std::scoped_lock l(pipelines_lock);
        return pipelines.try_emplace(k, p).first->second;
    }
    VkPipeline make_pipeline(const PipelineKey& k) {
        const bool shadow = k.kind == PipelineKey::kShadow, halo = k.kind == PipelineKey::kHalo, sky = k.kind == PipelineKey::kSky || halo, depth = k.kind == PipelineKey::kDepth;
        VkPipelineShaderStageCreateInfo stages[2]{};
        for (auto& s : stages) s.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, s.pName = "main";
        stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT, stages[0].module = shadow ? shadow_vert : halo ? halo_vert : sky ? sky_vert : vert;
        stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT, stages[1].module = shadow ? shadow_frag : halo ? halo_frag : sky ? sky_frag : frag;
        const uint32_t what[4] = {depth, k.full, k.sun, k.lamps};
        VkSpecializationMapEntry entries[4];
        for (uint32_t i = 0; i < 4; ++i) entries[i] = {i, i * 4, 4};
        const VkSpecializationInfo special{4, entries, sizeof what, what};
        if (!shadow && !sky) stages[1].pSpecializationInfo = &special;
        using gt::track::Vertex;
        const VkVertexInputBindingDescription binding{0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX};
        const VkVertexInputAttributeDescription attributes[5] = {{0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, position)},
                                                                 {1, 0, VK_FORMAT_R16G16B16A16_SNORM, offsetof(Vertex, normal)},
                                                                 {2, 0, VK_FORMAT_R8G8B8A8_SNORM, offsetof(Vertex, tangent)},
                                                                 {3, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, uv)},
                                                                 {4, 0, VK_FORMAT_R8G8B8A8_UNORM, offsetof(Vertex, colour)}};
        VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        if (!sky) vi.vertexBindingDescriptionCount = 1, vi.pVertexBindingDescriptions = &binding, vi.vertexAttributeDescriptionCount = 5, vi.pVertexAttributeDescriptions = attributes;
        VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkPipelineViewportStateCreateInfo vp{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
        vp.viewportCount = vp.scissorCount = 1;
        VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        rs.depthClampEnable = VK_TRUE;
        rs.cullMode = shadow || sky || k.two_sided ? VK_CULL_MODE_NONE : VK_CULL_MODE_BACK_BIT;
        rs.frontFace = k.front_ccw ? VK_FRONT_FACE_COUNTER_CLOCKWISE : VK_FRONT_FACE_CLOCKWISE;
        rs.lineWidth = 1.0f;
        if (shadow) rs.depthBiasEnable = VK_TRUE, rs.depthBiasConstantFactor = 1.5f, rs.depthBiasSlopeFactor = 2.0f;
        VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
        ds.depthTestEnable = VK_TRUE;
        ds.depthWriteEnable = shadow || depth;
        ds.depthCompareOp = shadow ? VK_COMPARE_OP_LESS_OR_EQUAL : k.kind == PipelineKey::kColour ? VK_COMPARE_OP_EQUAL : static_cast<VkCompareOp>(k.depth_func);
        VkPipelineColorBlendAttachmentState at{};
        at.colorWriteMask = depth ? 0 : 7;
        if (halo) at.blendEnable = VK_TRUE, at.srcColorBlendFactor = at.dstColorBlendFactor = VK_BLEND_FACTOR_ONE;
        VkPipelineColorBlendStateCreateInfo cb{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
        cb.attachmentCount = shadow ? 0 : 1, cb.pAttachments = &at;
        static constexpr VkDynamicState dynamic[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
        VkPipelineDynamicStateCreateInfo dy{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
        dy.dynamicStateCount = 2, dy.pDynamicStates = dynamic;
        VkGraphicsPipelineCreateInfo gi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        gi.stageCount = (shadow || depth) && !k.cut ? 1 : 2, gi.pStages = stages, gi.pVertexInputState = &vi, gi.pInputAssemblyState = &ia;
        gi.pViewportState = &vp, gi.pRasterizationState = &rs, gi.pMultisampleState = &ms, gi.pDepthStencilState = &ds, gi.pColorBlendState = &cb;
        gi.pDynamicState = &dy, gi.layout = layout, gi.renderPass = shadow ? shadow_pass : card.pass;
        VkPipeline p = VK_NULL_HANDLE;
        check(CreateGraphicsPipelines(card.device, VK_NULL_HANDLE, 1, &gi, nullptr, &p), "vkCreateGraphicsPipelines");
        return p;
    }
    // One takes many milliseconds to make on some drivers, a visible stall: those a race needs are made while it loads.
    void warm_up(const Loaded& t, const std::stop_token& stop) {
        for (const bool cut : {false, true}) (void)pipeline({.kind = PipelineKey::kShadow, .cut = cut});
        (void)pipeline({.kind = PipelineKey::kSky});
        if (t.model->lamps_on) (void)pipeline({.kind = PipelineKey::kHalo});
        for (const bool front_ccw : {true, false})  // the other way in a mirror
            for (const bool cut : {false, true})
                for (const bool two_sided : {false, true}) {
                    if (stop.stop_requested()) return;
                    (void)pipeline(depth_key(cut, two_sided, front_ccw, VK_COMPARE_OP_LESS_OR_EQUAL));
                    (void)pipeline(colour_key(t, two_sided, front_ccw));
                }
    }
    static PipelineKey depth_key(bool cut, bool two_sided, bool front_ccw, uint32_t func) {
        return {.kind = PipelineKey::kDepth, .cut = cut, .two_sided = two_sided, .front_ccw = front_ccw, .depth_func = static_cast<uint8_t>(func)};
    }
    PipelineKey colour_key(const Loaded& t, bool two_sided, bool front_ccw) const {
        return {.kind = PipelineKey::kColour, .two_sided = two_sided, .front_ccw = front_ccw, .full = detail == TrackDetail::Full, .sun = has_sun(t), .lamps = !t.model->lamps.empty() || t.model->lamps_on};
    }
    static bool has_sun(const Loaded& t) {
        const auto& c = t.model->light.sun_colour;
        return std::max({c[0], c[1], c[2]}) > 0.002f;
    }

    // ---- loading: the thread of a track --------------------------------------------------------------------
    struct Stopped {};
    // Hands out room in the pieces, and gives a full one to the frames.
    struct Writer {
        Impl& impl;
        Loaded& t;
        const std::stop_token& stop;
        Piece* piece = nullptr;

        uint8_t* place(VkDeviceSize bytes) {
            if (piece != nullptr && piece->used + bytes > kPiece) send();
            if (piece == nullptr) {
                std::unique_lock l(t.lock);
                const auto free = [&] { return std::ranges::find_if(t.pieces, [&](const auto& p) { return p->copied == 0 && std::ranges::find(t.full, p.get()) == t.full.end(); }); };
                if (!t.room.wait(l, stop, [&] { return free() != t.pieces.end(); })) throw Stopped{};
                piece = free()->get();
                piece->used = 0;
                piece->copies.clear();
                piece->done.clear();
            }
            return piece->buffer.data + piece->used;
        }
        VkDeviceSize take(VkDeviceSize bytes) { return std::exchange(piece->used, (piece->used + bytes + 63) & ~VkDeviceSize{63}); }
        VkDeviceSize left() const { return piece == nullptr ? kPiece : kPiece - std::min(piece->used, kPiece); }
        void done(Done::Kind kind, uint32_t picture = 0) {
            (void)place(0);
            piece->done.push_back({kind, picture});
        }
        void send() {
            if (piece == nullptr) return;
            const std::scoped_lock l(t.lock);
            t.full.push_back(std::exchange(piece, nullptr));
        }
        void read(gt::track::Section section, uint64_t offset, std::span<uint8_t> to) const {
            if (!t.model->file->read(section, offset, to)) throw std::runtime_error("the track's file cannot be read");
        }

        // A range of a section to a buffer. `look` sees each part before it goes.
        template <class Look>
        void buffer(VkBuffer to, VkDeviceSize at, gt::track::Section section, uint64_t offset, uint64_t bytes, const Look& look) {
            while (bytes != 0) {
                if (stop.stop_requested()) throw Stopped{};
                (void)place(std::min<VkDeviceSize>(bytes, 4096));
                const VkDeviceSize n = std::min<VkDeviceSize>(bytes, left() & ~VkDeviceSize{63});
                const std::span<uint8_t> room(place(n), n);
                look(section, offset, room);
                piece->copies.push_back({.buffer = to, .from = take(n), .to = at, .bytes = n});
                at += n, offset += n, bytes -= n;
            }
        }
        // Sizes [first, last) of a picture, whose `line` bytes hold `high` rows of pixels.
        template <class Read>
        void picture(const Picture& p, uint32_t first, uint32_t last, uint32_t high, uint32_t bytes_across, const Read& read_rows) {
            for (uint32_t k = first; k < last; ++k) {
                const uint32_t w = std::max(p.width >> k, 1u), h = std::max(p.height >> k, 1u);
                const VkDeviceSize line = VkDeviceSize{(w + high - 1) / high} * bytes_across;
                for (uint32_t row = 0, lines = (h + high - 1) / high; row < lines;) {
                    if (stop.stop_requested()) throw Stopped{};
                    (void)place(line);
                    const auto n = static_cast<uint32_t>(std::min<VkDeviceSize>(lines - row, std::max<VkDeviceSize>(left() / line, 1)));
                    read_rows(k, row, std::span<uint8_t>(place(line * n), line * n));
                    piece->copies.push_back({.image = p.image, .from = take(line * n), .level = k, .row = row * high, .width = w, .rows = std::min(n * high, h - row * high)});
                    row += n;
                }
            }
        }
    };

    void load(const std::stop_token& stop, Loaded& t) try {
        std::call_once(made, [this] { make_common(); });
        double share = kShare;
        for (;;) {
            try {
                make_objects(t, static_cast<uint64_t>(static_cast<double>(card_memory()) * share));
                break;
            } catch (const OutOfMemory&) {
                if ((share *= 0.7) < 0.1) throw;
                empty(t);
            }
        }
        make_sets(t);
        t.made.store(true, std::memory_order_release);
        warm_up(t, stop);
        const TrackModel& m = *t.model;
        const gt::track::Table& table = m.file->table();
        using gt::track::Section;
        Writer w{*this, t, stop};

        const auto fixed = [&](size_t which, const void* data) {
            const auto* from = static_cast<const uint8_t*>(data);
            for (VkDeviceSize at = 0; at < t.fixed_bytes[which];) {
                (void)w.place(std::min<VkDeviceSize>(t.fixed_bytes[which] - at, 4096));
                const VkDeviceSize n = std::min(t.fixed_bytes[which] - at, w.left() & ~VkDeviceSize{63});
                std::memcpy(w.place(n), from + at, n);
                w.piece->copies.push_back({.buffer = t.fixed.handle, .from = w.take(n), .to = t.fixed_at[which] + at, .bytes = n});
                at += n;
            }
        };
        std::vector<Material> materials;
        for (const gt::track::Material& x : table.materials) {
            Material& o = materials.emplace_back(Material{{x.tint[0], x.tint[1], x.tint[2], x.roughness}, x.metal, x.normal_picture != gt::track::kNone ? x.bump : 0, x.glow, x.specular, x.flags, {}});
            // Without a picture of what glows there is nothing that does: `white` would make all of it a lamp.
            if (x.glow_picture == gt::track::kNone && !x.glow_by_colour()) o.glow = 0;
        }
        fixed(0, materials.data());
        fixed(1, m.lamps.data());
        fixed(2, m.grid.cells.data());
        std::vector<Placed> placed;
        for (const gt::track::Placed& x : table.placed) {
            Placed& o = placed.emplace_back();
            std::memcpy(o.rows, x.matrix, sizeof o.rows);
            std::copy_n(x.tint, 3, o.tint);
        }
        fixed(3, placed.data());

        const uint32_t dot[2] = {0xffffffffu, 0xffff8080u};  // white; a flat normal
        for (const auto& [p, colour] : {std::pair{&t.white, dot[0]}, {&t.flat, dot[1]}})
            w.picture(*p, 0, 1, 1, 4, [&](uint32_t, uint32_t, std::span<uint8_t> to) { std::memcpy(to.data(), &colour, 4); });
        {
            std::vector<uint32_t> sky(size_t{t.sky.width} * t.sky.height);
            const auto raw = std::span(reinterpret_cast<uint8_t*>(sky.data()), sky.size() * 4);
            for (uint64_t at = 0; at < raw.size(); at += kPiece) {
                if (stop.stop_requested()) throw Stopped{};
                w.read(Section::Skies, m.file->sky(m.time).offset + at, raw.subspan(at, std::min<uint64_t>(kPiece, raw.size() - at)));
            }
            w.picture(t.sky, 0, 1, 1, 4, [&](uint32_t, uint32_t row, std::span<uint8_t> to) { std::memcpy(to.data(), raw.data() + size_t{row} * t.sky.width * 4, to.size()); });
            // What the sun leaves behind of its disc: no brighter than a bright cloud.
            const auto sizes = mirrored_sky(sky, t.sky.width, t.sky.height, 4.0f / std::max(m.exposure * m.light.sky, 1e-6f));
            w.picture(t.mirrored, 0, t.mirrored.sizes, 1, 4, [&](uint32_t k, uint32_t row, std::span<uint8_t> to) {
                std::memcpy(to.data(), sizes[k].data() + size_t{row} * std::max(t.mirrored.width >> k, 1u), to.size());
            });
        }
        const auto blocks = [&](uint32_t n, uint32_t first, uint32_t last) {
            const Picture& p = t.pictures[n];
            const gt::track::Picture& is = table.pictures[n];
            w.picture(p, first, last, 4, 16, [&](uint32_t k, uint32_t row, std::span<uint8_t> to) {
                // In the file the sizes follow each other, those left out first.
                const uint64_t before = picture_bytes(is.width, is.height) - picture_bytes(is.width, is.height, k + t.cuts[n]);
                const uint64_t line = uint64_t{(std::max(p.width >> k, 1u) + 3) / 4} * 16;
                w.read(Section::Blocks, m.file->picture(n).offset + before + row * line, to);
            });
        };
        for (uint32_t n = 0; n < t.pictures.size(); ++n) {
            blocks(n, t.pictures[n].first_small, t.pictures[n].sizes);
            w.done(Done::kSmallPicture, n);
        }
        const auto plain = [&](Section section, uint64_t offset, std::span<uint8_t> to) { w.read(section, offset, to); };
        w.buffer(t.vertices.handle, 0, Section::Vertices, 0, m.vertices * sizeof(gt::track::Vertex), plain);
        // The card reads vertices by these numbers: each is looked at, whatever checked the file before.
        std::vector<uint8_t> scratch;
        size_t mesh = 0;
        uint64_t mesh_end = 0;
        w.buffer(t.indices.handle, 0, Section::Indices, 0, m.indices * 4, [&](Section section, uint64_t offset, std::span<uint8_t> to) {
            scratch.resize(to.size());
            w.read(section, offset, scratch);
            const auto* v = reinterpret_cast<const uint32_t*>(scratch.data());
            for (uint64_t i = 0, at = offset / 4; i < scratch.size() / 4; ++i, ++at) {
                while (at >= mesh_end) mesh_end += table.meshes[mesh++].indices;
                if (v[i] >= table.meshes[mesh - 1].vertices) throw std::runtime_error("the track's file is damaged");
            }
            std::memcpy(to.data(), scratch.data(), to.size());
        });
        w.done(Done::kModels);
        w.send();
        for (uint32_t n = 0; n < t.pictures.size(); ++n) {
            blocks(n, 0, t.pictures[n].first_small);
            w.done(Done::kWholePicture, n);
        }
        w.done(Done::kAll);
        w.send();
    } catch (const Stopped&) {
    } catch (const std::exception& e) {
        const std::scoped_lock l(t.lock);
        t.state = TrackState::Failed;
        t.why = e.what();
    }

    // Everything that takes the card's memory. Throws OutOfMemory when it is more than `most` or more than there is.
    void make_objects(Loaded& t, uint64_t most) {
        const TrackModel& m = *t.model;
        const gt::track::Table& table = m.file->table();
        constexpr VkBufferUsageFlags to = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
        t.vertices = make_buffer(t, m.vertices * sizeof(gt::track::Vertex), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | to, false);
        t.indices = make_buffer(t, m.indices * 4, VK_BUFFER_USAGE_INDEX_BUFFER_BIT | to, false);
        const VkDeviceSize sizes[4] = {table.materials.size() * sizeof(Material), m.lamps.size() * sizeof(TrackLamp), m.grid.cells.size() * 4, table.placed.size() * sizeof(Placed)};
        VkDeviceSize end = 0;
        for (size_t i = 0; i < 4; ++i) {
            t.fixed_at[i] = end;
            t.fixed_bytes[i] = sizes[i];
            const VkDeviceSize step = std::max<VkDeviceSize>(card.limits.minStorageBufferOffsetAlignment, 64);
            end = (end + std::max<VkDeviceSize>(sizes[i], 16) + step - 1) / step * step;
        }
        t.fixed = make_buffer(t, end, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | to, false);
        // The picture, the mirror, the sun's three, and as much again for the lamps' first look.
        t.seen_most = static_cast<uint32_t>(table.placed.size() * 6 + 1024);
        for (uint32_t i = 0; i < card.slots; ++i) {
            t.seen.push_back(make_buffer(t, VkDeviceSize{t.seen_most} * 4, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, true));
            t.frames.push_back(make_buffer(t, sizeof(FrameData), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, true));
        }
        t.seen_used.assign(card.slots, 0);
        for (uint32_t i = 0; i < kPieces; ++i) {
            t.pieces.push_back(std::make_unique<Piece>());
            t.pieces.back()->buffer = make_buffer(t, kPiece, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true);
        }

        constexpr VkImageUsageFlags read = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT, drawn = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | read;
        constexpr VkFormat depth = VK_FORMAT_D16_UNORM, light = VK_FORMAT_E5B9G9R9_UFLOAT_PACK32;
        std::vector<VkImage> images;
        const bool sun = has_sun(t);
        images.push_back(t.sun_image = make_image(sun ? SunView::kSide : 1, sun ? SunView::kSide : 1, 1, 3, depth, drawn));
        const auto lamps = static_cast<uint32_t>(m.lamps.size());
        t.lamp_across = lamps <= 64 ? 8 : lamps <= 256 ? 16 : 32;
        // Without them in "lower" for the whole race, also when the player changes it on the way.
        t.lamp_side = lamps == 0 || detail == TrackDetail::Lower ? 1 : lamps <= 64 || card_memory() < (5ull << 30) ? 4096 : 8192;
        images.push_back(t.lamp_image = make_image(t.lamp_side, t.lamp_side, 1, 1, depth, drawn));
        const gt::track::Time& time = table.times[m.time];
        const auto plain = [&](Picture& p, uint32_t width, uint32_t height, uint32_t count, VkFormat format) {
            p = {make_image(width, height, count, 1, format, read), VK_NULL_HANDLE, VK_NULL_HANDLE, width, height, count, 0};
            images.push_back(p.image);
        };
        const uint32_t step = std::max(time.width / 1024, 1u), across = time.width / step, down = std::max(time.height / step, 1u);
        plain(t.sky, time.width, time.height, 1, light);
        plain(t.mirrored, across, down, picture_sizes(across, down), light);
        plain(t.white, 1, 1, 1, VK_FORMAT_R8G8B8A8_UNORM);
        plain(t.flat, 1, 1, 1, VK_FORMAT_R8G8B8A8_UNORM);
        bind_images(t, images);

        const auto cuts = t.own < most ? picture_cuts(table.pictures, 0, most - t.own) : std::nullopt;
        if (!cuts) throw OutOfMemory();
        t.cuts = *cuts;
        images.clear();
        const auto format = [](const gt::track::Picture& is) { return is.format == gt::track::PictureFormat::Colour ? VK_FORMAT_BC7_SRGB_BLOCK : VK_FORMAT_BC5_UNORM_BLOCK; };
        t.pictures.resize(table.pictures.size());
        t.whole.assign(table.pictures.size(), false);
        for (size_t n = 0; n < t.pictures.size(); ++n) {
            const gt::track::Picture& is = table.pictures[n];
            Picture& p = t.pictures[n];
            p.width = std::max(is.width >> t.cuts[n], 1u), p.height = std::max(is.height >> t.cuts[n], 1u);
            p.sizes = picture_sizes(is.width, is.height) - t.cuts[n];
            while (std::max(p.width, p.height) >> p.first_small > kSmallSide) ++p.first_small;
            images.push_back(p.image = make_image(p.width, p.height, p.sizes, 1, format(is), read));
        }
        bind_images(t, images);

        constexpr VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT, deep = VK_IMAGE_ASPECT_DEPTH_BIT;
        for (size_t n = 0; n < t.pictures.size(); ++n) {
            Picture& p = t.pictures[n];
            p.view = make_view(p.image, format(table.pictures[n]), VK_IMAGE_VIEW_TYPE_2D, colour, 0, p.sizes, 0, 1);
            p.small = p.first_small == 0 ? p.view : make_view(p.image, format(table.pictures[n]), VK_IMAGE_VIEW_TYPE_2D, colour, p.first_small, p.sizes - p.first_small, 0, 1);
        }
        for (Picture* p : {&t.sky, &t.mirrored}) p->view = make_view(p->image, light, VK_IMAGE_VIEW_TYPE_2D, colour, 0, p->sizes, 0, 1);
        for (Picture* p : {&t.white, &t.flat}) p->view = make_view(p->image, VK_FORMAT_R8G8B8A8_UNORM, VK_IMAGE_VIEW_TYPE_2D, colour, 0, 1, 0, 1);
        t.sun_view = make_view(t.sun_image, depth, VK_IMAGE_VIEW_TYPE_2D_ARRAY, deep, 0, 1, 0, 3);
        t.lamp_view = make_view(t.lamp_image, depth, VK_IMAGE_VIEW_TYPE_2D, deep, 0, 1, 0, 1);
        const auto target = [&](VkImageView view, uint32_t side) {
            VkFramebufferCreateInfo i{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
            i.renderPass = shadow_pass, i.attachmentCount = 1, i.pAttachments = &view, i.width = i.height = side, i.layers = 1;
            VkFramebuffer f;
            check(CreateFramebuffer(card.device, &i, nullptr, &f), "vkCreateFramebuffer");
            return f;
        };
        for (uint32_t i = 0; i < 3; ++i) {
            t.sun_layers[i] = make_view(t.sun_image, depth, VK_IMAGE_VIEW_TYPE_2D, deep, 0, 1, i, 1);
            t.sun_targets[i] = target(t.sun_layers[i], sun ? SunView::kSide : 1);
        }
        t.lamp_target = target(t.lamp_view, t.lamp_side);
    }
    // For another attempt with smaller pictures.
    void empty(Loaded& t) {
        destroy(t);
        t.seen.clear(), t.frames.clear(), t.pieces.clear(), t.blocks.clear(), t.pictures.clear();
        t.sun_image = t.lamp_image = VK_NULL_HANDLE;
        t.sun_view = t.lamp_view = VK_NULL_HANDLE;
        t.lamp_target = VK_NULL_HANDLE;
        std::ranges::fill(t.sun_layers, VkImageView{});
        std::ranges::fill(t.sun_targets, VkFramebuffer{});
        t.pool = VK_NULL_HANDLE;
    }

    void make_sets(Loaded& t) {
        const std::span<const gt::track::Material> materials = t.model->file->table().materials;
        const auto count = static_cast<uint32_t>(materials.size());
        const VkDescriptorPoolSize sizes[2] = {{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, card.slots * 6}, {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, card.slots * 4 + count * 8}};
        VkDescriptorPoolCreateInfo pi{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
        pi.maxSets = card.slots + count * 2, pi.poolSizeCount = 2, pi.pPoolSizes = sizes;
        check(CreateDescriptorPool(card.device, &pi, nullptr, &t.pool), "vkCreateDescriptorPool");
        const auto sets = [&](VkDescriptorSetLayout l, uint32_t n) {
            std::vector<VkDescriptorSet> out(n);
            const std::vector<VkDescriptorSetLayout> layouts(n, l);
            VkDescriptorSetAllocateInfo si{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
            si.descriptorPool = t.pool, si.descriptorSetCount = n, si.pSetLayouts = layouts.data();
            if (n != 0) check(AllocateDescriptorSets(card.device, &si, out.data()), "vkAllocateDescriptorSets");
            return out;
        };
        const VkImageLayout read = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, depth = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
        t.track_sets = sets(track_layout, card.slots);
        for (uint32_t i = 0; i < card.slots; ++i) {
            VkDescriptorBufferInfo b[6] = {{t.frames[i].handle, 0, VK_WHOLE_SIZE}, {}, {}, {}, {}, {t.seen[i].handle, 0, VK_WHOLE_SIZE}};
            for (size_t k = 0; k < 4; ++k) b[1 + k] = {t.fixed.handle, t.fixed_at[k], std::max<VkDeviceSize>(t.fixed_bytes[k], 16)};
            const VkDescriptorImageInfo p[4] = {{sky_sampler, t.sky.view, read}, {sky_sampler, t.mirrored.view, read}, {shadow_sampler, t.sun_view, depth}, {shadow_sampler, t.lamp_view, depth}};
            VkWriteDescriptorSet w[2]{};
            for (auto& one : w) one.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, one.dstSet = t.track_sets[i];
            w[0].descriptorCount = 6, w[0].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, w[0].pBufferInfo = b;
            w[1].dstBinding = 6, w[1].descriptorCount = 4, w[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, w[1].pImageInfo = p;
            UpdateDescriptorSets(card.device, 2, w, 0, nullptr);
        }
        t.material_sets = sets(material_layout, count * 2);
        for (uint32_t n = 0; n < count * 2; ++n) {
            const gt::track::Material& m = materials[n / 2];
            const uint32_t uses[4] = {m.colour_picture, m.normal_picture, m.surface_picture, m.glow_picture};
            VkDescriptorImageInfo ii[4];
            for (size_t k = 0; k < 4; ++k) {
                const VkImageView none = k == 1 ? t.flat.view : t.white.view;
                ii[k] = {picture_sampler, uses[k] == gt::track::kNone ? none : n % 2 != 0 ? t.pictures[uses[k]].view : t.pictures[uses[k]].small, read};
            }
            VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            w.dstSet = t.material_sets[n], w.descriptorCount = 4, w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, w.pImageInfo = ii;
            UpdateDescriptorSets(card.device, 1, &w, 0, nullptr);
        }
    }

    // ---- frames --------------------------------------------------------------------------------------------
    void image_barrier(VkCommandBuffer c, VkImage image, VkImageAspectFlags aspect, uint32_t size, uint32_t sizes, uint32_t layer, uint32_t layers, VkImageLayout from, VkImageLayout to) {
        VkImageMemoryBarrier b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
        b.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
        b.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
        b.oldLayout = from, b.newLayout = to;
        b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        b.image = image;
        b.subresourceRange = {aspect, size, sizes, layer, layers};
        CmdPipelineBarrier(c, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, nullptr, 0, nullptr, 1, &b);
    }

    void begin_frame(uint32_t slot, VkCommandBuffer c) {
        ++frame;
        // Of a track that is gone nothing is on its way any more after so many frames; a picture that may be shown again holds it.
        std::erase_if(old, [&](const std::shared_ptr<Loaded>& t) { return frame > t->left + 2 * card.slots && t.use_count() == 1; });
        if (current == nullptr) return;
        Loaded& t = *current;
        if (!t.made.load(std::memory_order_acquire)) return;
        Piece* piece = nullptr;
        {
            const std::scoped_lock l(t.lock);
            if (t.state == TrackState::Failed) return;
            bool idle = true;
            for (const auto& p : t.pieces) {
                if (p->copied != 0 && frame >= p->copied + card.slots) p->copied = 0;
                idle &= p->copied == 0;
            }
            if (!t.full.empty()) {
                piece = t.full.front();
                t.full.pop_front();
                piece->copied = frame;
            } else if (t.all_there && idle) {
                for (auto& p : t.pieces) destroy(t, p->buffer);
                t.pieces.clear();
            }
        }
        t.room.notify_one();
        t.seen_used[slot] = 0;
        t.cars = 0;
        if (piece != nullptr) copy(c, t, *piece);
        if (t.models_there) draw_lamps(slot, c, t);
    }

    void copy(VkCommandBuffer c, Loaded& t, const Piece& piece) {
        constexpr VkImageLayout to = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, read = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        constexpr VkImageAspectFlags colour = VK_IMAGE_ASPECT_COLOR_BIT;
        for (const Copy& k : piece.copies) {
            if (k.buffer != VK_NULL_HANDLE) {
                const VkBufferCopy part{k.from, k.to, k.bytes};
                CmdCopyBuffer(c, piece.buffer.handle, k.buffer, 1, &part);
                continue;
            }
            if (k.row == 0) image_barrier(c, k.image, colour, k.level, 1, 0, 1, VK_IMAGE_LAYOUT_UNDEFINED, to);
            VkBufferImageCopy part{};
            part.bufferOffset = k.from;
            part.imageSubresource = {colour, k.level, 0, 1};
            part.imageOffset.y = static_cast<int32_t>(k.row);
            part.imageExtent = {k.width, k.rows, 1};
            CmdCopyBufferToImage(c, piece.buffer.handle, k.image, to, 1, &part);
        }
        VkMemoryBarrier done{VK_STRUCTURE_TYPE_MEMORY_BARRIER};
        done.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        done.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT;
        CmdPipelineBarrier(c, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 1, &done, 0, nullptr, 0, nullptr);
        for (const Done& d : piece.done) switch (d.kind) {
            case Done::kSmallPicture: {
                const Picture& p = t.pictures[d.picture];
                image_barrier(c, p.image, colour, p.first_small, p.sizes - p.first_small, 0, 1, to, read);
                if (p.first_small == 0) t.whole[d.picture] = true;
                break;
            }
            case Done::kWholePicture: {
                const Picture& p = t.pictures[d.picture];
                if (p.first_small != 0) image_barrier(c, p.image, colour, 0, p.first_small, 0, 1, to, read);
                t.whole[d.picture] = true;
                break;
            }
            case Done::kModels: {
                for (const Picture* p : {&t.sky, &t.mirrored, &t.white, &t.flat}) image_barrier(c, p->image, colour, 0, p->sizes, 0, 1, to, read);
                // Lit everywhere until something is drawn into them.
                const VkClearDepthStencilValue lit{1.0f, 0};
                for (const auto& [image, layers] : {std::pair{t.sun_image, 3u}, {t.lamp_image, 1u}}) {
                    const VkImageSubresourceRange all{VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, layers};
                    image_barrier(c, image, all.aspectMask, 0, 1, 0, layers, VK_IMAGE_LAYOUT_UNDEFINED, to);
                    CmdClearDepthStencilImage(c, image, to, &lit, 1, &all);
                    image_barrier(c, image, all.aspectMask, 0, 1, 0, layers, to, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL);
                }
                prepare(t);
                t.models_there = true;
                break;
            }
            case Done::kAll: t.all_there = true; break;
        }
    }
    // What never changes of a frame's data.
    void prepare(Loaded& t) {
        const TrackModel& m = *t.model;
        FrameData& n = t.now;
        const TrackLight& l = m.light;
        std::copy_n(l.sun.begin(), 3, n.sun);
        std::copy_n(l.sun_colour.begin(), 3, n.sun_colour);
        n.sun_colour[3] = has_sun(t) ? 1.0f : 0.0f;
        for (size_t i = 0; i < 9; ++i) std::copy_n(l.around[i].begin(), 3, n.around[i]);
        const float grid[4] = {m.grid.x, m.grid.z, 1 / m.grid.side, static_cast<float>(t.lamp_across)};
        std::copy_n(grid, 4, n.grid);
        n.size[0] = m.grid.across, n.size[1] = m.grid.down;
        const float light = m.exposure * l.sky, turned = m.file->table().times[m.time].turn / 6.2831853f;
        const float sky[4] = {light, light, turned, 0};
        std::copy_n(sky, 4, n.sky);
    }

    // The instances for `draws` go into the slot's list.
    std::span<const TrackDraw> gather(Loaded& t, uint32_t slot, const TrackModel::View& view) {
        t.seen_now.clear();
        t.draws_now.clear();
        uint32_t& used = t.seen_used[slot];
        t.model->gather(view, used, t.seen_most - used, t.seen_now, t.draws_now);
        std::memcpy(t.seen[slot].data + VkDeviceSize{used} * 4, t.seen_now.data(), t.seen_now.size() * 4);
        used += static_cast<uint32_t>(t.seen_now.size());
        return t.draws_now;
    }
    void bind_models(VkCommandBuffer c, const Loaded& t) const {
        const VkDeviceSize zero = 0;
        CmdBindVertexBuffers(c, 0, 1, &t.vertices.handle, &zero);
        CmdBindIndexBuffer(c, t.indices.handle, 0, VK_INDEX_TYPE_UINT32);
    }
    void draw_mesh(VkCommandBuffer c, const Loaded& t, const TrackDraw& d) const {
        CmdDrawIndexed(c, t.model->file->table().meshes[d.mesh].indices, d.instances, t.model->first_index[d.mesh], static_cast<int32_t>(t.model->first_vertex[d.mesh]), d.first_instance);
    }
    VkDescriptorSet material_set(const Loaded& t, uint32_t material) const {
        const gt::track::Material& m = t.model->file->table().materials[material];
        bool whole = true;
        for (const uint32_t p : {m.colour_picture, m.normal_picture, m.surface_picture, m.glow_picture}) whole &= p == gt::track::kNone || t.whole[p];
        return t.material_sets[material * 2 + (whole ? 1 : 0)];
    }
    void push(VkCommandBuffer c, const std::array<uint32_t, 5>& first, uint32_t material) const {
        const uint32_t all[6] = {first[0], first[1], first[2], first[3], first[4], material};
        CmdPushConstants(c, layout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof all, all);
    }

    // `number`: 0 to 2 the sun's, from 3 on a lamp's.
    void draw_shadows(VkCommandBuffer c, Loaded& t, uint32_t slot, uint32_t number, std::span<const TrackDraw> draws, const VkRect2D& square) {
        const VkViewport v{static_cast<float>(square.offset.x), static_cast<float>(square.offset.y), static_cast<float>(square.extent.width), static_cast<float>(square.extent.height), 0, 1};
        CmdSetViewport(c, 0, 1, &v);
        CmdSetScissor(c, 0, 1, &square);
        CmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 1, 1, &t.track_sets[slot], 0, nullptr);
        bind_models(c, t);
        const std::span<const gt::track::Material> materials = t.model->file->table().materials;
        uint32_t bound = 2, last = ~0u;
        push(c, {number, 1, 1, 0, 0}, 0);
        for (const TrackDraw& d : draws) {
            const bool cut = materials[d.material].cut_out();
            if (bound != cut) CmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline({.kind = PipelineKey::kShadow, .cut = cut})), bound = cut;
            if (cut && d.material != last) {
                const VkDescriptorSet set = material_set(t, last = d.material);
                CmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 2, 1, &set, 0, nullptr);
            }
            draw_mesh(c, t, d);
        }
    }
    void begin_shadows(VkCommandBuffer c, VkFramebuffer target, uint32_t side) {
        VkRenderPassBeginInfo ri{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
        ri.renderPass = shadow_pass, ri.framebuffer = target, ri.renderArea.extent = {side, side};
        CmdBeginRenderPass(c, &ri, VK_SUBPASS_CONTENTS_INLINE);
    }

    // What a lamp sees of the track never changes: each is drawn once.
    void draw_lamps(uint32_t slot, VkCommandBuffer c, Loaded& t) {
        const auto count = static_cast<uint32_t>(t.model->lamps.size());
        const bool wanted = t.lamp_side > 1 && detail == TrackDetail::Full;
        if (!wanted || t.lamps_drawn == count) return ready(t);
        constexpr VkImageAspectFlags depth = VK_IMAGE_ASPECT_DEPTH_BIT;
        constexpr VkImageLayout read = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL, draw = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        image_barrier(c, t.lamp_image, depth, 0, 1, 0, 1, read, draw);
        begin_shadows(c, t.lamp_target, t.lamp_side);
        const uint32_t side = t.lamp_side / t.lamp_across;
        for (uint32_t last = std::min(count, t.lamps_drawn + kLampsAtOnce); t.lamps_drawn < last; ++t.lamps_drawn) {
            const TrackLamp& l = t.model->lamps[t.lamps_drawn];
            std::array<Plane, 6> box;
            for (size_t i = 0; i < 6; ++i) {
                const float s = i % 2 != 0 ? -1.0f : 1.0f;
                box[i] = {0, 0, 0, l.at[3] - s * l.at[i / 2]};
                box[i][i / 2] = s;
            }
            // Half of the list stays free for the picture that follows.
            if (t.seen_used[slot] > t.seen_most / 2) break;
            const auto draws = gather(t, slot, {.planes = box, .eye = {l.at[0], l.at[1], l.at[2]}});
            draw_shadows(c, t, slot, 3 + t.lamps_drawn, draws,
                         {{static_cast<int32_t>(t.lamps_drawn % t.lamp_across * side), static_cast<int32_t>(t.lamps_drawn / t.lamp_across * side)}, {side, side}});
        }
        CmdEndRenderPass(c);
        image_barrier(c, t.lamp_image, depth, 0, 1, 0, 1, draw, read);
        if (t.lamps_drawn == count) ready(t);
    }
    void ready(Loaded& t) {
        const std::scoped_lock l(t.lock);
        if (t.state == TrackState::Loading) t.state = TrackState::Ready;
    }

    void follow_sun(uint32_t slot, VkCommandBuffer c, Loaded& t, const float eye[3]) {
        if (!has_sun(t)) return;
        constexpr VkImageAspectFlags depth = VK_IMAGE_ASPECT_DEPTH_BIT;
        constexpr VkImageLayout read = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL, draw = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, to = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        for (uint32_t i = 0; i < SunView::kViews; ++i) {
            SunView& s = t.suns[i];
            if (!s.follow(i, t.model->light.sun, eye)) continue;
            std::ranges::copy(s.matrix, t.now.sun_shadow[i]);
            t.now.sun_texel[i] = s.texel;
            const std::array<Plane, 4> sides = s.planes(i);
            // Far away a shadow is some texels: simpler versions, and no small things, give the same.
            const auto draws = gather(t, slot, {.planes = sides, .eye = {eye[0], eye[1], eye[2]}, .detail = i == 2 ? 3.0f : 1.3f, .least = i == 2 ? 2.0f : 0.0f});
            const VkClearDepthStencilValue lit{1.0f, 0};
            const VkImageSubresourceRange one{depth, 0, 1, i, 1};
            image_barrier(c, t.sun_image, depth, 0, 1, i, 1, read, to);
            CmdClearDepthStencilImage(c, t.sun_image, to, &lit, 1, &one);
            image_barrier(c, t.sun_image, depth, 0, 1, i, 1, to, draw);
            begin_shadows(c, t.sun_targets[i], SunView::kSide);
            draw_shadows(c, t, slot, i, draws, {{0, 0}, {SunView::kSide, SunView::kSide}});
            CmdEndRenderPass(c);
            image_barrier(c, t.sun_image, depth, 0, 1, i, 1, draw, read);
        }
    }
};

struct GpuTracks::View {
    std::shared_ptr<Impl::Loaded> track;
    std::vector<TrackDraw> draws;    // solid ones, near to far
    std::vector<TrackDraw> cut;      // with holes
    std::vector<TrackDraw> coloured; // all of them, by material
    VkPipeline depth[2][2]{}, colour[2]{}, sky = VK_NULL_HANDLE, halo = VK_NULL_HANDLE;  // [cut][two sided]
    VkRect2D area{};
};

GpuTracks::GpuTracks(const TrackCard& card) : d_(std::make_unique<Impl>()) {
    d_->card = card;
#define X(N) d_->N = reinterpret_cast<PFN_vk##N>(card.get(card.device, "vk" #N));
    GT_TRACK_VK(X)
#undef X
}
GpuTracks::~GpuTracks() = default;

TrackRefusal GpuTracks::refusal(const gt::track::Table& table) const {
    if (!d_->card.reads_blocks) return TrackRefusal::NoBlocks;
    uint64_t sky = 0;
    for (const gt::track::Time& time : table.times) sky = std::max<uint64_t>(sky, uint64_t{time.width} * time.height * 4);
    const auto bytes = [&](gt::track::Section s) { return table.sections[static_cast<size_t>(s)].bytes; };
    // Besides: the pieces it is read in and the pictures of the shadows, 32 MB for the lamps' at the least.
    const uint64_t rest = bytes(gt::track::Section::Vertices) + bytes(gt::track::Section::Indices) + sky + kPieces * kPiece + 3ull * SunView::kSide * SunView::kSide * 2 + (32ull << 20);
    if (picture_cuts(table.pictures, rest, static_cast<uint64_t>(static_cast<double>(d_->card_memory()) * Impl::kShare))) return TrackRefusal::None;
    return TrackRefusal::TooLittleMemory;
}

void GpuTracks::set(std::shared_ptr<const TrackModel> track) {
    if (d_->current != nullptr) {
        d_->current->loader.request_stop();
        d_->current->left = d_->frame;
        d_->old.push_back(std::exchange(d_->current, nullptr));
    }
    if (track == nullptr) return;
    d_->current = std::make_shared<Impl::Loaded>(*d_, std::move(track));
    Impl::Loaded& t = *d_->current;
    if (!d_->card.reads_blocks) {
        t.state = TrackState::Failed;
        t.why = "this graphics card cannot read its pictures (BC7 and BC5)";
        return;
    }
    t.loader = std::jthread([this, &t](const std::stop_token& stop) { d_->load(stop, t); });
}

void GpuTracks::set_detail(TrackDetail detail) { d_->detail = detail; }
TrackDetail GpuTracks::detail() const { return d_->detail; }

TrackState GpuTracks::state(std::string* why) const {
    if (d_->current == nullptr) return TrackState::None;
    const std::scoped_lock l(d_->current->lock);
    if (why != nullptr) *why = d_->current->why;
    return d_->current->state;
}
const TrackModel* GpuTracks::track() const { return state() == TrackState::Ready ? d_->current->model.get() : nullptr; }
uint64_t GpuTracks::bytes() const { return d_->bytes; }

void GpuTracks::begin_frame(uint32_t slot, VkCommandBuffer uploads) { d_->begin_frame(slot, uploads); }

void GpuTracks::end_frame(uint32_t slot) {
    if (d_->current == nullptr || !d_->current->models_there) return;
    Impl::Loaded& t = *d_->current;
    t.now.size[2] = t.cars;
    std::memcpy(t.frames[slot].data, &t.now, sizeof t.now);
}

void GpuTracks::add_car(const TrackCar& car) {
    if (d_->current == nullptr || d_->current->cars == kMostCars) return;
    auto& out = d_->current->now.cars[d_->current->cars++];
    for (size_t r = 0; r < 3; ++r)
        for (size_t c = 0; c < 4; ++c) out.rows[r][c] = car.place[c * 4 + r];
    out.lights[0] = car.lights;
}

std::shared_ptr<const GpuTracks::View> GpuTracks::see(const Shows& shows, uint32_t slot, VkCommandBuffer uploads) {
    if (track() == nullptr) return nullptr;
    Impl::Loaded& t = *d_->current;
    const auto& w = shows.draw.world;  // track to camera: the game's view matrix is empty
    const float eye[3] = {-(w[0][0] * w[0][3] + w[1][0] * w[1][3] + w[2][0] * w[2][3]), -(w[0][1] * w[0][3] + w[1][1] * w[1][3] + w[2][1] * w[2][3]),
                          -(w[0][2] * w[0][3] + w[1][2] * w[1][3] + w[2][2] * w[2][3])};
    // The mirror looks from almost the same place: the sun's pictures around the driver do for it.
    if (shows.whole || t.suns[0].square[0] == INT64_MAX) d_->follow_sun(slot, uploads, t, eye);
    const auto plane = [&](float x, float y, float z) {
        Plane p;
        for (size_t k = 0; k < 4; ++k) p[k] = x * w[0][k] + y * w[1][k] + z * w[2][k];
        const float l = std::sqrt(p[0] * p[0] + p[1] * p[1] + p[2] * p[2]);
        for (float& v : p) v /= l;
        return p;
    };
    const auto& proj = shows.draw.proj;
    const float across = std::fabs(proj[0][0]), up = std::fabs(proj[1][1]), ahead = proj[2][3], ox = proj[2][0], oy = proj[2][1];
    const std::array<Plane, 5> sides{plane(across, 0, ahead + ox), plane(-across, 0, ahead - ox), plane(0, up, ahead + oy), plane(0, -up, ahead - oy), plane(0, 0, ahead)};
    // The distances of a model's versions are for the game's usual lens: a longer one brings things nearer, a small mirror needs less.
    const float detail = (shows.whole ? 1.0f : 2.0f) * 1.7f / std::max(across, 0.3f);

    auto view = std::make_shared<View>();
    view->track = d_->current;
    view->area = shows.area;
    const std::span<const gt::track::Material> materials = t.model->file->table().materials;
    for (const TrackDraw& d : d_->gather(t, slot, {.planes = sides, .eye = {eye[0], eye[1], eye[2]}, .detail = detail})) (materials[d.material].cut_out() ? view->cut : view->draws).push_back(d);
    view->coloured = view->draws;
    view->coloured.insert(view->coloured.end(), view->cut.begin(), view->cut.end());
    std::ranges::sort(view->coloured, [&](const TrackDraw& a, const TrackDraw& b) {
        return std::pair(materials[a.material].two_sided(), a.material) < std::pair(materials[b.material].two_sided(), b.material);
    });
    for (const bool two : {false, true}) {
        for (const bool cut : {false, true}) view->depth[cut][two] = d_->pipeline(Impl::depth_key(cut, two, shows.front_ccw, shows.depth_func));
        view->colour[two] = d_->pipeline(d_->colour_key(t, two, shows.front_ccw));
    }
    view->sky = d_->pipeline({.kind = PipelineKey::kSky, .depth_func = static_cast<uint8_t>(shows.depth_func)});
    return view;
}

std::shared_ptr<const GpuTracks::View> GpuTracks::see_lamps(uint32_t depth_func, const VkRect2D& area) {
    if (track() == nullptr) return nullptr;
    auto view = std::make_shared<View>();
    view->track = d_->current;
    view->area = area;
    view->halo = d_->pipeline({.kind = PipelineKey::kHalo, .depth_func = static_cast<uint8_t>(depth_func)});
    return view;
}

void GpuTracks::draw(VkCommandBuffer c, uint32_t slot, const View& view, const std::array<uint32_t, 5>& push, VkDescriptorSet frame_set) const {
    const Impl& d = *d_;
    const Impl::Loaded& t = *view.track;
    const std::span<const gt::track::Material> materials = t.model->file->table().materials;
    d.CmdSetScissor(c, 0, 1, &view.area);
    const VkDescriptorSet sets[2] = {frame_set, t.track_sets[slot]};
    d.CmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, d.layout, 0, 2, sets, 0, nullptr);
    if (view.halo != VK_NULL_HANDLE) {
        d.push(c, push, 0);
        d.CmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, view.halo);
        d.CmdDraw(c, 24, 1, 0, 0);
        return;
    }
    d.bind_models(c, t);
    d.push(c, push, 0);
    VkPipeline bound = VK_NULL_HANDLE;
    uint32_t material = ~0u;
    const auto use = [&](VkPipeline p) {
        if (p != bound) d.CmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, bound = p);
    };
    const auto with = [&](uint32_t m) {
        if (m == material) return;
        const VkDescriptorSet set = d.material_set(t, material = m);
        d.CmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, d.layout, 2, 1, &set, 0, nullptr);
        d.push(c, push, m);
    };
    for (const TrackDraw& k : view.draws) use(view.depth[0][materials[k.material].two_sided()]), d.draw_mesh(c, t, k);
    for (const TrackDraw& k : view.cut) use(view.depth[1][materials[k.material].two_sided()]), with(k.material), d.draw_mesh(c, t, k);
    for (const TrackDraw& k : view.coloured) use(view.colour[materials[k.material].two_sided()]), with(k.material), d.draw_mesh(c, t, k);
    use(view.sky);
    d.CmdDraw(c, 3, 1, 0, 0);
}

GpuTracks::Shade GpuTracks::shade(uint32_t slot) const {
    if (track() == nullptr || !Impl::has_sun(*d_->current)) return {};
    return {d_->current->sun_view, d_->shadow_sampler, d_->current->frames[slot].handle};
}

} // namespace gt::platform
