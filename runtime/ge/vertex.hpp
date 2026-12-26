// GT native runtime: PSP GE vertex layout decode, transform and lighting.
// MIT licensed; see THIRD_PARTY.md / LICENSE.
// Decode/lighting/texcoord semantics adapted from lcs-recomp's MIT
// ge_renderer.cpp (commit ab91e87), recorded in THIRD_PARTY.md.
#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <string>

#include "core/guest.hpp"
#include "ge/backend.hpp"

namespace gt::ge {

using CommandWords = std::array<uint32_t, 256>;

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct Vec4 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 0.0f;
};

// GE transform state (matrices uploaded word-by-word by GE commands).
struct TransformState {
    std::array<std::array<float, 12>, 8> bones{};
    std::array<float, 12> world{};
    std::array<float, 12> view{};
    std::array<float, 16> projection{};
    std::array<float, 12> texture{};
    std::array<float, 8> morph_weights{};
    uint32_t bone_cursor = 0;
    uint32_t world_cursor = 0;
    uint32_t view_cursor = 0;
    uint32_t projection_cursor = 0;
    uint32_t texture_cursor = 0;
};

void reset_transform_state(TransformState& state);

// Applies GE matrix/morph commands (0x2A-0x33, 0x3A-0x41) to the transform
// state. Returns true if `command` was a transform upload command.
bool update_transform_state(TransformState& state, uint32_t command, uint32_t data);

inline float decode_float24(uint32_t data) {
    return std::bit_cast<float>((data & 0x00FFFFFFu) << 8u);
}

struct VertexLayout {
    uint32_t type = 0;
    uint32_t tc_type = 0;
    uint32_t color_type = 0;
    uint32_t normal_type = 0;
    uint32_t position_type = 0;
    uint32_t weight_type = 0;
    uint32_t index_type = 0;
    uint32_t weight_count = 1;
    uint32_t morph_count = 1;
    uint32_t weight_offset = 0;
    uint32_t tc_offset = 0;
    uint32_t color_offset = 0;
    uint32_t normal_offset = 0;
    uint32_t position_offset = 0;
    uint32_t one_size = 0;
    uint32_t stride = 0;
    bool through = false;

    // Index type 3 is 32-bit wide in memory; only the low 16 bits are used.
    uint32_t index_size() const { return index_type == 0 ? 0u : (1u << (index_type - 1u)); }
};

bool build_vertex_layout(uint32_t vtype, VertexLayout& layout, std::string* error = nullptr);

// A vertex after vertex processing. Clip-space for normal 3D vertices; for
// through vertices (through == true) x/y are screen pixels and z is raw
// 0..65535 depth; w is 1.
struct ProcessedVertex {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 1.0f;
    float u = 0.0f;
    float v = 0.0f;
    float q = 1.0f;
    uint32_t rgba = 0xFFFFFFFFu;
    float fog = 1.0f;
    bool through = false;
};

// Decodes one vertex at `address` using GE state words (`cmd`) and transform
// state.
bool process_vertex(const GuestView& guest, uint32_t address, const VertexLayout& layout,
                    const CommandWords& cmd, const TransformState& transform,
                    ProcessedVertex& out, std::string* error = nullptr);

// Applies the PSP viewport transform and maps to backend clip space:
// NDC x right [-1,1], y down [-1,1], z [0,1]; w preserved. Logical screen
// size is 480x272.
void apply_viewport(const ProcessedVertex& in, const CommandWords& cmd, Vertex& out);

} // namespace gt::ge
