// GT native runtime: GE register file, saved-context layout and raster-state
// derivation. MIT licensed; see THIRD_PARTY.md / LICENSE.
#pragma once

#include <cstdint>

#include "ge/backend.hpp"
#include "ge/vertex.hpp"

namespace gt::ge {

// Matrix data words written since reset, per matrix kind (lets consumers
// detect re-uploads cheaply).
struct MatrixUploads {
    uint64_t bone = 0;
    uint64_t world = 0;
    uint64_t view = 0;
    uint64_t projection = 0;
    uint64_t texgen = 0;
};

// Complete GE register state. `cmd[n]` holds the last full command word
// (cmd << 24 | data) written for command n; matrices live in `transform`
// because they are uploaded word by word through number/data registers.
struct GeContext {
    CommandWords cmd{};
    TransformState transform{};
    MatrixUploads uploads{};
    uint32_t vertex_addr = 0;   // effective VADDR (base + offset applied)
    uint32_t index_addr = 0;    // effective IADDR
    uint32_t offset_addr = 0;   // OFFSETADDR << 8 or ORIGIN pc

    GeContext() { reset_transform_state(transform); }
};

// Effective address for VADDR/IADDR/JUMP/CALL data: BASE[19:16] supplies
// address bits 27:24, OFFSETADDR is added.
inline uint32_t ge_address(const GeContext& c, uint32_t data24) {
    return ((((c.cmd[0x10] & 0x000F0000u) << 8) | (data24 & 0x00FFFFFFu)) + c.offset_addr) &
           0x0FFFFFFFu;
}

inline uint32_t framebuffer_address(const CommandWords& cmd) {
    return 0x04000000u | (cmd[0x9C] & 0x001FFFF0u);
}
inline uint32_t depthbuffer_address(const CommandWords& cmd) {
    return 0x04000000u | (cmd[0x9E] & 0x001FFFF0u);
}
inline uint32_t texture_address(const CommandWords& cmd, uint32_t level) {
    return (cmd[0xA0 + level] & 0x00FFFFF0u) | ((cmd[0xA8 + level] << 8) & 0x0F000000u);
}
inline uint32_t clut_address(const CommandWords& cmd) {
    return (cmd[0xB0] & 0x00FFFFF0u) | ((cmd[0xB1] << 8) & 0x0F000000u);
}

// What a state word feeds. A draw rebuilds only what words that changed since the last one feed.
enum WordUse : uint8_t {
    kUseVertex = 1,   // vertex processing: matrices, lights, material, viewport, texcoord generation, fog
    kUseRaster = 2,   // GeState, except its texture level fields
    kUseLevel = 4,    // GeState::tex_level_word and tex_lod_bias
    kUseTexture = 8,  // the texture and CLUT the draw binds
};
constexpr uint8_t word_use(uint32_t op) {
    if (op <= 0x04 || (op >= 0x08 && op <= 0x16)) return 0;  // addresses, list control, vertex type, region
    if (op >= 0x17 && op <= 0x1B) return kUseVertex;         // lighting enables
    if (op >= 0x2A && op <= 0x33) return kUseVertex;         // bones, morph weights
    if (op >= 0x3A && op <= 0x41) return kUseVertex;         // matrices
    if (op >= 0x48 && op <= 0x4B) return kUseVertex;         // texture scale and offset
    if (op >= 0x51 && op <= 0x9A) return kUseVertex;         // material and lights
    if (op == 0xC8) return kUseLevel;
    if (op == 0xC0 || op == 0xC1) return kUseVertex;         // texcoord generation
    if (op == 0xB8) return kUseVertex | kUseTexture;         // level 0 size (through texcoords)
    if (op == 0xC2) return kUseRaster | kUseTexture;
    if (op >= 0xA0 && op <= 0xC5) return kUseTexture;
    if (op == 0x1F || (op >= 0x42 && op <= 0x4D) || op == 0xCD || op == 0xCE) return kUseVertex | kUseRaster;
    return kUseRaster;
}

// Applies one state command word (no control flow, no drawing): stores it in
// cmd[], and handles VADDR/IADDR/OFFSETADDR and matrix number/data uploads.
void apply_state_word(GeContext& c, uint32_t word);

// sceGeSaveContext / ppdmp INIT layout (512 words, see note 12).
void save_context(const GeContext& c, uint32_t out[512]);
// Returns false for the old layout (no END marker), which GT never produces.
bool restore_context(GeContext& c, const uint32_t in[512]);

// Raster state for the backend derived from the register file. Texture
// handle is left kNoTexture (the engine binds it).
GeState build_ge_state(const CommandWords& cmd);
// The part of it TEXLEVEL (0xC8) feeds.
inline void set_texture_level(GeState& s, const CommandWords& cmd) {
    s.tex_level_word = cmd[0xC8] & 0x00FFFFFFu;
    s.tex_lod_bias = static_cast<float>(static_cast<int8_t>((cmd[0xC8] >> 16) & 0xFFu)) / 16.0f;
}

} // namespace gt::ge
