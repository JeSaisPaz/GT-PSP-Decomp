// Raw Vulkan implementation of gt::ge::GeBackend.
// MIT licensed; see THIRD_PARTY.md / LICENSE.
//
// SDL3 provides the window, input, audio, Vulkan loader and surface. GE
// fragment state is in shaders/ge.frag, built for two framebuffer-read paths:
//   * rasterization_order_attachment_access: fragment shader reads the colour
//     and depth attachments directly as subpass inputs (VK_EXT_rasterization_
//     order_attachment_access); ordered per-pixel with fixed-function writes.
//   * copy_to_texture_fallback: before each primitive the colour/depth targets
//     are copied to sampled snapshot images which the shader reads at its
//     fragment coordinate (per-primitive snapshot, so overdraw is ordered).
// Both paths implement the same exact per-fragment semantics vs the Exact
// software renderer runtime/ge/softraster (ledger EX-01..EX-06 closed).
// GPU rasterization/interpolation deltas are GPU-mode ledger properties.
#include "platform/backend.hpp"
#include "platform/backend_swapchain.hpp"
#include "platform/window.hpp"
#include "platform_shaders.hpp"

#include <SDL3/SDL.h>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <SDL3/SDL_vulkan.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <utility>
#include <vector>

namespace gt::platform {
namespace {

constexpr uint32_t kLogicalW = 480;
constexpr uint32_t kLogicalH = 272;

uint32_t canonical(uint32_t addr) {
    addr &= 0x1FFFFFFFu;
    return addr < 0x04000000u ? addr | 0x04000000u : addr;
}

struct GpuVertex {
    float pos[4];
    float color[4];
    float uvq[3];
    float fog;
};
static_assert(sizeof(GpuVertex) == 48);

// std140 layout shared with shaders/ge.frag. Every member is a 16-byte row.
struct GeUniforms {
    int32_t tex_env[4];
    int32_t fog_color[4];
    int32_t fix_src[4];
    int32_t fix_dst[4];
    int32_t clear_rgba[4];
    uint32_t mode[4];
    uint32_t tex[4];
    uint32_t alpha[4];
    uint32_t color_test[4];
    uint32_t raster[4];
    uint32_t blend[4];
    uint32_t depth[4];
    uint32_t stencil[4];
    uint32_t stencil_ops[4];
    int32_t depth_range[4];
    uint32_t sampler[4];
    uint32_t tex_size[4];
    int32_t dither[4][4];
    int32_t copy[4];
    uint32_t copy2[4];
    uint32_t mask[4];
    uint32_t unused[2][4];
};
static_assert(sizeof(GeUniforms) == 416);

void setBytes(int32_t out[4], uint32_t rgba) {
    out[0] = static_cast<int32_t>(rgba & 0xFFu);
    out[1] = static_cast<int32_t>((rgba >> 8) & 0xFFu);
    out[2] = static_cast<int32_t>((rgba >> 16) & 0xFFu);
    out[3] = static_cast<int32_t>((rgba >> 24) & 0xFFu);
}

#define GT_VK_GLOBAL(X) \
    X(CreateInstance)

#define GT_VK_INSTANCE(X) \
    X(DestroyInstance) \
    X(EnumeratePhysicalDevices) \
    X(GetPhysicalDeviceProperties) \
    X(GetPhysicalDeviceQueueFamilyProperties) \
    X(GetPhysicalDeviceMemoryProperties) \
    X(EnumerateDeviceExtensionProperties) \
    X(CreateDevice) \
    X(GetDeviceProcAddr)

#define GT_VK_DEVICE(X) \
    X(DestroyDevice) \
    X(GetDeviceQueue) \
    X(CreateCommandPool) \
    X(DestroyCommandPool) \
    X(ResetCommandPool) \
    X(AllocateCommandBuffers) \
    X(FreeCommandBuffers) \
    X(BeginCommandBuffer) \
    X(EndCommandBuffer) \
    X(QueueSubmit) \
    X(QueueWaitIdle) \
    X(DeviceWaitIdle) \
    X(CreateBuffer) \
    X(DestroyBuffer) \
    X(GetBufferMemoryRequirements) \
    X(CreateImage) \
    X(DestroyImage) \
    X(GetImageMemoryRequirements) \
    X(AllocateMemory) \
    X(FreeMemory) \
    X(BindBufferMemory) \
    X(BindImageMemory) \
    X(MapMemory) \
    X(UnmapMemory) \
    X(CreateImageView) \
    X(DestroyImageView) \
    X(CreateSampler) \
    X(DestroySampler) \
    X(CreateShaderModule) \
    X(DestroyShaderModule) \
    X(CreateDescriptorSetLayout) \
    X(DestroyDescriptorSetLayout) \
    X(CreatePipelineLayout) \
    X(DestroyPipelineLayout) \
    X(CreateGraphicsPipelines) \
    X(DestroyPipeline) \
    X(CreateRenderPass) \
    X(DestroyRenderPass) \
    X(CreateFramebuffer) \
    X(DestroyFramebuffer) \
    X(CreateDescriptorPool) \
    X(DestroyDescriptorPool) \
    X(ResetDescriptorPool) \
    X(AllocateDescriptorSets) \
    X(UpdateDescriptorSets) \
    X(CmdBeginRenderPass) \
    X(CmdEndRenderPass) \
    X(CmdBindPipeline) \
    X(CmdBindDescriptorSets) \
    X(CmdBindVertexBuffers) \
    X(CmdDraw) \
    X(CmdSetViewport) \
    X(CmdSetScissor) \
    X(CmdCopyImage) \
    X(CmdBlitImage) \
    X(CmdCopyBufferToImage) \
    X(CmdCopyImageToBuffer) \
    X(CmdPipelineBarrier) \
    X(CmdClearColorImage) \
    X(CreateFence) \
    X(DestroyFence) \
    X(WaitForFences) \
    X(ResetFences)

} // namespace

struct SdlGeBackend::Impl {
    PFN_vkGetInstanceProcAddr gipa = nullptr;
    PFN_vkGetDeviceProcAddr gdpa = nullptr;
#define GT_DECL(N) PFN_vk##N N = nullptr;
    GT_VK_GLOBAL(GT_DECL)
    GT_VK_INSTANCE(GT_DECL)
    GT_VK_DEVICE(GT_DECL)
#undef GT_DECL
    // Optional / extension entry points loaded conditionally.
    PFN_vkGetPhysicalDeviceFeatures2 GetPhysicalDeviceFeatures2 = nullptr;
    PFN_vkGetPhysicalDeviceSurfaceSupportKHR GetPhysicalDeviceSurfaceSupportKHR = nullptr;
    PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR GetPhysicalDeviceSurfaceCapabilitiesKHR = nullptr;
    PFN_vkGetPhysicalDeviceSurfaceFormatsKHR GetPhysicalDeviceSurfaceFormatsKHR = nullptr;
    PFN_vkGetPhysicalDeviceSurfacePresentModesKHR GetPhysicalDeviceSurfacePresentModesKHR = nullptr;
    PFN_vkDestroySurfaceKHR DestroySurfaceKHR = nullptr;
    PFN_vkCreateSwapchainKHR CreateSwapchainKHR = nullptr;
    PFN_vkDestroySwapchainKHR DestroySwapchainKHR = nullptr;
    PFN_vkGetSwapchainImagesKHR GetSwapchainImagesKHR = nullptr;
    PFN_vkAcquireNextImageKHR AcquireNextImageKHR = nullptr;
    PFN_vkQueuePresentKHR QueuePresentKHR = nullptr;

    uint32_t instanceApiVersion = VK_API_VERSION_1_0;
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkPhysicalDevice physical = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
    uint32_t queueFamily = 0;
    VkCommandPool commandPool = VK_NULL_HANDLE;
    VkCommandBuffer cmd = VK_NULL_HANDLE;
    VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
    VkSampler samplerNearest = VK_NULL_HANDLE;
    VkSampler samplerLinear = VK_NULL_HANDLE;
    VkRenderPass geRenderPass = VK_NULL_HANDLE;
    VkRenderPass geFetchRenderPass = VK_NULL_HANDLE;
    VkPipelineLayout gePipelineLayout = VK_NULL_HANDLE;
    VkPipelineLayout geFetchPipelineLayout = VK_NULL_HANDLE;
    VkDescriptorSetLayout geSetLayout = VK_NULL_HANDLE;
    VkDescriptorSetLayout geFetchSetLayout = VK_NULL_HANDLE;
    VkPipeline gePipelines[4]{};       // point, line, line strip, triangle list
    VkPipeline geFetchPipelines[4]{};
    VkFormat swapchainFormat = VK_FORMAT_UNDEFINED;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    std::vector<VkImage> swapchainImages;
    std::vector<VkImageView> swapchainViews;
    VkExtent2D swapchainExtent{0, 0};
    WindowSize swapchainFor{};  // the window's size then, where the surface has none of its own (Wayland); else 0x0
    VkFence acquireFence = VK_NULL_HANDLE;
    Window *window = nullptr;
    SDL_Window *sdlWindow = nullptr;
    BackendOptions options{};
    bool fetchPath = false;
    bool initialized = false;
    std::atomic<uint32_t> displayTarget{0};
    std::atomic<bool> skipDisplayFrame{false};
    uint32_t scale = 2;
    uint32_t targetWidth = 960, targetHeight = 544;

    struct ImageResource {
        VkImage image = VK_NULL_HANDLE;
        VkImageView view = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
        VkImageLayout layout = VK_IMAGE_LAYOUT_UNDEFINED;
        bool initialized = false;
        uint32_t width = 0, height = 0;
    };

    std::mutex gpuMutex;
    std::mutex assetMutex;
    std::unordered_map<uint32_t, std::unique_ptr<ImageResource>> targets;
    std::unordered_map<uint64_t, std::unique_ptr<ImageResource>> depths;
    std::unordered_map<ge::TextureHandle, std::unique_ptr<ImageResource>> textures;
    ge::TextureHandle nextHandle = 1;
    ImageResource whiteImage;
    ImageResource snapColor;
    ImageResource snapDepth;
    std::map<std::pair<uintptr_t, uintptr_t>, VkFramebuffer> framebuffers;
    std::map<std::pair<uintptr_t, uintptr_t>, VkFramebuffer> fetchFramebuffers;

    struct Command {
        enum class Kind { Draw, Clear, Copy } kind = Kind::Draw;
        ge::GeState state{};
        ge::Primitive prim = ge::Primitive::Triangles;
        std::vector<GpuVertex> vertices;
        ge::ClearDesc clear{};
        ge::CopyDesc copy{};
    };
    bool frameActive = false;
    uint32_t currentFbAddr = 0;
    ge::PixelFormat currentFormat = ge::PixelFormat::Rgba8888;
    ge::GeState lastState{};
    std::vector<Command> commands;

    bool loadApi(const char *vulkanPath);
    bool createDevice();
    bool createResources();
    bool createImageResource(uint32_t w, uint32_t h, VkFormat format, VkImageUsageFlags usage,
                             VkImageAspectFlags aspect, ImageResource &out);
    void destroyResource(ImageResource &p);
    bool createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkBuffer &buffer,
                      VkDeviceMemory &memory);
    void destroyBuffer(VkBuffer &buffer, VkDeviceMemory &memory);
    uint32_t findMemoryType(uint32_t bits, VkMemoryPropertyFlags wanted);
    void barrier(VkImage image, VkImageAspectFlags aspect, VkImageLayout oldLayout,
                 VkImageLayout newLayout);
    void memoryBarrierAll();
    bool beginCommand();
    bool endCommandAndWait();
    bool createTexture(const uint8_t *rgba, uint32_t w, uint32_t h, uint64_t &handle);
    bool createWhite();
    bool createGeRenderPass(bool fetch);
    bool createGePipeline(bool fetch, uint32_t index, VkPrimitiveTopology topology);
    ImageResource *ensureTarget(uint32_t addr);
    ImageResource *ensureDepth(const ge::GeState &state);
    VkFramebuffer getFramebuffer(ImageResource *color, ImageResource *depth, bool fetch);
    void initResourceZero(ImageResource &img);
    void prepareFallbackSnapshots(ImageResource *color, ImageResource *depth);
    void prepareFetchTargets(ImageResource *color, ImageResource *depth);
    VkImageLayout renderLayout() const {
        return fetchPath ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    }
    GeUniforms buildUniforms(const Command &c, uint32_t texW, uint32_t texH, bool texActive) const;
    bool flushFrame();
    bool createSwapchain();
    void destroySwapchain();
    // A surface without a size of its own never says that the window has another one.
    bool windowResized() const {
        if (swapchainFor.width == 0) return false;
        const WindowSize size = window->drawable_size();
        return size.width != swapchainFor.width || size.height != swapchainFor.height;
    }
    bool presentImpl(uint32_t dispAddr, uint32_t dispStride, ge::PixelFormat format);
    bool presentSoftrasterImpl(const uint32_t *pixels, uint32_t width, uint32_t height);
    bool readTargetImpl(uint32_t addr, std::vector<uint8_t> &rgba, uint32_t &width, uint32_t &height);
    void shutdownImpl();
    void releaseTextures();

    struct Recon {
        int32_t x16, y16, z;
    };
    Recon reconstruct(const ge::Vertex &v) const;
    bool culledTri(const ge::GeState &s, const Recon &a, const Recon &b, const Recon &c) const;
    GpuVertex makeVertex(const ge::Vertex &v, bool clampZ, int32_t clampedZ, bool clearMode) const;
    void emitTriangle(Command &out, const ge::GeState &s, const ge::Vertex &a, const ge::Vertex &b,
                      const ge::Vertex &c) const;
};

bool SdlGeBackend::Impl::loadApi(const char *vulkanPath) {
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        SDL_Log("platform: SDL_InitSubSystem(VIDEO) failed: %s", SDL_GetError());
        return false;
    }
    if (!SDL_Vulkan_LoadLibrary(vulkanPath)) {
        SDL_Log("platform: SDL_Vulkan_LoadLibrary failed: %s", SDL_GetError());
        return false;
    }
    gipa = reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr());
    if (gipa == nullptr) return false;
#define GT_LOAD_GLOBAL(N) \
    N = reinterpret_cast<PFN_vk##N>(gipa(VK_NULL_HANDLE, "vk" #N)); \
    if (N == nullptr) return false;
    GT_VK_GLOBAL(GT_LOAD_GLOBAL)
#undef GT_LOAD_GLOBAL
    return true;
}

bool SdlGeBackend::Impl::createDevice() {
    uint32_t extCount = 0;
    std::vector<const char *> extensions;
    if (sdlWindow != nullptr) {
        const char * const *exts = SDL_Vulkan_GetInstanceExtensions(&extCount);
        if (exts == nullptr) return false;
        for (uint32_t i = 0; i < extCount; ++i) extensions.push_back(exts[i]);
    }
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.pApplicationName = "GT Beyond";
    app.pEngineName = "GT Beyond";
    app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ici.pApplicationInfo = &app;
    ici.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
    ici.ppEnabledExtensionNames = extensions.empty() ? nullptr : extensions.data();
    VkResult r = CreateInstance(&ici, nullptr, &instance);
    if (r != VK_SUCCESS) {
        app.apiVersion = VK_API_VERSION_1_0;
        r = CreateInstance(&ici, nullptr, &instance);
    }
    if (r != VK_SUCCESS) {
        SDL_Log("platform: vkCreateInstance failed (%d)", static_cast<int>(r));
        return false;
    }
    instanceApiVersion = app.apiVersion;
#define GT_LOAD_INSTANCE(N) \
    N = reinterpret_cast<PFN_vk##N>(gipa(instance, "vk" #N)); \
    if (N == nullptr) return false;
    GT_VK_INSTANCE(GT_LOAD_INSTANCE)
#undef GT_LOAD_INSTANCE
    if (instanceApiVersion >= VK_API_VERSION_1_1) {
        GetPhysicalDeviceFeatures2 = reinterpret_cast<PFN_vkGetPhysicalDeviceFeatures2>(
            gipa(instance, "vkGetPhysicalDeviceFeatures2"));
    }

    if (sdlWindow != nullptr) {
        if (!SDL_Vulkan_CreateSurface(sdlWindow, instance, nullptr, &surface)) {
            SDL_Log("platform: SDL_Vulkan_CreateSurface failed: %s", SDL_GetError());
            return false;
        }
        auto loadS = [&](auto &fn, const char *name) -> bool {
            fn = reinterpret_cast<std::decay_t<decltype(fn)>>(gipa(instance, name));
            return fn != nullptr;
        };
        if (!loadS(GetPhysicalDeviceSurfaceSupportKHR, "vkGetPhysicalDeviceSurfaceSupportKHR") ||
            !loadS(GetPhysicalDeviceSurfaceCapabilitiesKHR, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR") ||
            !loadS(GetPhysicalDeviceSurfaceFormatsKHR, "vkGetPhysicalDeviceSurfaceFormatsKHR") ||
            !loadS(GetPhysicalDeviceSurfacePresentModesKHR, "vkGetPhysicalDeviceSurfacePresentModesKHR") ||
            !loadS(DestroySurfaceKHR, "vkDestroySurfaceKHR")) {
            SDL_Log("platform: Vulkan surface entry points missing");
            return false;
        }
    }

    uint32_t devCount = 0;
    r = EnumeratePhysicalDevices(instance, &devCount, nullptr);
    if (r != VK_SUCCESS || devCount == 0) return false;
    std::vector<VkPhysicalDevice> devices(devCount);
    EnumeratePhysicalDevices(instance, &devCount, devices.data());
    int bestScore = -1;
    VkPhysicalDevice best = VK_NULL_HANDLE;
    uint32_t bestFamily = 0;
    for (VkPhysicalDevice pd : devices) {
        uint32_t count = 0;
        GetPhysicalDeviceQueueFamilyProperties(pd, &count, nullptr);
        std::vector<VkQueueFamilyProperties> fams(count);
        GetPhysicalDeviceQueueFamilyProperties(pd, &count, fams.data());
        VkPhysicalDeviceProperties props{};
        GetPhysicalDeviceProperties(pd, &props);
        for (uint32_t f = 0; f < count; ++f) {
            if ((fams[f].queueFlags & VK_QUEUE_GRAPHICS_BIT) == 0u) continue;
            if (surface != VK_NULL_HANDLE) {
                VkBool32 supported = VK_FALSE;
                GetPhysicalDeviceSurfaceSupportKHR(pd, f, surface, &supported);
                if (supported != VK_TRUE) continue;
            }
            int score = 0;
            if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) score = 3;
            else if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) score = 2;
            else if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU) score = 1;
            if (bestScore < 0 || score > bestScore) {
                bestScore = score;
                best = pd;
                bestFamily = f;
            }
        }
    }
    if (best == VK_NULL_HANDLE) {
        SDL_Log("platform: no Vulkan graphics queue device found");
        return false;
    }
    physical = best;
    queueFamily = bestFamily;
    VkPhysicalDeviceProperties props{};
    GetPhysicalDeviceProperties(physical, &props);
    SDL_Log("platform: Vulkan device: %s", props.deviceName);

    uint32_t extN = 0;
    EnumerateDeviceExtensionProperties(physical, nullptr, &extN, nullptr);
    std::vector<VkExtensionProperties> devExtProps(extN);
    if (extN > 0) EnumerateDeviceExtensionProperties(physical, nullptr, &extN, devExtProps.data());
    auto extPresent = [&](const char *name) {
        for (const auto &e : devExtProps)
            if (std::strcmp(e.extensionName, name) == 0) return true;
        return false;
    };
    const char *fetchExtName = nullptr;
    if (!options.force_copy_fallback && instanceApiVersion >= VK_API_VERSION_1_1 &&
        GetPhysicalDeviceFeatures2 != nullptr) {
        const bool hasExt = extPresent(VK_EXT_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_EXTENSION_NAME);
        const bool hasArm = extPresent(VK_ARM_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_EXTENSION_NAME);
        if (hasExt || hasArm) {
            VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT feat{
                VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_FEATURES_EXT};
            VkPhysicalDeviceFeatures2 f2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
            f2.pNext = &feat;
            GetPhysicalDeviceFeatures2(physical, &f2);
            if (feat.rasterizationOrderColorAttachmentAccess == VK_TRUE) {
                fetchPath = true;
                fetchExtName = hasExt ? VK_EXT_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_EXTENSION_NAME
                                      : VK_ARM_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_EXTENSION_NAME;
            }
        }
    }
    VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT roaaFeature{
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_FEATURES_EXT};
    std::vector<const char *> devExts;
    if (surface != VK_NULL_HANDLE) {
        if (!extPresent(VK_KHR_SWAPCHAIN_EXTENSION_NAME)) {
            SDL_Log("platform: VK_KHR_swapchain extension missing");
            return false;
        }
        devExts.push_back(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
    }
    if (fetchPath) {
        devExts.push_back(fetchExtName);
        roaaFeature.rasterizationOrderColorAttachmentAccess = VK_TRUE;
    }
    float priority = 1.0f;
    VkDeviceQueueCreateInfo qci{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
    qci.queueFamilyIndex = queueFamily;
    qci.queueCount = 1;
    qci.pQueuePriorities = &priority;
    VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    dci.pNext = fetchPath ? &roaaFeature : nullptr;
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    dci.enabledExtensionCount = static_cast<uint32_t>(devExts.size());
    dci.ppEnabledExtensionNames = devExts.empty() ? nullptr : devExts.data();
    r = CreateDevice(physical, &dci, nullptr, &device);
    if (r != VK_SUCCESS) {
        SDL_Log("platform: vkCreateDevice failed (%d)", static_cast<int>(r));
        return false;
    }
    gdpa = reinterpret_cast<PFN_vkGetDeviceProcAddr>(gipa(instance, "vkGetDeviceProcAddr"));
    if (gdpa == nullptr) return false;
#define GT_LOAD_DEVICE(N) \
    N = reinterpret_cast<PFN_vk##N>(gdpa(device, "vk" #N)); \
    if (N == nullptr) return false;
    GT_VK_DEVICE(GT_LOAD_DEVICE)
#undef GT_LOAD_DEVICE
    if (surface != VK_NULL_HANDLE) {
        auto loadD = [&](auto &fn, const char *name) -> bool {
            fn = reinterpret_cast<std::decay_t<decltype(fn)>>(gdpa(device, name));
            if (fn == nullptr) fn = reinterpret_cast<std::decay_t<decltype(fn)>>(gipa(instance, name));
            return fn != nullptr;
        };
        if (!loadD(CreateSwapchainKHR, "vkCreateSwapchainKHR") ||
            !loadD(DestroySwapchainKHR, "vkDestroySwapchainKHR") ||
            !loadD(GetSwapchainImagesKHR, "vkGetSwapchainImagesKHR") ||
            !loadD(AcquireNextImageKHR, "vkAcquireNextImageKHR") ||
            !loadD(QueuePresentKHR, "vkQueuePresentKHR")) {
            SDL_Log("platform: Vulkan swapchain entry points missing");
            return false;
        }
    }
    GetDeviceQueue(device, queueFamily, 0, &queue);
    SDL_Log("platform: Vulkan framebuffer read path: %s",
            fetchPath ? "rasterization_order_attachment_access" : "copy_to_texture_fallback");
    return queue != VK_NULL_HANDLE;
}

uint32_t SdlGeBackend::Impl::findMemoryType(uint32_t bits, VkMemoryPropertyFlags wanted) {
    VkPhysicalDeviceMemoryProperties mp{};
    GetPhysicalDeviceMemoryProperties(physical, &mp);
    for (uint32_t i = 0; i < mp.memoryTypeCount; ++i) {
        if ((bits & (1u << i)) != 0u && (mp.memoryTypes[i].propertyFlags & wanted) == wanted) return i;
    }
    for (uint32_t i = 0; i < mp.memoryTypeCount; ++i) {
        if ((bits & (1u << i)) != 0u) return i;
    }
    return UINT32_MAX;
}

bool SdlGeBackend::Impl::createBuffer(VkDeviceSize size, VkBufferUsageFlags usage,
                                      VkBuffer &buffer, VkDeviceMemory &memory) {
    VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    bi.size = size;
    bi.usage = usage;
    bi.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (CreateBuffer(device, &bi, nullptr, &buffer) != VK_SUCCESS) return false;
    VkMemoryRequirements req{};
    GetBufferMemoryRequirements(device, buffer, &req);
    VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    ai.allocationSize = req.size;
    ai.memoryTypeIndex = findMemoryType(req.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (AllocateMemory(device, &ai, nullptr, &memory) != VK_SUCCESS) {
        DestroyBuffer(device, buffer, nullptr);
        buffer = VK_NULL_HANDLE;
        return false;
    }
    BindBufferMemory(device, buffer, memory, 0);
    return true;
}

void SdlGeBackend::Impl::destroyBuffer(VkBuffer &buffer, VkDeviceMemory &memory) {
    if (buffer != VK_NULL_HANDLE) { DestroyBuffer(device, buffer, nullptr); buffer = VK_NULL_HANDLE; }
    if (memory != VK_NULL_HANDLE) { FreeMemory(device, memory, nullptr); memory = VK_NULL_HANDLE; }
}

bool SdlGeBackend::Impl::createImageResource(uint32_t w, uint32_t h, VkFormat format,
                                             VkImageUsageFlags usage, VkImageAspectFlags aspect,
                                             ImageResource &out) {
    VkImageCreateInfo ii{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    ii.imageType = VK_IMAGE_TYPE_2D;
    ii.format = format;
    ii.extent = {w, h, 1};
    ii.mipLevels = 1;
    ii.arrayLayers = 1;
    ii.samples = VK_SAMPLE_COUNT_1_BIT;
    ii.tiling = VK_IMAGE_TILING_OPTIMAL;
    ii.usage = usage;
    ii.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ii.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    if (CreateImage(device, &ii, nullptr, &out.image) != VK_SUCCESS) return false;
    VkMemoryRequirements req{};
    GetImageMemoryRequirements(device, out.image, &req);
    VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    ai.allocationSize = req.size;
    ai.memoryTypeIndex = findMemoryType(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (AllocateMemory(device, &ai, nullptr, &out.memory) != VK_SUCCESS) {
        DestroyImage(device, out.image, nullptr);
        out.image = VK_NULL_HANDLE;
        return false;
    }
    BindImageMemory(device, out.image, out.memory, 0);
    VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    vi.image = out.image;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = format;
    vi.subresourceRange.aspectMask = aspect;
    vi.subresourceRange.levelCount = 1;
    vi.subresourceRange.layerCount = 1;
    if (CreateImageView(device, &vi, nullptr, &out.view) != VK_SUCCESS) {
        DestroyImage(device, out.image, nullptr);
        FreeMemory(device, out.memory, nullptr);
        out = {};
        return false;
    }
    out.layout = VK_IMAGE_LAYOUT_UNDEFINED;
    out.initialized = false;
    out.width = w;
    out.height = h;
    return true;
}

void SdlGeBackend::Impl::destroyResource(ImageResource &p) {
    if (p.view != VK_NULL_HANDLE) { DestroyImageView(device, p.view, nullptr); p.view = VK_NULL_HANDLE; }
    if (p.image != VK_NULL_HANDLE) { DestroyImage(device, p.image, nullptr); p.image = VK_NULL_HANDLE; }
    if (p.memory != VK_NULL_HANDLE) { FreeMemory(device, p.memory, nullptr); p.memory = VK_NULL_HANDLE; }
}

void SdlGeBackend::Impl::barrier(VkImage image, VkImageAspectFlags aspect, VkImageLayout oldLayout,
                                 VkImageLayout newLayout) {
    VkImageMemoryBarrier b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
    b.oldLayout = oldLayout;
    b.newLayout = newLayout;
    b.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = image;
    b.subresourceRange.aspectMask = aspect;
    b.subresourceRange.levelCount = 1;
    b.subresourceRange.layerCount = 1;
    b.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
    b.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    CmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0,
                       0, nullptr, 0, nullptr, 1, &b);
}

void SdlGeBackend::Impl::memoryBarrierAll() {
    VkMemoryBarrier mb{VK_STRUCTURE_TYPE_MEMORY_BARRIER};
    mb.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
    mb.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    CmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0,
                       1, &mb, 0, nullptr, 0, nullptr);
}

bool SdlGeBackend::Impl::beginCommand() {
    if (cmd != VK_NULL_HANDLE) {
        FreeCommandBuffers(device, commandPool, 1, &cmd);
        cmd = VK_NULL_HANDLE;
    }
    if (ResetCommandPool(device, commandPool, 0) != VK_SUCCESS) return false;
    VkCommandBufferAllocateInfo ai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    ai.commandPool = commandPool;
    ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    ai.commandBufferCount = 1;
    if (AllocateCommandBuffers(device, &ai, &cmd) != VK_SUCCESS) return false;
    VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    return BeginCommandBuffer(cmd, &bi) == VK_SUCCESS;
}

bool SdlGeBackend::Impl::endCommandAndWait() {
    if (cmd == VK_NULL_HANDLE) return false;
    if (EndCommandBuffer(cmd) != VK_SUCCESS) return false;
    VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO};
    si.commandBufferCount = 1;
    si.pCommandBuffers = &cmd;
    if (QueueSubmit(queue, 1, &si, VK_NULL_HANDLE) != VK_SUCCESS) return false;
    bool ok = QueueWaitIdle(queue) == VK_SUCCESS;
    FreeCommandBuffers(device, commandPool, 1, &cmd);
    cmd = VK_NULL_HANDLE;
    return ok;
}

bool SdlGeBackend::Impl::createTexture(const uint8_t *rgba, uint32_t w, uint32_t h, uint64_t &handle) {
    if (rgba == nullptr || w == 0 || h == 0) return false;
    std::lock_guard<std::mutex> glock(gpuMutex);
    auto tex = std::make_unique<ImageResource>();
    if (!createImageResource(w, h, VK_FORMAT_R8G8B8A8_UNORM,
                             VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                             VK_IMAGE_ASPECT_COLOR_BIT, *tex)) return false;
    VkDeviceSize bytes = static_cast<VkDeviceSize>(w) * h * 4u;
    VkBuffer staging = VK_NULL_HANDLE;
    VkDeviceMemory stagingMem = VK_NULL_HANDLE;
    if (!createBuffer(bytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, staging, stagingMem)) {
        destroyResource(*tex);
        return false;
    }
    void *ptr = nullptr;
    if (MapMemory(device, stagingMem, 0, bytes, 0, &ptr) != VK_SUCCESS) {
        destroyBuffer(staging, stagingMem);
        destroyResource(*tex);
        return false;
    }
    std::memcpy(ptr, rgba, static_cast<size_t>(bytes));
    UnmapMemory(device, stagingMem);
    if (!beginCommand()) {
        destroyBuffer(staging, stagingMem);
        destroyResource(*tex);
        return false;
    }
    barrier(tex->image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkBufferImageCopy region{};
    region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    region.imageSubresource.layerCount = 1;
    region.imageExtent = {w, h, 1};
    CmdCopyBufferToImage(cmd, staging, tex->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
    barrier(tex->image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    if (!endCommandAndWait()) {
        destroyBuffer(staging, stagingMem);
        destroyResource(*tex);
        return false;
    }
    destroyBuffer(staging, stagingMem);
    tex->layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    tex->initialized = true;
    ge::TextureHandle hnd = nextHandle++;
    if (hnd == 0) hnd = nextHandle++;
    handle = hnd;
    std::lock_guard<std::mutex> alock(assetMutex);
    textures.emplace(static_cast<ge::TextureHandle>(handle), std::move(tex));
    return true;
}

bool SdlGeBackend::Impl::createWhite() {
    const uint8_t white[4] = {255, 255, 255, 255};
    if (!createImageResource(1, 1, VK_FORMAT_R8G8B8A8_UNORM,
                             VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                             VK_IMAGE_ASPECT_COLOR_BIT, whiteImage)) return false;
    VkBuffer staging = VK_NULL_HANDLE;
    VkDeviceMemory stagingMem = VK_NULL_HANDLE;
    if (!createBuffer(4, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, staging, stagingMem)) {
        destroyResource(whiteImage);
        return false;
    }
    void *ptr = nullptr;
    if (MapMemory(device, stagingMem, 0, 4, 0, &ptr) != VK_SUCCESS) {
        destroyBuffer(staging, stagingMem);
        destroyResource(whiteImage);
        return false;
    }
    std::memcpy(ptr, white, 4);
    UnmapMemory(device, stagingMem);
    if (!beginCommand()) {
        destroyBuffer(staging, stagingMem);
        destroyResource(whiteImage);
        return false;
    }
    barrier(whiteImage.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkBufferImageCopy region{};
    region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    region.imageSubresource.layerCount = 1;
    region.imageExtent = {1, 1, 1};
    CmdCopyBufferToImage(cmd, staging, whiteImage.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
    barrier(whiteImage.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    bool ok = endCommandAndWait();
    destroyBuffer(staging, stagingMem);
    if (ok) {
        whiteImage.layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        whiteImage.initialized = true;
    }
    return ok;
}

bool SdlGeBackend::Impl::createGeRenderPass(bool fetch) {
    VkAttachmentDescription att[2]{};
    for (int i = 0; i < 2; ++i) {
        att[i].format = i == 0 ? VK_FORMAT_R8G8B8A8_UNORM : VK_FORMAT_R32_SFLOAT;
        att[i].samples = VK_SAMPLE_COUNT_1_BIT;
        att[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        att[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        att[i].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        att[i].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        att[i].initialLayout = fetch ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        att[i].finalLayout = att[i].initialLayout;
    }
    VkAttachmentReference colorRefs[2] = {
        {0, fetch ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL},
        {1, fetch ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL},
    };
    VkAttachmentReference inputRefs[2] = {
        {0, VK_IMAGE_LAYOUT_GENERAL},
        {1, VK_IMAGE_LAYOUT_GENERAL},
    };
    VkSubpassDescription sub{};
    sub.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    sub.flags = fetch ? VK_SUBPASS_DESCRIPTION_RASTERIZATION_ORDER_ATTACHMENT_COLOR_ACCESS_BIT_EXT : 0;
    if (fetch) {
        sub.inputAttachmentCount = 2;
        sub.pInputAttachments = inputRefs;
    }
    sub.colorAttachmentCount = 2;
    sub.pColorAttachments = colorRefs;
    VkSubpassDependency dep{};
    dep.srcSubpass = VK_SUBPASS_EXTERNAL;
    dep.dstSubpass = 0;
    dep.srcStageMask = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
    dep.dstStageMask = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
    dep.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
    dep.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    VkRenderPassCreateInfo rci{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
    rci.attachmentCount = 2;
    rci.pAttachments = att;
    rci.subpassCount = 1;
    rci.pSubpasses = &sub;
    rci.dependencyCount = 1;
    rci.pDependencies = &dep;
    VkRenderPass rp = VK_NULL_HANDLE;
    if (CreateRenderPass(device, &rci, nullptr, &rp) != VK_SUCCESS) return false;
    if (fetch) geFetchRenderPass = rp;
    else geRenderPass = rp;
    return true;
}

bool SdlGeBackend::Impl::createGePipeline(bool fetch, uint32_t index, VkPrimitiveTopology topology) {
    VkShaderModule vert = VK_NULL_HANDLE, frag = VK_NULL_HANDLE;
    VkShaderModuleCreateInfo smi{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
    smi.codeSize = sizeof(kGeVertexSpirv);
    smi.pCode = kGeVertexSpirv;
    if (CreateShaderModule(device, &smi, nullptr, &vert) != VK_SUCCESS) return false;
    smi.codeSize = fetch ? sizeof(kGeFetchFragmentSpirv) : sizeof(kGeFragmentSpirv);
    smi.pCode = fetch ? kGeFetchFragmentSpirv : kGeFragmentSpirv;
    if (CreateShaderModule(device, &smi, nullptr, &frag) != VK_SUCCESS) {
        DestroyShaderModule(device, vert, nullptr);
        return false;
    }
    VkPipelineShaderStageCreateInfo stages[2]{};
    stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = vert;
    stages[0].pName = "main";
    stages[1] = stages[0];
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = frag;
    VkVertexInputBindingDescription vb{0, 48, VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[4]{};
    va[0] = {0, 0, VK_FORMAT_R32G32B32A32_SFLOAT, 0};
    va[1] = {1, 0, VK_FORMAT_R32G32B32A32_SFLOAT, 16};
    va[2] = {2, 0, VK_FORMAT_R32G32B32_SFLOAT, 32};
    va[3] = {3, 0, VK_FORMAT_R32_SFLOAT, 44};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    vi.vertexBindingDescriptionCount = 1;
    vi.pVertexBindingDescriptions = &vb;
    vi.vertexAttributeDescriptionCount = 4;
    vi.pVertexAttributeDescriptions = va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    ia.topology = topology;
    ia.primitiveRestartEnable = VK_FALSE;
    VkPipelineViewportStateCreateInfo vp{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    vp.viewportCount = 1;
    vp.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = VK_CULL_MODE_NONE;
    rs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rs.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineColorBlendAttachmentState cba[2]{};
    cba[0].colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                            VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    cba[1].colorWriteMask = VK_COLOR_COMPONENT_R_BIT;
    VkPipelineColorBlendStateCreateInfo cb{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    cb.flags = fetch ? VK_PIPELINE_COLOR_BLEND_STATE_CREATE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_BIT_EXT : 0;
    cb.attachmentCount = 2;
    cb.pAttachments = cba;
    VkDynamicState dyn[2] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo dynci{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    dynci.dynamicStateCount = 2;
    dynci.pDynamicStates = dyn;
    VkGraphicsPipelineCreateInfo pci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    pci.stageCount = 2;
    pci.pStages = stages;
    pci.pVertexInputState = &vi;
    pci.pInputAssemblyState = &ia;
    pci.pViewportState = &vp;
    pci.pRasterizationState = &rs;
    pci.pMultisampleState = &ms;
    pci.pColorBlendState = &cb;
    pci.pDynamicState = &dynci;
    pci.layout = fetch ? geFetchPipelineLayout : gePipelineLayout;
    pci.renderPass = fetch ? geFetchRenderPass : geRenderPass;
    pci.subpass = 0;
    VkPipeline pipe = VK_NULL_HANDLE;
    VkResult r = CreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pci, nullptr, &pipe);
    DestroyShaderModule(device, vert, nullptr);
    DestroyShaderModule(device, frag, nullptr);
    if (r != VK_SUCCESS) return false;
    if (fetch) geFetchPipelines[index] = pipe;
    else gePipelines[index] = pipe;
    return true;
}

bool SdlGeBackend::Impl::createResources() {
    VkCommandPoolCreateInfo pci{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    pci.queueFamilyIndex = queueFamily;
    pci.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    if (CreateCommandPool(device, &pci, nullptr, &commandPool) != VK_SUCCESS) return false;

    VkDescriptorPoolSize poolSizes[3] = {
        {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 16384},
        {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 4096},
        {VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, 16384},
    };
    VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
    dpci.maxSets = 4096;
    dpci.poolSizeCount = 3;
    dpci.pPoolSizes = poolSizes;
    if (CreateDescriptorPool(device, &dpci, nullptr, &descriptorPool) != VK_SUCCESS) return false;

    VkSamplerCreateInfo si{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    si.magFilter = VK_FILTER_NEAREST;
    si.minFilter = VK_FILTER_NEAREST;
    si.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    si.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    si.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    si.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    si.maxLod = 0.0f;
    if (CreateSampler(device, &si, nullptr, &samplerNearest) != VK_SUCCESS) return false;
    si.magFilter = VK_FILTER_LINEAR;
    si.minFilter = VK_FILTER_LINEAR;
    if (CreateSampler(device, &si, nullptr, &samplerLinear) != VK_SUCCESS) return false;

    auto makeLayout = [&](bool fetch, VkDescriptorSetLayout &dsl, VkPipelineLayout &pl) -> bool {
        VkDescriptorSetLayoutBinding bindings[4]{};
        for (uint32_t i = 0; i < 3; ++i) {
            bindings[i].binding = i;
            bindings[i].descriptorType =
                (fetch && i < 2) ? VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT : VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            bindings[i].descriptorCount = 1;
            bindings[i].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
        }
        bindings[3].binding = 3;
        bindings[3].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        bindings[3].descriptorCount = 1;
        bindings[3].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
        VkDescriptorSetLayoutCreateInfo dslci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        dslci.bindingCount = 4;
        dslci.pBindings = bindings;
        if (CreateDescriptorSetLayout(device, &dslci, nullptr, &dsl) != VK_SUCCESS) return false;
        VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        plci.setLayoutCount = 1;
        plci.pSetLayouts = &dsl;
        return CreatePipelineLayout(device, &plci, nullptr, &pl) == VK_SUCCESS;
    };
    if (!makeLayout(false, geSetLayout, gePipelineLayout)) return false;
    if (fetchPath) {
        if (!makeLayout(true, geFetchSetLayout, geFetchPipelineLayout)) return false;
    }
    if (!createGeRenderPass(false)) return false;
    if (fetchPath && !createGeRenderPass(true)) return false;
    const VkPrimitiveTopology topos[4] = {
        VK_PRIMITIVE_TOPOLOGY_POINT_LIST, VK_PRIMITIVE_TOPOLOGY_LINE_LIST,
        VK_PRIMITIVE_TOPOLOGY_LINE_STRIP, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
    for (uint32_t i = 0; i < 4; ++i) {
        if (!createGePipeline(false, i, topos[i])) return false;
        if (fetchPath && !createGePipeline(true, i, topos[i])) return false;
    }
    if (!createWhite()) return false;
    if (!fetchPath) {
        if (!createImageResource(targetWidth, targetHeight, VK_FORMAT_R8G8B8A8_UNORM,
                                 VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                                 VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
                                 VK_IMAGE_ASPECT_COLOR_BIT, snapColor)) return false;
        if (!createImageResource(targetWidth, targetHeight, VK_FORMAT_R32_SFLOAT,
                                 VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                                 VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
                                 VK_IMAGE_ASPECT_COLOR_BIT, snapDepth)) return false;
    }
    VkFenceCreateInfo fci{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    if (CreateFence(device, &fci, nullptr, &acquireFence) != VK_SUCCESS) return false;
    return true;
}

SdlGeBackend::Impl::ImageResource *SdlGeBackend::Impl::ensureTarget(uint32_t addr) {
    const uint32_t key = canonical(addr);
    std::lock_guard<std::mutex> lock(assetMutex);
    auto it = targets.find(key);
    if (it != targets.end()) return it->second.get();
    auto img = std::make_unique<ImageResource>();
    VkImageUsageFlags usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
                              VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    if (fetchPath) usage |= VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT;
    if (!createImageResource(targetWidth, targetHeight, VK_FORMAT_R8G8B8A8_UNORM, usage,
                             VK_IMAGE_ASPECT_COLOR_BIT, *img)) return nullptr;
    auto *raw = img.get();
    targets.emplace(key, std::move(img));
    return raw;
}

SdlGeBackend::Impl::ImageResource *SdlGeBackend::Impl::ensureDepth(const ge::GeState &s) {
    uint64_t key = (static_cast<uint64_t>(canonical(s.depth_addr)) << 32) |
                   static_cast<uint64_t>(s.depth_stride);
    std::lock_guard<std::mutex> lock(assetMutex);
    auto it = depths.find(key);
    if (it != depths.end()) return it->second.get();
    auto img = std::make_unique<ImageResource>();
    VkImageUsageFlags usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
                              VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    if (fetchPath) usage |= VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT;
    if (!createImageResource(targetWidth, targetHeight, VK_FORMAT_R32_SFLOAT, usage,
                             VK_IMAGE_ASPECT_COLOR_BIT, *img)) return nullptr;
    auto *raw = img.get();
    depths.emplace(key, std::move(img));
    return raw;
}

VkFramebuffer SdlGeBackend::Impl::getFramebuffer(ImageResource *color, ImageResource *depth, bool fetch) {
    auto key = std::make_pair(reinterpret_cast<uintptr_t>(color), reinterpret_cast<uintptr_t>(depth));
    auto &cache = fetch ? fetchFramebuffers : framebuffers;
    auto it = cache.find(key);
    if (it != cache.end()) return it->second;
    VkImageView views[2] = {color->view, depth->view};
    VkFramebufferCreateInfo fci{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
    fci.renderPass = fetch ? geFetchRenderPass : geRenderPass;
    fci.attachmentCount = 2;
    fci.pAttachments = views;
    fci.width = targetWidth;
    fci.height = targetHeight;
    fci.layers = 1;
    VkFramebuffer fb = VK_NULL_HANDLE;
    if (CreateFramebuffer(device, &fci, nullptr, &fb) != VK_SUCCESS) return VK_NULL_HANDLE;
    cache.emplace(key, fb);
    return fb;
}

void SdlGeBackend::Impl::initResourceZero(ImageResource &img) {
    if (img.initialized) return;
    barrier(img.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkClearColorValue zero{};
    VkImageSubresourceRange range{VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    CmdClearColorImage(cmd, img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &zero, 1, &range);
    img.layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    img.initialized = true;
}

void SdlGeBackend::Impl::prepareFallbackSnapshots(ImageResource *color, ImageResource *depth) {
    initResourceZero(*color);
    initResourceZero(*depth);
    barrier(color->image, VK_IMAGE_ASPECT_COLOR_BIT, color->layout, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    color->layout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    barrier(depth->image, VK_IMAGE_ASPECT_COLOR_BIT, depth->layout, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    depth->layout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    barrier(snapColor.image, VK_IMAGE_ASPECT_COLOR_BIT, snapColor.layout, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    snapColor.layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    barrier(snapDepth.image, VK_IMAGE_ASPECT_COLOR_BIT, snapDepth.layout, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    snapDepth.layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    VkImageSubresourceLayers layers{VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    VkImageCopy copy{};
    copy.srcSubresource = layers;
    copy.dstSubresource = layers;
    copy.extent = {targetWidth, targetHeight, 1};
    CmdCopyImage(cmd, color->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, snapColor.image,
                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
    CmdCopyImage(cmd, depth->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, snapDepth.image,
                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
    barrier(color->image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    color->layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    barrier(depth->image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    depth->layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    barrier(snapColor.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    snapColor.layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    barrier(snapDepth.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    snapDepth.layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
}

void SdlGeBackend::Impl::prepareFetchTargets(ImageResource *color, ImageResource *depth) {
    initResourceZero(*color);
    initResourceZero(*depth);
    if (color->layout != VK_IMAGE_LAYOUT_GENERAL) {
        barrier(color->image, VK_IMAGE_ASPECT_COLOR_BIT, color->layout, VK_IMAGE_LAYOUT_GENERAL);
        color->layout = VK_IMAGE_LAYOUT_GENERAL;
    }
    if (depth->layout != VK_IMAGE_LAYOUT_GENERAL) {
        barrier(depth->image, VK_IMAGE_ASPECT_COLOR_BIT, depth->layout, VK_IMAGE_LAYOUT_GENERAL);
        depth->layout = VK_IMAGE_LAYOUT_GENERAL;
    }
}

GeUniforms SdlGeBackend::Impl::buildUniforms(const Command &c, uint32_t texW, uint32_t texH,
                                            bool texActive) const {
    GeUniforms u{};
    setBytes(u.tex_env, c.state.tex_env_color);
    setBytes(u.fog_color, c.state.fog_color);
    setBytes(u.fix_src, c.state.blend_fix_src);
    setBytes(u.fix_dst, c.state.blend_fix_dst);
    setBytes(u.clear_rgba, c.clear.rgba);
    int mode = 0;
    if (c.kind == Command::Kind::Clear) mode = 1;
    else if (c.kind == Command::Kind::Copy) mode = 2;
    else if (c.state.clear_mode) mode = 3;
    u.mode[0] = static_cast<uint32_t>(mode);
    int clearMask = 0;
    if (c.kind == Command::Kind::Clear) clearMask = (c.clear.color ? 7 : 0) | (c.clear.alpha ? 8 : 0);
    else if (c.kind == Command::Kind::Copy) clearMask = 15;
    u.mode[1] = static_cast<uint32_t>(clearMask);
    u.mode[2] = c.state.fog_enable ? 1u : 0u;
    u.mode[3] = 0u;
    u.tex[0] = texActive ? 1u : 0u;
    u.tex[1] = c.state.tex_func;
    u.tex[2] = c.state.tex_use_alpha ? 1u : 0u;
    u.tex[3] = c.state.tex_double_color ? 1u : 0u;
    u.alpha[0] = c.state.alpha_test_enable ? 1u : 0u;
    u.alpha[1] = c.state.alpha_test_func;
    u.alpha[2] = c.state.alpha_test_ref;
    u.alpha[3] = c.state.alpha_test_mask;
    u.color_test[0] = c.state.color_test_enable ? 1u : 0u;
    u.color_test[1] = c.state.color_test_func;
    u.color_test[2] = c.state.color_test_ref;
    u.color_test[3] = c.state.color_test_mask;
    u.raster[0] = static_cast<uint32_t>(currentFormat);
    u.raster[1] = c.state.dither_enable ? 1u : 0u;
    u.raster[2] = c.state.logic_op_enable ? 1u : 0u;
    u.raster[3] = c.state.logic_op;
    u.blend[0] = c.state.blend_enable ? 1u : 0u;
    u.blend[1] = c.state.blend_equation;
    u.blend[2] = c.state.blend_src;
    u.blend[3] = c.state.blend_dst;
    u.depth[0] = (mode == 0 && c.state.depth_test_enable) ? 1u : 0u;
    if (mode == 1) u.depth[1] = c.clear.depth ? 1u : 0u;
    else if (mode == 0 || mode == 3) u.depth[1] = c.state.depth_write_enable ? 1u : 0u;
    else u.depth[1] = 0u;
    u.depth[2] = c.state.depth_func;
    u.depth[3] = c.state.depth_clamp_enable ? 1u : 0u;
    u.stencil[0] = c.state.stencil_test_enable ? 1u : 0u;
    u.stencil[1] = c.state.stencil_func;
    u.stencil[2] = c.state.stencil_ref;
    u.stencil[3] = c.state.stencil_mask;
    u.stencil_ops[0] = c.state.stencil_write_mask;
    u.stencil_ops[1] = c.state.stencil_fail_op;
    u.stencil_ops[2] = c.state.stencil_zfail_op;
    u.stencil_ops[3] = c.state.stencil_zpass_op;
    u.depth_range[0] = static_cast<int32_t>(std::lround(c.state.depth_range_min * 65535.0f));
    u.depth_range[1] = static_cast<int32_t>(std::lround(c.state.depth_range_max * 65535.0f));
    uint32_t clearZ = static_cast<uint32_t>(
        std::clamp(static_cast<int>(std::lround(c.clear.depth_value * 65535.0f)), 0, 65535));
    u.depth_range[2] = static_cast<int32_t>(clearZ);
    u.depth_range[3] = 0;
    uint32_t levelMode = c.state.tex_level_word & 3u;
    int detail = (levelMode == 1u || levelMode == 3u)
                     ? static_cast<int8_t>(c.state.tex_level_word >> 16)
                     : 0;
    bool linear = detail > 0 ? (c.state.tex_filter_word & 1u) != 0
                             : ((c.state.tex_filter_word >> 8) & 1u) != 0;
    u.sampler[0] = linear ? 1u : 0u;
    u.sampler[1] = 0u;
    u.sampler[2] = c.state.tex_wrap_u;
    u.sampler[3] = c.state.tex_wrap_v;
    u.tex_size[0] = texW;
    u.tex_size[1] = texH;
    u.tex_size[2] = scale;
    u.tex_size[3] = 0u;
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x)
            u.dither[y][x] = c.state.dither_matrix[y * 4 + x];
    u.copy[0] = c.copy.src_x;
    u.copy[1] = c.copy.src_y;
    u.copy[2] = c.copy.dst_x;
    u.copy[3] = c.copy.dst_y;
    u.copy2[0] = c.copy.width;
    u.copy2[1] = c.copy.height;
    u.copy2[2] = c.copy.flip_y ? 1u : 0u;
    u.copy2[3] = 0u;
    u.mask[0] = c.state.mask_rgb;
    u.mask[1] = c.state.mask_alpha;
    u.mask[2] = 0u;
    u.mask[3] = 0u;
    return u;
}

SdlGeBackend::Impl::Recon SdlGeBackend::Impl::reconstruct(const ge::Vertex &v) const {
    Recon r{};
    const float iw = 1.0f / v.w;
    r.x16 = static_cast<int32_t>(
        std::floor((v.x * iw + 1.0f) * (kLogicalW * 0.5f) * 16.0f + 0.5f));
    r.y16 = static_cast<int32_t>(
        std::floor((v.y * iw + 1.0f) * (kLogicalH * 0.5f) * 16.0f + 0.5f));
    r.z = static_cast<int32_t>(std::lround(v.z * iw * 65535.0f));
    return r;
}

bool SdlGeBackend::Impl::culledTri(const ge::GeState &s, const Recon &a, const Recon &b,
                                   const Recon &c) const {
    if (!s.cull_enable) return false;
    const int64_t area = static_cast<int64_t>(a.x16) * b.y16 -
                         static_cast<int64_t>(b.x16) * a.y16 +
                         static_cast<int64_t>(b.x16) * c.y16 -
                         static_cast<int64_t>(c.x16) * b.y16 +
                         static_cast<int64_t>(c.x16) * a.y16 -
                         static_cast<int64_t>(a.x16) * c.y16;
    const bool ccw = area < 0;
    const bool front = ccw == s.cull_front_ccw;
    return front == s.cull_front_face;
}

GpuVertex SdlGeBackend::Impl::makeVertex(const ge::Vertex &v, bool clampZ, int32_t clampedZ,
                                         bool clearMode) const {
    GpuVertex o{};
    o.pos[0] = v.x; o.pos[1] = v.y; o.pos[2] = v.z; o.pos[3] = v.w;
    o.color[0] = static_cast<float>(v.rgba & 0xFFu) / 255.0f;
    o.color[1] = static_cast<float>((v.rgba >> 8) & 0xFFu) / 255.0f;
    o.color[2] = static_cast<float>((v.rgba >> 16) & 0xFFu) / 255.0f;
    o.color[3] = static_cast<float>((v.rgba >> 24) & 0xFFu) / 255.0f;
    o.uvq[0] = v.u; o.uvq[1] = v.v; o.uvq[2] = v.q;
    o.fog = v.fog;
    if (clearMode && v.w != 0.0f && v.w > 0.0f) {
        float ndc = v.z / v.w;
        ndc = std::clamp(ndc, 0.0f, 1.0f);
        o.pos[2] = ndc * v.w;
    } else if (clampZ && v.w > 0.0f) {
        int32_t z = std::clamp(clampedZ, 0, 65535);
        o.pos[2] = (static_cast<float>(z) / 65535.0f) * v.w;
    }
    return o;
}

void SdlGeBackend::Impl::emitTriangle(Command &out, const ge::GeState &s, const ge::Vertex &a,
                                      const ge::Vertex &b, const ge::Vertex &c) const {
    const bool nearOk = a.w > 1e-5f && b.w > 1e-5f && c.w > 1e-5f;
    if (!s.clear_mode && nearOk) {
        const Recon ra = reconstruct(a), rb = reconstruct(b), rc = reconstruct(c);
        if (culledTri(s, ra, rb, rc)) return;
        bool clampA = false, clampB = false, clampC = false;
        auto check = [&](const Recon &r, bool &clamp) -> bool {
            if (r.z >= 0 && r.z <= 65535) return true;
            if (!s.depth_clamp_enable) return false;
            clamp = true;
            return true;
        };
        if (!check(ra, clampA) || !check(rb, clampB) || !check(rc, clampC)) return;
        out.vertices.push_back(makeVertex(a, clampA, ra.z, false));
        out.vertices.push_back(makeVertex(b, clampB, rb.z, false));
        out.vertices.push_back(makeVertex(c, clampC, rc.z, false));
        return;
    }
    out.vertices.push_back(makeVertex(a, false, 0, s.clear_mode));
    out.vertices.push_back(makeVertex(b, false, 0, s.clear_mode));
    out.vertices.push_back(makeVertex(c, false, 0, s.clear_mode));
}

bool SdlGeBackend::Impl::flushFrame() {
    std::lock_guard<std::mutex> lock(gpuMutex);
    if (commands.empty()) return true;
    struct Step {
        Command *c = nullptr;
        ImageResource *color = nullptr;
        ImageResource *depth = nullptr;
        ImageResource *tex = nullptr;
        uint32_t texW = 0, texH = 0;
        bool texActive = false;
        VkRect2D scissor{};
        size_t vtxFirst = 0, vtxCount = 0;
        uint32_t pidx = 3;
        GeUniforms uniforms{};
    };
    std::vector<Step> steps;
    steps.reserve(commands.size());
    ImageResource *color = ensureTarget(currentFbAddr);
    if (color == nullptr) return false;
    for (auto &c : commands) {
        Step st;
        st.c = &c;
        st.color = color;
        st.depth = ensureDepth(c.state);
        if (st.depth == nullptr) continue;
        if (c.kind == Command::Kind::Clear) {
            c.vertices.clear();
            GpuVertex a{};
            a.pos[0] = -1.0f; a.pos[1] = -1.0f; a.pos[2] = 0.0f; a.pos[3] = 1.0f; a.fog = 1.0f;
            c.vertices.push_back(a);
            a.pos[0] = 3.0f; a.pos[1] = -1.0f;
            c.vertices.push_back(a);
            a.pos[0] = -1.0f; a.pos[1] = 3.0f;
            c.vertices.push_back(a);
            st.tex = &whiteImage;
            st.texW = 1;
            st.texH = 1;
        } else if (c.kind == Command::Kind::Copy) {
            std::lock_guard<std::mutex> alock(assetMutex);
            auto it = textures.find(c.copy.src);
            if (it == textures.end()) continue;
            st.tex = it->second.get();
            st.texW = it->second->width;
            st.texH = it->second->height;
            c.vertices.clear();
            GpuVertex a{};
            a.pos[0] = -1.0f; a.pos[1] = -1.0f; a.pos[2] = 0.0f; a.pos[3] = 1.0f; a.fog = 1.0f;
            c.vertices.push_back(a);
            a.pos[0] = 3.0f; a.pos[1] = -1.0f;
            c.vertices.push_back(a);
            a.pos[0] = -1.0f; a.pos[1] = 3.0f;
            c.vertices.push_back(a);
        } else {
            st.tex = &whiteImage;
            st.texW = 1;
            st.texH = 1;
            if (c.state.texture_enable && c.state.texture != ge::kNoTexture) {
                std::lock_guard<std::mutex> alock(assetMutex);
                auto it = textures.find(c.state.texture);
                if (it != textures.end()) {
                    st.tex = it->second.get();
                    st.texW = it->second->width;
                    st.texH = it->second->height;
                    st.texActive = true;
                }
            }
        }
        if (c.vertices.empty()) continue;
        if (c.kind == Command::Kind::Copy) {
            st.scissor = {{0, 0}, {targetWidth, targetHeight}};
        } else {
            int x0 = std::clamp(c.state.scissor_x0, 0, static_cast<int>(kLogicalW)) * static_cast<int>(scale);
            int x1 = std::clamp(c.state.scissor_x1, 0, static_cast<int>(kLogicalW)) * static_cast<int>(scale);
            int y0 = std::clamp(c.state.scissor_y0, 0, static_cast<int>(kLogicalH)) * static_cast<int>(scale);
            int y1 = std::clamp(c.state.scissor_y1, 0, static_cast<int>(kLogicalH)) * static_cast<int>(scale);
            if (x1 <= x0 || y1 <= y0) continue;
            st.scissor = {{x0, y0}, {static_cast<uint32_t>(x1 - x0), static_cast<uint32_t>(y1 - y0)}};
        }
        if (c.kind == Command::Kind::Draw) {
            if (c.prim == ge::Primitive::Points) st.pidx = 0;
            else if (c.prim == ge::Primitive::Lines) st.pidx = 1;
            else if (c.prim == ge::Primitive::LineStrip) st.pidx = 2;
            else st.pidx = 3;
        } else {
            st.pidx = 3;
        }
        st.uniforms = buildUniforms(c, st.texW, st.texH, st.texActive);
        steps.push_back(st);
    }
    if (steps.empty()) {
        commands.clear();
        return true;
    }
    size_t totalVerts = 0;
    for (auto &st : steps) {
        st.vtxFirst = totalVerts;
        st.vtxCount = st.c->vertices.size();
        totalVerts += st.vtxCount;
    }
    VkDeviceSize vbBytes = std::max<size_t>(totalVerts, 1) * sizeof(GpuVertex);
    VkBuffer vb = VK_NULL_HANDLE;
    VkDeviceMemory vbmem = VK_NULL_HANDLE;
    if (!createBuffer(vbBytes, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, vb, vbmem)) return false;
    void *vtxPtr = nullptr;
    if (MapMemory(device, vbmem, 0, vbBytes, 0, &vtxPtr) != VK_SUCCESS) {
        destroyBuffer(vb, vbmem);
        return false;
    }
    size_t cursor = 0;
    for (auto &st : steps) {
        if (!st.c->vertices.empty()) {
            std::memcpy(static_cast<uint8_t *>(vtxPtr) + cursor * sizeof(GpuVertex),
                        st.c->vertices.data(), st.c->vertices.size() * sizeof(GpuVertex));
            cursor += st.c->vertices.size();
        }
    }
    UnmapMemory(device, vbmem);
    const VkDeviceSize uboStride = 512;
    VkBuffer ubo = VK_NULL_HANDLE;
    VkDeviceMemory ubomem = VK_NULL_HANDLE;
    if (!createBuffer(steps.size() * uboStride, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, ubo, ubomem)) {
        destroyBuffer(vb, vbmem);
        return false;
    }
    uint8_t *uboPtr = nullptr;
    if (MapMemory(device, ubomem, 0, steps.size() * uboStride, 0, reinterpret_cast<void **>(&uboPtr)) != VK_SUCCESS) {
        destroyBuffer(ubo, ubomem);
        destroyBuffer(vb, vbmem);
        return false;
    }
    for (size_t i = 0; i < steps.size(); ++i)
        std::memcpy(uboPtr + i * uboStride, &steps[i].uniforms, sizeof(GeUniforms));
    UnmapMemory(device, ubomem);
    if (!beginCommand()) {
        destroyBuffer(ubo, ubomem);
        destroyBuffer(vb, vbmem);
        return false;
    }
    ResetDescriptorPool(device, descriptorPool, 0);
    bool ok = true;
    for (size_t ci = 0; ci < steps.size(); ++ci) {
        Step &st = steps[ci];
        Command &cmdData = *st.c;
        if (fetchPath) {
            prepareFetchTargets(st.color, st.depth);
            memoryBarrierAll();
        } else {
            prepareFallbackSnapshots(st.color, st.depth);
        }
        VkDescriptorSetAllocateInfo dalloc{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
        dalloc.descriptorPool = descriptorPool;
        dalloc.descriptorSetCount = 1;
        dalloc.pSetLayouts = fetchPath ? &geFetchSetLayout : &geSetLayout;
        VkDescriptorSet ds = VK_NULL_HANDLE;
        if (AllocateDescriptorSets(device, &dalloc, &ds) != VK_SUCCESS) { ok = false; break; }
        VkDescriptorBufferInfo bi{ubo, ci * uboStride, sizeof(GeUniforms)};
        VkDescriptorImageInfo img[3]{};
        if (fetchPath) {
            img[0].imageView = st.color->view;
            img[0].imageLayout = VK_IMAGE_LAYOUT_GENERAL;
            img[1].imageView = st.depth->view;
            img[1].imageLayout = VK_IMAGE_LAYOUT_GENERAL;
            img[2].sampler = samplerNearest;
            img[2].imageView = st.tex ? st.tex->view : whiteImage.view;
            img[2].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        } else {
            img[0].sampler = samplerNearest;
            img[0].imageView = snapColor.view;
            img[0].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            img[1].sampler = samplerNearest;
            img[1].imageView = snapDepth.view;
            img[1].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            img[2].sampler = samplerNearest;
            img[2].imageView = st.tex ? st.tex->view : whiteImage.view;
            img[2].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        }
        VkWriteDescriptorSet w[4]{};
        for (int k = 0; k < 4; ++k) {
            w[k].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            w[k].dstSet = ds;
            w[k].dstBinding = static_cast<uint32_t>(k);
            w[k].descriptorCount = 1;
        }
        if (fetchPath) {
            w[0].descriptorType = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT;
            w[0].pImageInfo = &img[0];
            w[1].descriptorType = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT;
            w[1].pImageInfo = &img[1];
        } else {
            w[0].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            w[0].pImageInfo = &img[0];
            w[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            w[1].pImageInfo = &img[1];
        }
        w[2].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        w[2].pImageInfo = &img[2];
        w[3].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        w[3].pBufferInfo = &bi;
        UpdateDescriptorSets(device, 4, w, 0, nullptr);
        VkFramebuffer fb = getFramebuffer(st.color, st.depth, fetchPath);
        if (fb == VK_NULL_HANDLE) { ok = false; break; }
        VkRenderPassBeginInfo rp{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
        rp.renderPass = fetchPath ? geFetchRenderPass : geRenderPass;
        rp.framebuffer = fb;
        rp.renderArea = {{0, 0}, {targetWidth, targetHeight}};
        CmdBeginRenderPass(cmd, &rp, VK_SUBPASS_CONTENTS_INLINE);
        VkViewport vpv{0.0f, 0.0f, static_cast<float>(targetWidth),
                       static_cast<float>(targetHeight), 0.0f, 1.0f};
        CmdSetViewport(cmd, 0, 1, &vpv);
        CmdSetScissor(cmd, 0, 1, &st.scissor);
        VkPipeline pipe = fetchPath ? geFetchPipelines[st.pidx] : gePipelines[st.pidx];
        CmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
        CmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS,
                              fetchPath ? geFetchPipelineLayout : gePipelineLayout, 0, 1, &ds, 0,
                              nullptr);
        VkDeviceSize vtxOff = static_cast<VkDeviceSize>(st.vtxFirst * sizeof(GpuVertex));
        CmdBindVertexBuffers(cmd, 0, 1, &vb, &vtxOff);
        CmdDraw(cmd, static_cast<uint32_t>(st.vtxCount), 1, 0, 0);
        CmdEndRenderPass(cmd);
    }
    bool done = ok && endCommandAndWait();
    destroyBuffer(ubo, ubomem);
    destroyBuffer(vb, vbmem);
    commands.clear();
    return done;
}

bool SdlGeBackend::Impl::createSwapchain() {
    if (surface == VK_NULL_HANDLE || window == nullptr || CreateSwapchainKHR == nullptr) return false;
    if (swapchain != VK_NULL_HANDLE) DeviceWaitIdle(device);  // its last picture may still be on its way
    destroySwapchain();
    VkSurfaceCapabilitiesKHR caps{};
    if (GetPhysicalDeviceSurfaceCapabilitiesKHR(physical, surface, &caps) != VK_SUCCESS) return false;
    const auto sized = [](VkExtent2D e) { return WindowSize{e.width, e.height}; };
    const WindowSize drawable = window->drawable_size();
    const WindowSize size = swapchain_size(sized(caps.currentExtent), sized(caps.minImageExtent), sized(caps.maxImageExtent), drawable);
    if (size.width == 0) return false;  // minimised: tried again with the next picture
    swapchainFor = caps.currentExtent.width == UINT32_MAX ? drawable : WindowSize{};
    uint32_t fmtCount = 0;
    if (GetPhysicalDeviceSurfaceFormatsKHR(physical, surface, &fmtCount, nullptr) != VK_SUCCESS || fmtCount == 0)
        return false;
    std::vector<VkSurfaceFormatKHR> formats(fmtCount);
    GetPhysicalDeviceSurfaceFormatsKHR(physical, surface, &fmtCount, formats.data());
    VkSurfaceFormatKHR chosen = formats[0];
    for (const auto &f : formats) {
        if ((f.format == VK_FORMAT_B8G8R8A8_UNORM || f.format == VK_FORMAT_R8G8B8A8_UNORM) &&
            f.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) { chosen = f; break; }
    }
    uint32_t modeCount = 0;
    if (GetPhysicalDeviceSurfacePresentModesKHR(physical, surface, &modeCount, nullptr) != VK_SUCCESS || modeCount == 0)
        return false;
    std::vector<VkPresentModeKHR> modes(modeCount);
    GetPhysicalDeviceSurfacePresentModesKHR(physical, surface, &modeCount, modes.data());
    VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR;
    if (!options.vsync)
        for (VkPresentModeKHR wanted : {VK_PRESENT_MODE_IMMEDIATE_KHR, VK_PRESENT_MODE_MAILBOX_KHR})
            if (std::find(modes.begin(), modes.end(), wanted) != modes.end()) {
                presentMode = wanted;
                break;
            }
    const VkExtent2D extent{size.width, size.height};
    uint32_t imageCount = caps.minImageCount + 1;
    if (caps.maxImageCount > 0 && imageCount > caps.maxImageCount) imageCount = caps.maxImageCount;
    VkCompositeAlphaFlagBitsKHR alpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    if ((caps.supportedCompositeAlpha & alpha) == 0) {
        if (caps.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR)
            alpha = VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR;
    }
    VkSwapchainCreateInfoKHR ci{VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
    ci.surface = surface;
    ci.minImageCount = imageCount;
    ci.imageFormat = chosen.format;
    ci.imageColorSpace = chosen.colorSpace;
    ci.imageExtent = extent;
    ci.imageArrayLayers = 1;
    ci.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    ci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ci.preTransform = caps.currentTransform;
    ci.compositeAlpha = alpha;
    ci.presentMode = presentMode;
    ci.clipped = VK_TRUE;
    if (CreateSwapchainKHR(device, &ci, nullptr, &swapchain) != VK_SUCCESS) return false;
    swapchainFormat = chosen.format;
    swapchainExtent = extent;
    uint32_t count = 0;
    if (GetSwapchainImagesKHR(device, swapchain, &count, nullptr) != VK_SUCCESS || count == 0) {
        destroySwapchain();
        return false;
    }
    swapchainImages.resize(count);
    GetSwapchainImagesKHR(device, swapchain, &count, swapchainImages.data());
    swapchainViews.assign(count, VK_NULL_HANDLE);
    for (uint32_t i = 0; i < count; ++i) {
        VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        vi.image = swapchainImages[i];
        vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vi.format = swapchainFormat;
        vi.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        vi.subresourceRange.levelCount = 1;
        vi.subresourceRange.layerCount = 1;
        if (CreateImageView(device, &vi, nullptr, &swapchainViews[i]) != VK_SUCCESS) {
            destroySwapchain();
            return false;
        }
    }
    return true;
}

void SdlGeBackend::Impl::destroySwapchain() {
    for (VkImageView v : swapchainViews)
        if (v != VK_NULL_HANDLE) DestroyImageView(device, v, nullptr);
    swapchainViews.clear();
    swapchainImages.clear();
    if (swapchain != VK_NULL_HANDLE) {
        DestroySwapchainKHR(device, swapchain, nullptr);
        swapchain = VK_NULL_HANDLE;
    }
    swapchainFormat = VK_FORMAT_UNDEFINED;
    swapchainExtent = {0, 0};
}

bool SdlGeBackend::Impl::presentImpl(uint32_t dispAddr, uint32_t dispStride, ge::PixelFormat format) {
    (void)dispStride;
    (void)format;
    if (!initialized || sdlWindow == nullptr || surface == VK_NULL_HANDLE) return false;
    if (!flushFrame()) return false;
    std::lock_guard<std::mutex> lock(gpuMutex);
    if ((swapchain == VK_NULL_HANDLE || windowResized()) && !createSwapchain()) return false;
    ImageResource *target = nullptr;
    {
        std::lock_guard<std::mutex> alock(assetMutex);
        auto it = targets.find(canonical(dispAddr));
        if (it != targets.end()) target = it->second.get();
    }
    if (target == nullptr) return false;
    uint32_t index = 0;
    ResetFences(device, 1, &acquireFence);
    VkResult r = AcquireNextImageKHR(device, swapchain, UINT64_MAX, VK_NULL_HANDLE, acquireFence, &index);
    if (r == VK_ERROR_OUT_OF_DATE_KHR) {
        if (!createSwapchain()) return false;
        ResetFences(device, 1, &acquireFence);
        r = AcquireNextImageKHR(device, swapchain, UINT64_MAX, VK_NULL_HANDLE, acquireFence, &index);
    }
    if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) return false;
    if (WaitForFences(device, 1, &acquireFence, VK_TRUE, UINT64_MAX) != VK_SUCCESS) return false;
    if (!beginCommand()) return false;
    barrier(target->image, VK_IMAGE_ASPECT_COLOR_BIT, target->layout, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    target->layout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    barrier(swapchainImages[index], VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    const Rect rect = fit_rect(targetWidth, targetHeight, swapchainExtent.width, swapchainExtent.height,
                               window->options().integer_scale);
    if (rect.w <= 0 || rect.h <= 0) { endCommandAndWait(); return false; }
    VkImageBlit blit{};
    blit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    blit.srcOffsets[0] = {0, 0, 0};
    blit.srcOffsets[1] = {static_cast<int32_t>(targetWidth), static_cast<int32_t>(targetHeight), 1};
    blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    blit.dstOffsets[0] = {rect.x, rect.y, 0};
    blit.dstOffsets[1] = {rect.x + rect.w, rect.y + rect.h, 1};
    VkFilter filter = window->options().integer_scale ? VK_FILTER_NEAREST : VK_FILTER_LINEAR;
    CmdBlitImage(cmd, target->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, swapchainImages[index],
                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit, filter);
    barrier(target->image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, renderLayout());
    target->layout = renderLayout();
    barrier(swapchainImages[index], VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    if (!endCommandAndWait()) return false;
    VkPresentInfoKHR pi{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    pi.swapchainCount = 1;
    pi.pSwapchains = &swapchain;
    pi.pImageIndices = &index;
    VkResult pr = QueuePresentKHR(queue, &pi);
    if (pr == VK_ERROR_OUT_OF_DATE_KHR || pr == VK_SUBOPTIMAL_KHR) {
        if (pr == VK_ERROR_OUT_OF_DATE_KHR) {
            std::lock_guard<std::mutex> alock(assetMutex);
            createSwapchain();
        }
    }
    return pr == VK_SUCCESS || pr == VK_SUBOPTIMAL_KHR;
}

bool SdlGeBackend::Impl::presentSoftrasterImpl(const uint32_t *pixels, uint32_t width, uint32_t height) {
    if (!initialized || sdlWindow == nullptr || surface == VK_NULL_HANDLE ||
        pixels == nullptr || width == 0 || height == 0) return false;
    std::lock_guard<std::mutex> lock(gpuMutex);
    if ((swapchain == VK_NULL_HANDLE || windowResized()) && !createSwapchain()) return false;
    VkDeviceSize bytes = static_cast<VkDeviceSize>(width) * height * 4u;
    VkBuffer staging = VK_NULL_HANDLE;
    VkDeviceMemory stagingMem = VK_NULL_HANDLE;
    if (!createBuffer(bytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, staging, stagingMem)) return false;
    void *ptr = nullptr;
    if (MapMemory(device, stagingMem, 0, bytes, 0, &ptr) != VK_SUCCESS) {
        destroyBuffer(staging, stagingMem);
        return false;
    }
    std::memcpy(ptr, pixels, static_cast<size_t>(bytes));
    UnmapMemory(device, stagingMem);
    ImageResource cpuImg;
    if (!createImageResource(width, height, VK_FORMAT_R8G8B8A8_UNORM,
                             VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
                             VK_IMAGE_ASPECT_COLOR_BIT, cpuImg)) {
        destroyBuffer(staging, stagingMem);
        return false;
    }
    uint32_t index = 0;
    ResetFences(device, 1, &acquireFence);
    VkResult r = AcquireNextImageKHR(device, swapchain, UINT64_MAX, VK_NULL_HANDLE, acquireFence, &index);
    if (r == VK_ERROR_OUT_OF_DATE_KHR) {
        if (!createSwapchain()) { destroyResource(cpuImg); destroyBuffer(staging, stagingMem); return false; }
        ResetFences(device, 1, &acquireFence);
        r = AcquireNextImageKHR(device, swapchain, UINT64_MAX, VK_NULL_HANDLE, acquireFence, &index);
    }
    bool ok = (r == VK_SUCCESS || r == VK_SUBOPTIMAL_KHR) &&
              WaitForFences(device, 1, &acquireFence, VK_TRUE, UINT64_MAX) == VK_SUCCESS &&
              beginCommand();
    if (ok) {
        barrier(cpuImg.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        cpuImg.layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        VkBufferImageCopy region{};
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.layerCount = 1;
        region.imageExtent = {width, height, 1};
        CmdCopyBufferToImage(cmd, staging, cpuImg.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
        barrier(cpuImg.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        cpuImg.layout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        barrier(swapchainImages[index], VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        const Rect rect = fit_rect(width, height, swapchainExtent.width, swapchainExtent.height,
                                   window->options().integer_scale);
        if (rect.w <= 0 || rect.h <= 0) {
            ok = false;
        } else {
            VkImageBlit blit{};
            blit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            blit.srcOffsets[0] = {0, 0, 0};
            blit.srcOffsets[1] = {static_cast<int32_t>(width), static_cast<int32_t>(height), 1};
            blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            blit.dstOffsets[0] = {rect.x, rect.y, 0};
            blit.dstOffsets[1] = {rect.x + rect.w, rect.y + rect.h, 1};
            VkFilter filter = window->options().integer_scale ? VK_FILTER_NEAREST : VK_FILTER_LINEAR;
            CmdBlitImage(cmd, cpuImg.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, swapchainImages[index],
                         VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit, filter);
            barrier(swapchainImages[index], VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                    VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
        }
    }
    if (ok) ok = endCommandAndWait();
    else if (cmd != VK_NULL_HANDLE) {
        EndCommandBuffer(cmd);
        FreeCommandBuffers(device, commandPool, 1, &cmd);
        cmd = VK_NULL_HANDLE;
    }
    destroyResource(cpuImg);
    destroyBuffer(staging, stagingMem);
    if (!ok) return false;
    VkPresentInfoKHR pi{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    pi.swapchainCount = 1;
    pi.pSwapchains = &swapchain;
    pi.pImageIndices = &index;
    VkResult pr = QueuePresentKHR(queue, &pi);
    if (pr == VK_ERROR_OUT_OF_DATE_KHR) createSwapchain();
    return pr == VK_SUCCESS || pr == VK_SUBOPTIMAL_KHR;
}

bool SdlGeBackend::Impl::readTargetImpl(uint32_t addr, std::vector<uint8_t> &rgba, uint32_t &width,
                                        uint32_t &height) {
    std::lock_guard<std::mutex> lock(gpuMutex);
    ImageResource *target = ensureTarget(addr);
    if (target == nullptr) return false;
    if (!target->initialized) {
        if (!beginCommand()) return false;
        initResourceZero(*target);
        barrier(target->image, VK_IMAGE_ASPECT_COLOR_BIT, target->layout, renderLayout());
        target->layout = renderLayout();
        if (!endCommandAndWait()) return false;
    }
    VkDeviceSize bytes = static_cast<VkDeviceSize>(targetWidth) * targetHeight * 4u;
    VkBuffer staging = VK_NULL_HANDLE;
    VkDeviceMemory stagingMem = VK_NULL_HANDLE;
    if (!createBuffer(bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT, staging, stagingMem)) return false;
    if (!beginCommand()) {
        destroyBuffer(staging, stagingMem);
        return false;
    }
    barrier(target->image, VK_IMAGE_ASPECT_COLOR_BIT, target->layout, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    target->layout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    VkBufferImageCopy region{};
    region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    region.imageSubresource.layerCount = 1;
    region.imageExtent = {targetWidth, targetHeight, 1};
    CmdCopyImageToBuffer(cmd, target->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, staging, 1, &region);
    barrier(target->image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, renderLayout());
    target->layout = renderLayout();
    bool ok = endCommandAndWait();
    if (ok) {
        void *ptr = nullptr;
        if (MapMemory(device, stagingMem, 0, bytes, 0, &ptr) != VK_SUCCESS) {
            ok = false;
        } else {
            rgba.resize(static_cast<size_t>(bytes));
            std::memcpy(rgba.data(), ptr, static_cast<size_t>(bytes));
            UnmapMemory(device, stagingMem);
            width = targetWidth;
            height = targetHeight;
        }
    }
    destroyBuffer(staging, stagingMem);
    return ok;
}

void SdlGeBackend::Impl::releaseTextures() {
    std::lock_guard<std::mutex> alock(assetMutex);
    for (auto &kv : textures) destroyResource(*kv.second);
    textures.clear();
}

void SdlGeBackend::Impl::shutdownImpl() {
    std::lock_guard<std::mutex> lock(gpuMutex);
    if (device != VK_NULL_HANDLE) {
        QueueWaitIdle(queue);
        for (auto &kv : framebuffers) DestroyFramebuffer(device, kv.second, nullptr);
        framebuffers.clear();
        for (auto &kv : fetchFramebuffers) DestroyFramebuffer(device, kv.second, nullptr);
        fetchFramebuffers.clear();
        for (VkPipeline p : gePipelines) if (p != VK_NULL_HANDLE) DestroyPipeline(device, p, nullptr);
        for (VkPipeline p : geFetchPipelines) if (p != VK_NULL_HANDLE) DestroyPipeline(device, p, nullptr);
        for (VkPipeline &p : gePipelines) p = VK_NULL_HANDLE;
        for (VkPipeline &p : geFetchPipelines) p = VK_NULL_HANDLE;
        if (geFetchPipelineLayout != VK_NULL_HANDLE) DestroyPipelineLayout(device, geFetchPipelineLayout, nullptr);
        if (gePipelineLayout != VK_NULL_HANDLE) DestroyPipelineLayout(device, gePipelineLayout, nullptr);
        geFetchPipelineLayout = gePipelineLayout = VK_NULL_HANDLE;
        if (geFetchSetLayout != VK_NULL_HANDLE) DestroyDescriptorSetLayout(device, geFetchSetLayout, nullptr);
        if (geSetLayout != VK_NULL_HANDLE) DestroyDescriptorSetLayout(device, geSetLayout, nullptr);
        geFetchSetLayout = geSetLayout = VK_NULL_HANDLE;
        if (geFetchRenderPass != VK_NULL_HANDLE) DestroyRenderPass(device, geFetchRenderPass, nullptr);
        if (geRenderPass != VK_NULL_HANDLE) DestroyRenderPass(device, geRenderPass, nullptr);
        geFetchRenderPass = geRenderPass = VK_NULL_HANDLE;
        for (auto &kv : targets) destroyResource(*kv.second);
        targets.clear();
        for (auto &kv : depths) destroyResource(*kv.second);
        depths.clear();
        releaseTextures();
        destroyResource(snapColor);
        destroyResource(snapDepth);
        destroyResource(whiteImage);
        if (samplerLinear != VK_NULL_HANDLE) DestroySampler(device, samplerLinear, nullptr);
        if (samplerNearest != VK_NULL_HANDLE) DestroySampler(device, samplerNearest, nullptr);
        samplerLinear = samplerNearest = VK_NULL_HANDLE;
        if (descriptorPool != VK_NULL_HANDLE) DestroyDescriptorPool(device, descriptorPool, nullptr);
        descriptorPool = VK_NULL_HANDLE;
        if (commandPool != VK_NULL_HANDLE) DestroyCommandPool(device, commandPool, nullptr);
        commandPool = VK_NULL_HANDLE;
        if (acquireFence != VK_NULL_HANDLE) DestroyFence(device, acquireFence, nullptr);
        acquireFence = VK_NULL_HANDLE;
        destroySwapchain();
        DeviceWaitIdle(device);
        DestroyDevice(device, nullptr);
        device = VK_NULL_HANDLE;
    }
    if (surface != VK_NULL_HANDLE && DestroySurfaceKHR != nullptr) {
        DestroySurfaceKHR(instance, surface, nullptr);
        surface = VK_NULL_HANDLE;
    }
    if (instance != VK_NULL_HANDLE) {
        DestroyInstance(instance, nullptr);
        instance = VK_NULL_HANDLE;
    }
    initialized = false;
    frameActive = false;
    commands.clear();
}

// ---- SdlGeBackend public API ------------------------------------------------

SdlGeBackend::SdlGeBackend() : impl_(std::make_unique<Impl>()) {}
SdlGeBackend::~SdlGeBackend() { shutdown(); }

bool SdlGeBackend::init(Window *window, const BackendOptions &options) {
    if (impl_->initialized) shutdown();
    impl_->window = window;
    impl_->options = options;
    impl_->sdlWindow = window ? window->handle() : nullptr;
    impl_->scale = std::clamp(options.internal_scale ? options.internal_scale : 1u, 1u, 8u);
    impl_->targetWidth = kLogicalW * impl_->scale;
    impl_->targetHeight = kLogicalH * impl_->scale;
    if (!impl_->loadApi(nullptr)) return false;
    if (!impl_->createDevice()) { impl_->shutdownImpl(); return false; }
    if (!impl_->createResources()) { impl_->shutdownImpl(); return false; }
    impl_->initialized = true;
    return true;
}

void SdlGeBackend::shutdown() {
    if (impl_) impl_->shutdownImpl();
}

bool SdlGeBackend::ready() const { return impl_->initialized; }

uint32_t SdlGeBackend::internal_width() const { return impl_->targetWidth; }
uint32_t SdlGeBackend::internal_height() const { return impl_->targetHeight; }

const char *SdlGeBackend::framebuffer_read_path() const {
    return impl_->fetchPath ? "rasterization_order_attachment_access" : "copy_to_texture_fallback";
}

void SdlGeBackend::set_display_target(uint32_t disp_addr) {
    impl_->displayTarget.store(canonical(disp_addr), std::memory_order_relaxed);
}

void SdlGeBackend::set_skip_display_frame(bool skip) {
    impl_->skipDisplayFrame.store(skip, std::memory_order_relaxed);
}

void SdlGeBackend::begin_frame(uint32_t fb_addr, uint32_t fb_stride, ge::PixelFormat format) {
    (void)fb_stride;
    if (!impl_->commands.empty()) impl_->flushFrame();
    impl_->currentFbAddr = fb_addr;
    impl_->currentFormat = format;
    impl_->frameActive = true;
}

void SdlGeBackend::end_frame() {
    impl_->flushFrame();
    impl_->frameActive = false;
}

void SdlGeBackend::set_state(const ge::GeState &state) { impl_->lastState = state; }

ge::TextureHandle SdlGeBackend::upload_texture(const ge::TextureUpload &tex) {
    if (tex.levels == nullptr || tex.level_count == 0) return ge::kNoTexture;
    const ge::TextureLevel &l = tex.levels[0];
    if (l.rgba8 == nullptr || l.width == 0 || l.height == 0) return ge::kNoTexture;
    uint64_t handle = 0;
    if (!impl_->createTexture(l.rgba8, l.width, l.height, handle)) return ge::kNoTexture;
    return static_cast<ge::TextureHandle>(handle);
}

void SdlGeBackend::release_texture(ge::TextureHandle handle) {
    if (!impl_->commands.empty()) impl_->flushFrame();
    std::lock_guard<std::mutex> lock(impl_->gpuMutex);
    std::lock_guard<std::mutex> alock(impl_->assetMutex);
    auto it = impl_->textures.find(handle);
    if (it == impl_->textures.end()) return;
    impl_->destroyResource(*it->second);
    impl_->textures.erase(it);
}

void SdlGeBackend::draw(ge::Primitive prim, const ge::Vertex *vertices, uint32_t count) {
    if (vertices == nullptr || count == 0) return;
    if (impl_->skipDisplayFrame.load(std::memory_order_relaxed) &&
        impl_->displayTarget.load(std::memory_order_relaxed) != 0 &&
        canonical(impl_->currentFbAddr) == impl_->displayTarget.load(std::memory_order_relaxed))
        return;
    Impl::Command cmd;
    cmd.kind = Impl::Command::Kind::Draw;
    cmd.state = impl_->lastState;
    auto emitV = [&](const ge::Vertex &v) { cmd.vertices.push_back(impl_->makeVertex(v, false, 0, false)); };
    switch (prim) {
    case ge::Primitive::Triangles:
        for (uint32_t i = 0; i + 2 < count; i += 3)
            impl_->emitTriangle(cmd, cmd.state, vertices[i], vertices[i + 1], vertices[i + 2]);
        cmd.prim = ge::Primitive::Triangles;
        break;
    case ge::Primitive::TriangleStrip:
        for (uint32_t i = 2; i < count; ++i) {
            if (i & 1u) impl_->emitTriangle(cmd, cmd.state, vertices[i - 1], vertices[i - 2], vertices[i]);
            else impl_->emitTriangle(cmd, cmd.state, vertices[i - 2], vertices[i - 1], vertices[i]);
        }
        cmd.prim = ge::Primitive::Triangles;
        break;
    case ge::Primitive::TriangleFan:
        for (uint32_t i = 2; i < count; ++i)
            impl_->emitTriangle(cmd, cmd.state, vertices[0], vertices[i - 1], vertices[i]);
        cmd.prim = ge::Primitive::Triangles;
        break;
    case ge::Primitive::Sprites: {
        for (uint32_t i = 0; i + 1 < count; i += 2) {
            const ge::Vertex &a = vertices[i];
            const ge::Vertex &b = vertices[i + 1];
            const float iwa = a.w != 0.0f ? 1.0f / a.w : 1.0f;
            const float iwb = b.w != 0.0f ? 1.0f / b.w : 1.0f;
            const float ax = a.x * iwa, ay = a.y * iwa, bx = b.x * iwb, by = b.y * iwb;
            const float ua = a.q != 0.0f ? a.u / a.q : 0.0f;
            const float va = a.q != 0.0f ? a.v / a.q : 0.0f;
            const float ub = b.q != 0.0f ? b.u / b.q : 0.0f;
            const float vb = b.q != 0.0f ? b.v / b.q : 0.0f;
            ge::Vertex c = b;
            c.z = b.z * iwb;
            c.w = 1.0f;
            c.q = 1.0f;
            ge::Vertex p00 = c, p10 = c, p11 = c, p01 = c;
            p00.x = ax; p00.y = ay; p00.u = ua; p00.v = va;
            p10.x = bx; p10.y = ay; p10.u = ub; p10.v = va;
            p11.x = bx; p11.y = by; p11.u = ub; p11.v = vb;
            p01.x = ax; p01.y = by; p01.u = ua; p01.v = vb;
            ge::GeState spriteState = cmd.state;
            spriteState.cull_enable = false;
            impl_->emitTriangle(cmd, spriteState, p00, p10, p11);
            impl_->emitTriangle(cmd, spriteState, p00, p11, p01);
        }
        cmd.prim = ge::Primitive::Triangles;
        break;
    }
    case ge::Primitive::Points:
        for (uint32_t i = 0; i < count; ++i) emitV(vertices[i]);
        cmd.prim = ge::Primitive::Points;
        break;
    case ge::Primitive::Lines:
        for (uint32_t i = 0; i < count; ++i) emitV(vertices[i]);
        cmd.prim = ge::Primitive::Lines;
        break;
    case ge::Primitive::LineStrip:
        for (uint32_t i = 0; i < count; ++i) emitV(vertices[i]);
        cmd.prim = ge::Primitive::LineStrip;
        break;
    }
    if (!cmd.vertices.empty()) impl_->commands.push_back(std::move(cmd));
}

void SdlGeBackend::clear(const ge::ClearDesc &desc) {
    if (impl_->skipDisplayFrame.load(std::memory_order_relaxed) &&
        impl_->displayTarget.load(std::memory_order_relaxed) != 0 &&
        canonical(impl_->currentFbAddr) == impl_->displayTarget.load(std::memory_order_relaxed))
        return;
    Impl::Command cmd;
    cmd.kind = Impl::Command::Kind::Clear;
    cmd.state = impl_->lastState;
    cmd.clear = desc;
    impl_->commands.push_back(std::move(cmd));
}

void SdlGeBackend::copy(const ge::CopyDesc &desc) {
    if (impl_->skipDisplayFrame.load(std::memory_order_relaxed) &&
        impl_->displayTarget.load(std::memory_order_relaxed) != 0 &&
        canonical(impl_->currentFbAddr) == impl_->displayTarget.load(std::memory_order_relaxed))
        return;
    Impl::Command cmd;
    cmd.kind = Impl::Command::Kind::Copy;
    cmd.state = impl_->lastState;
    cmd.copy = desc;
    impl_->commands.push_back(std::move(cmd));
}

void SdlGeBackend::present(uint32_t disp_addr, uint32_t disp_stride, ge::PixelFormat format) {
    if (impl_->skipDisplayFrame.load(std::memory_order_relaxed)) return;
    impl_->presentImpl(disp_addr, disp_stride, format);
}

WindowSize SdlGeBackend::swapchain_extent() const {
    std::lock_guard<std::mutex> lock(impl_->gpuMutex);
    return {impl_->swapchainExtent.width, impl_->swapchainExtent.height};
}

bool SdlGeBackend::present_softraster(const uint32_t *rgba8888, uint32_t width, uint32_t height) {
    if (impl_->skipDisplayFrame.load(std::memory_order_relaxed)) return true;
    return impl_->presentSoftrasterImpl(rgba8888, width, height);
}

bool SdlGeBackend::read_target(uint32_t fb_addr, std::vector<uint8_t> &rgba, uint32_t &width,
                               uint32_t &height) {
    if (!impl_->flushFrame()) return false;
    return impl_->readTargetImpl(fb_addr, rgba, width, height);
}

} // namespace gt::platform
