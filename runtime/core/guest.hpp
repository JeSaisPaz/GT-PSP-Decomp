// GT native runtime: shared guest-memory view for modules (M2 contract).
// MIT licensed; see THIRD_PARTY.md / LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace gt {

struct GuestView {
    uint8_t* ram;
    uint32_t ram_size;   // ram[0] = 0x08000000
    uint8_t* vram;
    uint32_t vram_size;  // vram[0] = 0x04000000, 2 MiB, mirrored x4

    // Addresses are canonicalised with (& 0x1FFFFFFF). Returns nullptr if the
    // requested range lies outside RAM/VRAM (a VRAM access must not cross the
    // 2 MiB physical end; mirrors select the same physical bytes).
    uint8_t* ptr(uint32_t addr, uint32_t len = 1) const {
        const uint32_t canonical = addr & 0x1FFFFFFFu;
        if (ram != nullptr && canonical >= 0x08000000u) {
            const uint64_t offset = static_cast<uint64_t>(canonical - 0x08000000u);
            if (offset + len <= ram_size) return ram + offset;
        }
        if (vram != nullptr && canonical >= 0x04000000u && canonical < 0x04800000u) {
            if ((canonical - 0x04000000u) < vram_size) {
                const uint64_t offset = static_cast<uint64_t>((canonical - 0x04000000u) & (vram_size - 1u));
                if (offset + len <= vram_size) return vram + offset;
            }
        }
        return nullptr;
    }
};

} // namespace gt
