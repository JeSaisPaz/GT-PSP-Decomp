// The size a window's swapchain is made with, for both renderers. MIT licensed; own code.
#pragma once

#include "platform/window.hpp"

#include <algorithm>
#include <cstdint>

namespace gt::platform {

// From the surface's capabilities (current, least and most extent) and the window's drawable size. A surface without a
// size of its own (Wayland: current.width is UINT32_MAX) takes the window's. 0x0: there is nothing to show into (a
// minimised window on Windows), and no swapchain may be made.
inline WindowSize swapchain_size(WindowSize current, WindowSize least, WindowSize most, WindowSize window) {
    if (current.width != UINT32_MAX) return current.width != 0 && current.height != 0 ? current : WindowSize{};
    if (window.width == 0 || window.height == 0) return {};
    return {std::clamp(window.width, least.width, most.width), std::clamp(window.height, least.height, most.height)};
}

} // namespace gt::platform
