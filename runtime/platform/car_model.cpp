#include "platform/car_model.hpp"

#include "ge/texture.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <tuple>

namespace gt::platform {
namespace {

using gt::car::kNone;
using gt::car::PartKind;
using Vec = std::array<float, 3>;

Vec operator+(const Vec& a, const Vec& b) { return {a[0] + b[0], a[1] + b[1], a[2] + b[2]}; }
Vec vec(const float* p) { return {p[0], p[1], p[2]}; }

CarModel::Part part_of(PartKind kind) {
    switch (kind) {
    case PartKind::WheelFrontLeft: return CarModel::kFrontLeft;
    case PartKind::WheelFrontRight: return CarModel::kFrontRight;
    case PartKind::WheelRearLeft: return CarModel::kRearLeft;
    case PartKind::WheelRearRight: return CarModel::kRearRight;
    case PartKind::Interior: return CarModel::kInterior;
    case PartKind::SteeringWheel: return CarModel::kSteeringWheel;
    case PartKind::SpeedNeedle: return CarModel::kSpeed;
    case PartKind::EngineSpeedNeedle: return CarModel::kEngineSpeed;
    default: return CarModel::kBody;
    }
}
CarModel::Lamp lamp_of(PartKind kind) {
    switch (kind) {
    case PartKind::HeadLight: return CarModel::kHead;
    case PartKind::TailLight: return CarModel::kTail;
    case PartKind::BrakeLight: return CarModel::kBrake;
    case PartKind::ReverseLight: return CarModel::kReverse;
    case PartKind::Indicator: return CarModel::kIndicator;
    default: return CarModel::kAlways;
    }
}

// The colour of the first pixel of a BC7 block, 0 .. 255. The pixel is always of the first pair of ends, so no table of partitions is needed.
std::array<float, 3> first_bc7(const uint8_t* block) {
    struct Mode {
        uint8_t subsets, partition, rotation, selection, colour, alpha, own_bit, shared_bit, index, index2;
    };
    static constexpr Mode modes[8] = {{3, 4, 0, 0, 4, 0, 1, 0, 3, 0}, {2, 6, 0, 0, 6, 0, 0, 1, 3, 0}, {3, 6, 0, 0, 5, 0, 0, 0, 2, 0},
                                      {2, 6, 0, 0, 7, 0, 1, 0, 2, 0}, {1, 0, 2, 1, 5, 6, 0, 0, 2, 3}, {1, 0, 2, 0, 7, 8, 0, 0, 2, 2},
                                      {1, 0, 0, 0, 7, 7, 1, 0, 4, 0}, {2, 6, 0, 0, 5, 5, 1, 0, 2, 0}};
    uint32_t at = 0;
    const auto take = [&](uint32_t bits) {
        uint32_t v = 0;
        for (uint32_t i = 0; i < bits; ++i, ++at) v |= static_cast<uint32_t>(block[at / 8] >> (at % 8) & 1u) << i;
        return v;
    };
    uint32_t m = 0;
    while (m < 8 && take(1) == 0) ++m;
    if (m == 8) return {};
    const Mode& mode = modes[m];
    (void)take(mode.partition);
    const uint32_t rotation = take(mode.rotation), selection = take(mode.selection);
    uint32_t ends[4][2] = {};
    for (uint32_t c = 0; c < 4; ++c)
        for (uint32_t e = 0; e < 2u * mode.subsets; ++e) {
            const uint32_t v = take(c < 3 ? mode.colour : mode.alpha);
            if (e < 2) ends[c][e] = v;
        }
    uint32_t low[2] = {};
    const uint32_t low_bits = mode.own_bit | mode.shared_bit;
    for (uint32_t e = 0; e < (mode.own_bit != 0 ? 2u * mode.subsets : mode.shared_bit != 0 ? mode.subsets : 0u); ++e) {
        const uint32_t v = take(1);
        if (mode.own_bit != 0 ? e < 2 : e == 0) low[mode.own_bit != 0 ? e : 0] = v;
    }
    if (mode.shared_bit != 0) low[1] = low[0];
    static constexpr uint8_t weights2[] = {0, 21, 43, 64}, weights3[] = {0, 9, 18, 27, 37, 46, 55, 64},
                             weights4[] = {0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64};
    const auto weight = [&](uint32_t bits, uint32_t i) -> uint32_t { return bits == 2 ? weights2[i] : bits == 3 ? weights3[i] : weights4[i]; };
    const uint32_t indices = at, first = weight(mode.index, take(mode.index - 1u));
    uint32_t second = first;
    if (mode.index2 != 0) {
        at = indices + 16u * mode.index - 1u;
        second = weight(mode.index2, take(mode.index2 - 1u));
    }
    std::array<float, 4> out{};
    for (uint32_t c = 0; c < 4; ++c) {
        const uint32_t bits = (c < 3 ? mode.colour : mode.alpha) + (c < 3 || mode.alpha != 0 ? low_bits : 0u);
        if (c == 3 && mode.alpha == 0) continue;
        uint32_t v[2];
        for (uint32_t e = 0; e < 2; ++e) {
            v[e] = low_bits != 0 ? ends[c][e] << 1 | low[e] : ends[c][e];
            v[e] <<= 8 - bits;
            v[e] |= v[e] >> bits;
        }
        const uint32_t w = (c < 3) == (selection == 0) ? first : second;
        out[c] = static_cast<float>(((64 - w) * v[0] + w * v[1] + 32) >> 6);
    }
    if (rotation != 0) std::swap(out[3], out[rotation - 1]);
    return {out[0], out[1], out[2]};
}
// The same of a BC5 block, 0 .. 1.
std::array<float, 2> first_bc5(const uint8_t* block) {
    std::array<float, 2> out;
    for (size_t c = 0; c < 2; ++c) {
        const float a = block[c * 8], b = block[c * 8 + 1];
        const uint32_t i = block[c * 8 + 2] & 7u;
        const float steps = a > b ? 7.0f : 5.0f;
        const float v = i == 0 ? a : i == 1 ? b : a <= b && i >= 6 ? (i == 6 ? 0.0f : 255.0f) : a + (b - a) * static_cast<float>(i - 1) / steps;
        out[c] = v / 255.0f;
    }
    return out;
}
float linear(float srgb) { return srgb <= 0.04045f ? srgb / 12.92f : std::pow((srgb + 0.055f) / 1.055f, 2.4f); }

// What a picture shows around a place, from a size of at most 64 pixels: the mean of what lies there, but not of the
// parts of the picture that belong to something else.
const uint8_t* block_at(const CarModel::Picture& p, const float (&uv)[2]) {
    uint32_t w = p.is.width, h = p.is.height;
    size_t first = 0;
    const auto blocks = [](uint32_t pixels) { return std::max(pixels / 4, 1u); };
    for (uint32_t level = 1; level < p.is.sizes && std::max(w, h) > 64; ++level) {
        first += size_t{blocks(w)} * blocks(h);
        w = std::max(w / 2, 1u);
        h = std::max(h / 2, 1u);
    }
    const auto place = [&](float v, uint32_t count) { return std::min(static_cast<uint32_t>((v - std::floor(v)) * static_cast<float>(count)), count - 1); };
    return p.blocks[first + size_t{place(uv[1], blocks(h))} * blocks(w) + place(uv[0], blocks(w))].bytes;
}

// A material around a place of its pictures, for things too fast to show them.
struct Mean {
    Vec colour;
    float roughness, metal;
};
Mean mean_of(const CarModel& m, size_t material, const float (&uv)[2]) {
    const CarMaterial& is = m.materials[material];
    Mean out{{is.colour[0], is.colour[1], is.colour[2]}, is.roughness, is.metal};
    if (const uint32_t p = m.used[material][0]; p != kNone) {
        const auto c = first_bc7(block_at(m.pictures[p], uv));
        for (size_t i = 0; i < 3; ++i) out.colour[i] *= linear(c[i] / 255.0f);
    }
    if (const uint32_t p = m.used[material][2]; p != kNone) {
        const auto c = first_bc5(block_at(m.pictures[p], uv));
        out.roughness *= c[0];
        out.metal *= c[1];
    }
    return out;
}

// Calls `hit(cell, share of each corner)` for the cells of a square grid whose middle lies in the triangle.
template <class Hit>
void cover(const float (&x)[3], const float (&y)[3], int width, int height, Hit hit) {
    const float area = (x[1] - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (y[1] - y[0]);
    if (!(std::fabs(area) > 1e-9f)) return;
    const auto from = [](float v) { return static_cast<int>(std::max(std::ceil(v - 0.5f), 0.0f)); };
    const auto to = [](float v, int most) { return static_cast<int>(std::min(std::floor(v - 0.5f), static_cast<float>(most - 1))); };
    const int x0 = from(std::min({x[0], x[1], x[2]})), x1 = to(std::max({x[0], x[1], x[2]}), width);
    const int y0 = from(std::min({y[0], y[1], y[2]})), y1 = to(std::max({y[0], y[1], y[2]}), height);
    for (int row = y0; row <= y1; ++row)
        for (int column = x0; column <= x1; ++column) {
            const float px = static_cast<float>(column) + 0.5f, py = static_cast<float>(row) + 0.5f;
            const float b = ((px - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (py - y[0])) / area;
            const float c = ((x[1] - x[0]) * (py - y[0]) - (px - x[0]) * (y[1] - y[0])) / area;
            if (b >= 0 && c >= 0 && b + c <= 1) hit(static_cast<size_t>(row * width + column), std::array<float, 3>{1 - b - c, b, c});
        }
}

// Rings around the axle that look like the wheel does when it turns too fast to be followed: at each distance the mean
// of what is seen there from outside, all the way round. What lies deep in the wheel, a brake disc, has rings of its own
// there, behind those of the spokes, which hide as much of it as the spokes do.
void add_blur(CarModel& m, uint32_t wheel) {
    constexpr int kSide = 192;
    constexpr size_t kRings = 40, kAround = 72;
    constexpr float kDeep = 0.045f;  // metres behind the foremost at the same distance
    const uint32_t part = CarModel::kFrontLeft + wheel;
    const float outside = (wheel & 1u) == 0 ? 1.0f : -1.0f;
    float radius = 0;
    for (const CarModel::Draw& d : m.draws)
        if (d.part == part && d.level == 0)
            for (uint32_t i = 0; i < d.indices; ++i) {
                const float* p = m.vertices[m.indices[d.first_index + i]].position;
                radius = std::max(radius, std::hypot(p[1], p[2]));
            }
    if (!(radius > 0.01f)) return;
    struct Seen {
        float out = -1e9f;
        float normal[2] = {};  // away from the car, away from the axle
        uint32_t material = kNone;
        float uv[2] = {};
    };
    std::vector<Seen> seen(size_t{kSide} * kSide);
    const auto cell = [&](float v) { return (v / radius * 0.5f + 0.5f) * kSide; };
    for (const CarModel::Draw& d : m.draws) {
        if (d.part != part || d.level != 0 || d.glass) continue;
        for (uint32_t i = 0; i + 2 < d.indices; i += 3) {
            const gt::car::Vertex* v[3];
            for (uint32_t k = 0; k < 3; ++k) v[k] = &m.vertices[m.indices[d.first_index + i + k]];
            const float x[3] = {cell(v[0]->position[2]), cell(v[1]->position[2]), cell(v[2]->position[2])};
            const float y[3] = {cell(v[0]->position[1]), cell(v[1]->position[1]), cell(v[2]->position[1])};
            cover(x, y, kSide, kSide, [&](size_t at, const std::array<float, 3>& share) {
                float out = 0, normal[3] = {}, uv[2] = {};
                for (size_t k = 0; k < 3; ++k) {
                    out += v[k]->position[0] * outside * share[k];
                    for (size_t c = 0; c < 3; ++c) normal[c] += v[k]->normal[c] * share[k];
                    for (size_t c = 0; c < 2; ++c) uv[c] += v[k]->uv[c] * share[k];
                }
                if (out <= seen[at].out) return;
                const float py = static_cast<float>(at / kSide) + 0.5f - kSide * 0.5f, pz = static_cast<float>(at % kSide) + 0.5f - kSide * 0.5f;
                const float far = std::max(std::hypot(py, pz), 0.5f);
                seen[at] = {out, {normal[0] * outside, (normal[1] * py + normal[2] * pz) / far}, d.material, {uv[0], uv[1]}};
            });
        }
    }
    const auto ring_of = [&](size_t at) {
        const float py = static_cast<float>(at / kSide) + 0.5f - kSide * 0.5f, pz = static_cast<float>(at % kSide) + 0.5f - kSide * 0.5f;
        return static_cast<size_t>(std::hypot(py, pz) / (kSide * 0.5f) * kRings);
    };
    struct Ring {
        float out = 0, foremost = -1e9f, normal[2] = {}, count = 0, roughness = 0, metal = 0;
        Vec colour{};
    };
    std::array<std::array<Ring, kRings>, 2> layers{};  // the front, and what is seen through it
    std::array<float, kRings> cells{}, foremost;
    foremost.fill(-1e9f);
    for (size_t at = 0; at < seen.size(); ++at)
        if (const size_t r = ring_of(at); r < kRings) {
            cells[r] += 1;
            foremost[r] = std::max(foremost[r], seen[at].out);
        }
    for (size_t at = 0; at < seen.size(); ++at) {
        const size_t r = ring_of(at);
        const Seen& s = seen[at];
        if (r >= kRings || s.material == kNone) continue;
        Ring& ring = layers[s.out < foremost[r] - kDeep ? 1 : 0][r];
        const Mean mean = mean_of(m, s.material, s.uv);
        ring.count += 1;
        ring.out += s.out;
        ring.foremost = std::max(ring.foremost, s.out);
        for (size_t c = 0; c < 3; ++c) {
            ring.colour[c] += mean.colour[c];
            ring.metal += mean.colour[c] * mean.metal;  // as much as there is of its colour: a black plastic mirrors none
        }
        ring.roughness += mean.roughness;
        ring.normal[0] += s.normal[0];
        ring.normal[1] += s.normal[1];
    }
    // Open is what lies within the tyre; its own edge has gaps too, those of the tread.
    const auto open = [&](size_t r) { return layers[0][r].count < cells[r] * 0.97f; };
    size_t within = kRings;
    while (within != 0 && open(within - 1)) --within;
    while (within != 0 && !open(within - 1)) --within;
    m.blurs[wheel].hollow = static_cast<float>(within) / kRings * radius;
    m.blurs[wheel].first_index = static_cast<uint32_t>(m.indices.size());
    for (size_t layer = 2; layer-- > 0;) {  // the deep one is drawn first
        std::array<Ring, kRings>& rings = layers[layer];
        const auto first = static_cast<uint32_t>(m.vertices.size());
        for (size_t r = 0; r < kRings; ++r) {
            Ring& ring = rings[r];
            const float behind = cells[r] - (layer == 1 ? layers[0][r].count : 0.0f), n = std::max(ring.count, 1.0f);
            const float share = ring.count > 0 ? ring.count / behind : 0.0f;
            // A closed ring lies on what it covers, which is still there.
            float out = share > 0.97f && layer == 0 ? ring.foremost : ring.out / n;
            if (ring.count == 0) out = r != 0 ? m.vertices.back().position[0] * outside - 0.002f : 0.0f;
            const float length = std::hypot(ring.normal[0], ring.normal[1]) / n;
            const float nx = length > 1e-4f ? ring.normal[0] / n / length : 1.0f, nr = length > 1e-4f ? ring.normal[1] / n / length : 0.0f;
            // What faces many ways shines as widely as a rough thing.
            const float even = std::pow(ring.roughness / n, 4.0f) + std::max(1.0f - length * length, 0.0f) * 0.5f;
            const float colours = ring.colour[0] + ring.colour[1] + ring.colour[2];
            const float at = (r + 1 == kRings ? 1.0f : (static_cast<float>(r) + (r == 0 ? 0.0f : 0.5f)) / kRings) * radius;
            for (size_t a = 0; a < kAround; ++a) {
                const float turn = static_cast<float>(a) * 6.2831853f / kAround, s = std::sin(turn), c = std::cos(turn);
                gt::car::Vertex v{};
                v.position[0] = (out + 0.002f) * outside;
                v.position[1] = at * s;
                v.position[2] = at * c;
                v.normal[0] = nx * outside;
                v.normal[1] = nr * s;
                v.normal[2] = nr * c;
                for (size_t k = 0; k < 3; ++k) v.tangent[k] = ring.colour[k] / n;  // the shader takes it from there
                v.tangent[3] = share;
                v.uv[0] = std::sqrt(std::sqrt(std::min(even, 1.0f)));
                v.uv[1] = colours > 1e-6f ? ring.metal / colours : 0.0f;
                m.vertices.push_back(v);
                if (r == 0 || (ring.count == 0 && rings[r - 1].count == 0)) continue;
                const auto on = static_cast<uint32_t>(r * kAround + a), next = static_cast<uint32_t>(r * kAround + (a + 1) % kAround);
                const uint32_t in = on - kAround, in_next = next - kAround;
                for (const uint32_t i : outside > 0 ? std::array{in, next, on, in, in_next, next} : std::array{in, on, next, in, next, in_next})
                    m.indices.push_back(first + i);
            }
        }
    }
    m.blurs[wheel].indices = static_cast<uint32_t>(m.indices.size()) - m.blurs[wheel].first_index;
}

// A soft shadow on the ground below the car: a net whose corners know how much of the sky the car hides there.
void add_under(CarModel& m, const Vec& low, const Vec& high) {
    constexpr int kWide = 28, kLong = 56;
    constexpr float kAround = 0.45f;  // metres it reaches past the car
    const float x0 = low[0] - kAround, z0 = low[2] - kAround;
    const float dx = (high[0] - low[0] + 2 * kAround) / kWide, dz = (high[2] - low[2] + 2 * kAround) / kLong;
    std::vector<float> hidden(size_t{kWide} * kLong), next(hidden.size());
    uint32_t last = 0;
    while (last + 1 < m.triangles.size() && m.triangles[last + 1] != 0) ++last;
    for (const CarModel::Draw& d : m.draws) {
        if (d.level != last || d.part > CarModel::kRearRight) continue;
        const Vec pivot = m.turns[d.part].pivot;
        for (uint32_t i = 0; i + 2 < d.indices; i += 3) {
            float x[3], z[3], lowest = 1e9f;
            for (uint32_t k = 0; k < 3; ++k) {
                const Vec p = vec(m.vertices[m.indices[d.first_index + i + k]].position) + pivot;
                x[k] = (p[0] - x0) / dx;
                z[k] = (p[2] - z0) / dz;
                lowest = std::min(lowest, p[1]);
            }
            const float near = std::clamp(1.0f - (lowest - 0.1f) * 0.6f, 0.3f, 1.0f);
            cover(x, z, kWide, kLong, [&](size_t at, const std::array<float, 3>&) { hidden[at] = std::max(hidden[at], near); });
        }
    }
    const auto at = [&](const std::vector<float>& of, int x, int z) { return x < 0 || z < 0 || x >= kWide || z >= kLong ? 0.0f : of[static_cast<size_t>(z * kWide + x)]; };
    for (int pass = 0; pass < 6; ++pass) {
        for (int z = 0; z < kLong; ++z)
            for (int x = 0; x < kWide; ++x)
                next[static_cast<size_t>(z * kWide + x)] = (at(hidden, x, z) * 2 + at(hidden, x - 1, z) + at(hidden, x + 1, z) + at(hidden, x, z - 1) + at(hidden, x, z + 1)) / 6;
        hidden.swap(next);
    }
    const auto first = static_cast<uint32_t>(m.vertices.size());
    m.under.first_index = static_cast<uint32_t>(m.indices.size());
    for (int z = 0; z <= kLong; ++z)
        for (int x = 0; x <= kWide; ++x) {
            gt::car::Vertex v{};
            v.position[0] = x0 + dx * static_cast<float>(x);
            v.position[2] = z0 + dz * static_cast<float>(z);
            v.normal[1] = 1;
            const bool edge = x == 0 || z == 0 || x == kWide || z == kLong;
            v.uv[0] = edge ? 0.0f : (at(hidden, x, z) + at(hidden, x - 1, z) + at(hidden, x, z - 1) + at(hidden, x - 1, z - 1)) / 4;
            m.vertices.push_back(v);
            if (x == kWide || z == kLong) continue;
            const auto here = first + static_cast<uint32_t>(z * (kWide + 1) + x), below = here + kWide + 1;
            for (const uint32_t i : {here, below, below + 1, here, below + 1, here + 1}) m.indices.push_back(i);
        }
    m.under.indices = static_cast<uint32_t>(m.indices.size()) - m.under.first_index;
}

} // namespace

std::shared_ptr<const CarModel> make_car_model(std::vector<uint8_t> file, std::vector<uint8_t> design, std::string& why) {
    auto made = std::make_shared<CarModel>();
    CarModel& m = *made;
    m.file = std::move(file);
    m.design = std::move(design);
    gt::car::Car car;
    if (const char* wrong = gt::car::read(m.file, car)) return why = wrong, nullptr;
    gt::car::Design paint;
    if (!m.design.empty())
        if (const char* wrong = gt::car::read(m.design, paint)) return why = std::string("its paint design: ") + wrong, nullptr;

    for (const gt::car::Material& is : car.materials) {
        CarMaterial o{};
        std::copy_n(is.colour, 4, o.colour);
        std::copy_n(is.glow, 3, o.glow);
        o.roughness = is.roughness;
        o.metal = is.metal;
        o.kind = static_cast<uint32_t>(is.kind);
        o.flags = (is.flags & 3u) | (is.game_light() ? CarMaterial::kGameLight : 0u);
        m.game_light |= is.game_light();
        m.materials.push_back(o);
        m.used.push_back({is.colour_picture, is.normal_picture, is.surface_picture});
    }
    for (const gt::car::Picture& p : car.pictures) m.pictures.push_back({p, car.blocks.subspan(p.first_block, p.blocks)});
    const size_t own = m.pictures.size();
    for (const gt::car::Picture& p : paint.pictures) m.pictures.push_back({p, paint.blocks.subspan(p.first_block, p.blocks)});
    for (size_t i = 0; i < paint.materials.size(); ++i) {
        const uint32_t material = paint.materials[i];
        if (material < m.used.size() && car.materials[material].kind == gt::car::MaterialKind::Paint)
            m.used[material][0] = static_cast<uint32_t>(own + paint.picture(i));
    }
    for (size_t i = 0; i < m.used.size(); ++i)
        for (uint32_t k = 0; k < 3; ++k)
            if (m.used[i][k] != kNone) m.materials[i].flags |= CarMaterial::kColourPicture << k;
    m.colours.assign(car.colours.begin(), car.colours.end());

    m.vertices.assign(car.vertices.begin(), car.vertices.end());
    uint32_t levels = 1;
    Vec low{1e9f, 1e9f, 1e9f}, high{-1e9f, -1e9f, -1e9f};
    for (const gt::car::Part& p : car.parts) {
        const CarModel::Part part = part_of(p.kind);
        if (part < CarModel::kInterior) levels = std::max(levels, p.levels);
        else m.interior = true;
        // The body and the interior are many parts and move as one: their vertices count from the car's origin.
        if (part == CarModel::kBody || part == CarModel::kInterior) {
            for (uint32_t l = 0; l < p.levels; ++l)
                for (const gt::car::Mesh& mesh : car.level(p, l))
                    for (uint32_t v = 0; v < mesh.vertices; ++v)
                        for (size_t c = 0; c < 3; ++c) m.vertices[mesh.first_vertex + v].position[c] += p.pivot[c];
        } else {
            CarModel::Turn& t = m.turns[part];
            t.pivot = vec(p.pivot);
            if (part > CarModel::kRearRight) {
                t.axis = vec(p.axis);
                std::copy_n(p.angles, 2, t.angles);
                std::copy_n(p.values, 2, t.values);
            }
        }
        if (part >= CarModel::kInterior) continue;
        for (const gt::car::Mesh& mesh : car.level(p, 0))
            for (uint32_t v = 0; v < mesh.vertices; ++v) {
                const Vec at = vec(m.vertices[mesh.first_vertex + v].position) + m.turns[part].pivot;
                for (size_t c = 0; c < 3; ++c) low[c] = std::min(low[c], at[c]), high[c] = std::max(high[c], at[c]);
            }
    }
    m.radius = std::hypot(std::max(-low[0], high[0]), std::max(-low[2], high[2]));
    if (!car.eye.empty()) m.eye = car.eye[0];

    // Meshes that are drawn alike become one, in the order they are drawn in: what covers most first.
    using Key = std::tuple<uint8_t, bool, bool, uint8_t, uint32_t, uint8_t, uint32_t>;  // level, glass, cut out, part, material, lamp, mesh of a glass
    std::map<Key, std::vector<const gt::car::Mesh*>> groups;
    uint32_t panes = 0;
    for (const gt::car::Part& p : car.parts) {
        const CarModel::Part part = part_of(p.kind);
        for (uint32_t l = 0; l < (part < CarModel::kInterior ? levels : 1u); ++l)
            for (const gt::car::Mesh& mesh : car.level(p, l)) {
                const gt::car::Material& is = car.materials[mesh.material];
                const bool glass = is.kind == gt::car::MaterialKind::Glass;
                const bool glows = is.game_light() ? is.glow[0] >= 1 : is.glow[0] + is.glow[1] + is.glow[2] > 0;
                groups[{static_cast<uint8_t>(l), glass, is.cut_out() && !glass, part, mesh.material, glows ? lamp_of(p.kind) : CarModel::kAlways,
                        glass ? ++panes : 0u}]
                    .push_back(&mesh);
            }
    }
    for (const auto& [key, meshes] : groups) {
        CarModel::Draw d;
        uint32_t pane = 0;
        std::tie(d.level, d.glass, d.cut_out, d.part, d.material, d.lamp, pane) = key;
        d.two_sided = car.materials[d.material].two_sided();
        d.first_index = static_cast<uint32_t>(m.indices.size());
        Vec from{1e9f, 1e9f, 1e9f}, to{-1e9f, -1e9f, -1e9f};
        for (const gt::car::Mesh* mesh : meshes) {
            for (const uint32_t i : car.indices.subspan(mesh->first_index, mesh->indices)) m.indices.push_back(mesh->first_vertex + i);
            for (uint32_t v = 0; v < mesh->vertices; ++v)
                for (size_t c = 0; c < 3; ++c) {
                    const float at = m.vertices[mesh->first_vertex + v].position[c];
                    from[c] = std::min(from[c], at);
                    to[c] = std::max(to[c], at);
                }
        }
        for (size_t c = 0; c < 3; ++c) d.centre[c] = (from[c] + to[c]) / 2;
        d.indices = static_cast<uint32_t>(m.indices.size()) - d.first_index;
        if (d.part < CarModel::kInterior) m.triangles[d.level] += d.indices / 3;
        m.draws.push_back(d);
    }
    // The game's own wheels do not blur.
    for (uint32_t wheel = 0; wheel < 4 && !m.game_light; ++wheel) add_blur(m, wheel);
    add_under(m, low, high);
    return made;
}

void place_part(const ge::CarMark& mark, const CarModel& model, uint32_t part, float out[3][4]) {
    const CarModel::Turn& is = model.turns[part];
    const bool wheel = part >= CarModel::kFrontLeft && part <= CarModel::kRearRight;
    std::array<float, 9> turn{1, 0, 0, 0, 1, 0, 0, 0, 1};
    if (wheel) {
        turn = mark.turn[part - CarModel::kFrontLeft];
    } else if (part >= CarModel::kSteeringWheel) {
        const float value = part == CarModel::kSteeringWheel ? mark.steering : part == CarModel::kSpeed ? mark.speed : mark.engine_speed;
        const float along = std::clamp((value - is.values[0]) / (is.values[1] - is.values[0]), 0.0f, 1.0f);
        const float angle = is.angles[0] + (is.angles[1] - is.angles[0]) * along, s = std::sin(angle), c = std::cos(angle);
        const auto& a = is.axis;
        turn = {c + a[0] * a[0] * (1 - c), a[1] * a[0] * (1 - c) + a[2] * s, a[2] * a[0] * (1 - c) - a[1] * s,
                a[0] * a[1] * (1 - c) - a[2] * s, c + a[1] * a[1] * (1 - c), a[2] * a[1] * (1 - c) + a[0] * s,
                a[0] * a[2] * (1 - c) + a[1] * s, a[1] * a[2] * (1 - c) - a[0] * s, c + a[2] * a[2] * (1 - c)};
    }
    const auto& b = mark.body;
    for (size_t r = 0; r < 3; ++r) {
        const float at[3] = {b[r], b[4 + r], b[8 + r]};
        for (size_t c = 0; c < 3; ++c) out[r][c] = at[0] * turn[c * 3] + at[1] * turn[c * 3 + 1] + at[2] * turn[c * 3 + 2];
        out[r][3] = at[0] * is.pivot[0] + at[1] * (is.pivot[1] + (wheel ? mark.rise[part - CarModel::kFrontLeft] : 0.0f)) + at[2] * is.pivot[2] + b[12 + r];
    }
}

std::vector<std::vector<uint32_t>> reflection_sizes(const uint8_t* dxt1, uint32_t side) {
    std::vector<std::vector<uint32_t>> out(1, std::vector<uint32_t>(size_t{side} * side));
    ge::decode_texture_level(ge::TexFormat::Dxt1, false, dxt1, side, side, side, nullptr, out[0].data());
    // The corners outside of the ball take the colour of its edge, or the rougher sizes would be dark there.
    const std::vector<uint32_t> ball = out[0];
    const float half = static_cast<float>(side) * 0.5f;
    for (uint32_t y = 0; y < side; ++y)
        for (uint32_t x = 0; x < side; ++x) {
            const float dx = static_cast<float>(x) + 0.5f - half, dy = static_cast<float>(y) + 0.5f - half, far = std::hypot(dx, dy) / half;
            if (far <= 0.95f) continue;
            const auto in = [&](float d) { return static_cast<uint32_t>(std::clamp(half + d * 0.95f / far, 0.0f, static_cast<float>(side - 1))); };
            out[0][y * side + x] = ball[in(dy) * side + in(dx)];
        }
    for (uint32_t s = side / 2; s != 0; s /= 2) {
        const std::vector<uint32_t>& from = out.back();
        std::vector<uint32_t> to(size_t{s} * s);
        for (uint32_t y = 0; y < s; ++y)
            for (uint32_t x = 0; x < s; ++x)
                for (uint32_t shift = 0; shift < 32; shift += 8) {
                    uint32_t sum = 2;
                    for (const uint32_t i : {0u, 1u, s * 2, s * 2 + 1}) sum += from[y * 2 * s * 2 + x * 2 + i] >> shift & 255u;
                    to[y * s + x] |= sum / 4 << shift;
                }
        out.push_back(std::move(to));
    }
    return out;
}

} // namespace gt::platform
