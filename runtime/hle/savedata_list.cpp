#include "hle/savedata_list.hpp"

namespace gt::hle::savedata {
namespace {
constexpr std::uint32_t kUp = 0x10u, kRight = 0x20u, kDown = 0x40u, kLeft = 0x80u;
}

bool SaveList::step(std::uint32_t buttons) {
    buttons &= kUp | kRight | kDown | kLeft | accept | back;
    const std::uint32_t pressed = buttons & ~held;
    held = buttons;
    if (decided) return buttons == 0u;
    const auto decide = [&](bool ok) { decided = true, confirmed = ok; };
    switch (page) {
    case Page::List:
        if ((pressed & kUp) != 0u && cursor > 0u) --cursor;
        else if ((pressed & kDown) != 0u && cursor + 1u < slots.size()) ++cursor;
        else if ((pressed & back) != 0u) decide(false);
        else if ((pressed & accept) != 0u && !slots.empty()) {
            if (saving && slots[cursor].used) page = Page::Overwrite, yes = false;
            else decide(true);
        }
        break;
    case Page::Overwrite:
        if ((pressed & (kUp | kRight | kDown | kLeft)) != 0u) yes = !yes;
        else if ((pressed & accept) != 0u && yes) decide(true);
        else if ((pressed & (accept | back)) != 0u) page = Page::List;
        break;
    case Page::NoData:
        if ((pressed & (accept | back)) != 0u) decide(false);
        break;
    }
    return decided && buttons == 0u;
}

}  // namespace gt::hle::savedata
