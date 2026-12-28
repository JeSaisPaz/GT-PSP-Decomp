// A draw too long for the GPU renderer's buffers, cut into parts. MIT licensed; own code.
#pragma once

#include "ge/backend.hpp"

#include <algorithm>
#include <cstdint>
#include <vector>

namespace gt::platform {

// Calls draw(vertices, count) for parts of at most `most` vertices (a multiple of 6) which together give the primitives
// of the whole draw, wound as they are. A part of a strip begins with the vertices the one before ended with.
template <class Draw>
void draw_in_parts(ge::Primitive prim, const ge::GeVertex* v, uint32_t count, uint32_t most, Draw&& draw) {
    if (count <= most) return draw(v, count);
    if (prim == ge::Primitive::TriangleFan) {  // every part around the first vertex
        std::vector<ge::GeVertex> part{v[0]};
        for (uint32_t at = 1; at + 1 < count; at += most - 2) {
            part.resize(1);
            part.insert(part.end(), v + at, v + std::min(count, at + most - 1));
            draw(part.data(), static_cast<uint32_t>(part.size()));
        }
        return;
    }
    const uint32_t shared = prim == ge::Primitive::TriangleStrip ? 2u : prim == ge::Primitive::LineStrip ? 1u : 0u;
    for (uint32_t at = 0; at + shared < count; at += most - shared) draw(v + at, std::min(most, count - at));
}

} // namespace gt::platform
