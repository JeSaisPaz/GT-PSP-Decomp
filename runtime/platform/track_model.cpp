#include "platform/track_model.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <numbers>
#include <tuple>

namespace gt::platform {
namespace {

using Vec = std::array<float, 3>;
float dot(const Vec& a, const Vec& b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
Vec cross(const Vec& a, const Vec& b) { return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]}; }
Vec unit(Vec v) {
    const float l = std::sqrt(dot(v, v));
    for (float& x : v) x /= l;
    return v;
}
Vec minus(const float a[3], const float b[3]) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }

// The axes of a camera that looks along `to`: across, up, ahead.
std::array<Vec, 3> look_along(const Vec& to) {
    const Vec up = std::fabs(to[1]) > 0.95f ? Vec{0, 0, 1} : Vec{0, 1, 0};
    const Vec x = unit(cross(up, to));
    return {x, cross(to, x), to};
}

void multiply(const float a[16], const float b[16], float out[16]) {  // columns first
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r < 4; ++r) {
            float s = 0;
            for (int k = 0; k < 4; ++k) s += a[k * 4 + r] * b[c * 4 + k];
            out[c * 4 + r] = s;
        }
}

TrackLamp lamp_of(const gt::track::Lamp& l) {
    constexpr float kNear = 0.8f;  // its own housing is nearer
    TrackLamp out{{l.at[0], l.at[1], l.at[2], l.reach}, {l.direction[0], l.direction[1], l.direction[2], l.cone[1]},
                  {l.colour[0] * l.strength, l.colour[1] * l.strength, l.colour[2] * l.strength, l.cone[0]}, {}};
    // A lamp that shines wider than its picture can show has shadows only within it.
    const float outer = std::max(l.cone[1], 0.17f), slope = std::sqrt(1 - outer * outer) / outer, z = l.reach / std::max(l.reach - kNear, 0.1f);
    const float lens[16] = {1 / slope, 0, 0, 0, 0, 1 / slope, 0, 0, 0, 0, z, 1, 0, 0, -kNear * z, 0};
    const Vec at{l.at[0], l.at[1], l.at[2]};
    const std::array<Vec, 3> axes = look_along(unit({l.direction[0], l.direction[1], l.direction[2]}));
    float view[16] = {};
    for (size_t r = 0; r < 3; ++r) {
        for (size_t c = 0; c < 3; ++c) view[c * 4 + r] = axes[r][c];
        view[12 + r] = -dot(axes[r], at);
    }
    view[15] = 1;
    multiply(lens, view, out.shadow);
    return out;
}

// What a surface that faces the lamp gets from it at a place: gpu_track.frag has the same.
float power(const TrackLamp& l, const Vec& way, float square) {
    const float far = std::sqrt(square);
    if (far >= l.at[3]) return 0;
    const float along = -(way[0] * l.direction[0] + way[1] * l.direction[1] + way[2] * l.direction[2]) / std::max(far, 1e-3f);
    const float cone = std::clamp((along - l.direction[3]) / (l.colour[3] - l.direction[3]), 0.0f, 1.0f);
    const float q = far / l.at[3], edge = 1 - q * q * q * q;
    return cone * cone * (3 - 2 * cone) * edge * edge / (square + 1);
}
float brightness(const TrackLamp& l) { return std::max({l.colour[0], l.colour[1], l.colour[2]}); }

LampGrid grid_of(std::span<const TrackLamp> lamps) {
    constexpr uint32_t kMostSquares = 256;  // to a side
    LampGrid g;
    if (lamps.empty()) return g;
    float low[2] = {INFINITY, INFINITY}, high[2] = {-INFINITY, -INFINITY};
    for (const TrackLamp& l : lamps)
        for (int a = 0; a < 2; ++a) {
            low[a] = std::min(low[a], l.at[a * 2] - l.at[3]);
            high[a] = std::max(high[a], l.at[a * 2] + l.at[3]);
        }
    g.side = std::max({16.0f, (high[0] - low[0]) / (kMostSquares - 1), (high[1] - low[1]) / (kMostSquares - 1)});
    g.x = low[0], g.z = low[1];
    g.across = std::min(static_cast<uint32_t>((high[0] - low[0]) / g.side) + 1, kMostSquares);
    g.down = std::min(static_cast<uint32_t>((high[1] - low[1]) / g.side) + 1, kMostSquares);
    std::vector<std::vector<std::pair<float, uint32_t>>> found(size_t{g.across} * g.down);
    const float corner = g.side * std::numbers::sqrt2_v<float> / 2;
    for (uint32_t n = 0; n < lamps.size(); ++n) {
        const TrackLamp& l = lamps[n];
        const auto square = [&](float v, float from, uint32_t most) { return static_cast<uint32_t>(std::clamp((v - from) / g.side, 0.0f, static_cast<float>(most - 1))); };
        for (uint32_t j = square(l.at[2] - l.at[3], g.z, g.down); j <= square(l.at[2] + l.at[3], g.z, g.down); ++j)
            for (uint32_t i = square(l.at[0] - l.at[3], g.x, g.across); i <= square(l.at[0] + l.at[3], g.x, g.across); ++i) {
                const float x = g.x + (static_cast<float>(i) + 0.5f) * g.side - l.at[0], z = g.z + (static_cast<float>(j) + 0.5f) * g.side - l.at[2];
                const float flat = std::sqrt(x * x + z * z);
                if (flat > l.at[3] + corner) continue;
                // Behind a lamp that shines no wider than to its sides nothing is lit, at any height.
                if (l.direction[3] > 0 && x * l.direction[0] + z * l.direction[2] < -corner && std::fabs(l.direction[1]) < 0.2f) continue;
                const float near = std::max(flat - corner, 0.0f);
                found[size_t{j} * g.across + i].emplace_back(brightness(l) / (near * near + 25), n);
            }
    }
    g.cells.resize(found.size() * 2);
    for (size_t i = 0; i < found.size(); ++i) {
        auto& f = found[i];
        std::ranges::sort(f, std::greater{});
        if (f.size() > LampGrid::kMost) f.resize(LampGrid::kMost);
        g.cells[i * 2] = static_cast<uint32_t>(g.cells.size() - found.size() * 2);
        g.cells[i * 2 + 1] = static_cast<uint32_t>(f.size());
        for (const auto& [weight, n] : f) g.cells.push_back(n);
    }
    return g;
}

} // namespace

std::optional<TrackLight> read_track_light(std::span<const uint8_t> file) {
    TrackLight l;
    float v[34];
    if (file.size() != 8 + sizeof v || std::memcmp(file.data(), "gtlight1", 8) != 0) return std::nullopt;
    std::memcpy(v, file.data() + 8, sizeof v);
    if (!std::ranges::all_of(v, [](float x) { return std::isfinite(x) && std::fabs(x) < 1e6f; })) return std::nullopt;
    std::copy_n(v, 3, l.sun.begin());
    std::copy_n(v + 3, 3, l.sun_colour.begin());
    for (size_t i = 0; i < 9; ++i) std::copy_n(v + 6 + i * 3, 3, l.around[i].begin());
    l.sky = v[33];
    if (dot(l.sun, l.sun) < 0.5f) return std::nullopt;
    l.sun = unit(l.sun);
    return l;
}

std::span<const uint32_t> LampGrid::at(float px, float pz) const {
    const float i = std::floor((px - x) / side), j = std::floor((pz - z) / side);
    if (!(i >= 0 && j >= 0 && i < static_cast<float>(across) && j < static_cast<float>(down))) return {};
    const size_t cell = static_cast<size_t>(j) * across + static_cast<size_t>(i);
    return std::span(cells).subspan(size_t{across} * down * 2 + cells[cell * 2], cells[cell * 2 + 1]);
}

std::shared_ptr<const TrackModel> TrackModel::open(const std::filesystem::path& path, uint32_t time, const TrackLight& light, std::string& why) {
    auto t = std::make_shared<TrackModel>();
    t->file = gt::track::File::open(path, why);
    if (t->file == nullptr) return nullptr;
    const gt::track::Table& table = t->file->table();
    if (time >= table.times.size()) return why = "it has no such time of day", nullptr;
    t->time = time;
    t->light = light;
    t->exposure = table.times[time].exposure;
    t->lamps_on = table.times[time].lamps_on != 0;
    uint32_t mesh = 0;
    for (const gt::track::Model& m : table.models) {
        Model& out = t->models.emplace_back();
        out.levels = m.levels;
        for (size_t l = 0; l < m.levels; ++l) {
            out.level[l] = {mesh, m.meshes[l], m.until[l]};
            mesh += m.meshes[l];
        }
    }
    for (const gt::track::Mesh& m : table.meshes) {
        t->first_vertex.push_back(static_cast<uint32_t>(t->vertices));
        t->first_index.push_back(static_cast<uint32_t>(t->indices));
        t->vertices += m.vertices;
        t->indices += m.indices;
    }
    for (const gt::track::Placed& p : table.placed) {
        const gt::track::Model& m = table.models[p.model];
        Ball& b = t->balls.emplace_back();
        Vec half, middle;
        for (size_t a = 0; a < 3; ++a) half[a] = (m.high[a] - m.low[a]) / 2, middle[a] = (m.high[a] + m.low[a]) / 2;
        // The box's corners turned and stretched: the farthest of them from the middle.
        const Vec rows[3] = {{p.matrix[0][0], p.matrix[0][1], p.matrix[0][2]}, {p.matrix[1][0], p.matrix[1][1], p.matrix[1][2]}, {p.matrix[2][0], p.matrix[2][1], p.matrix[2][2]}};
        for (size_t r = 0; r < 3; ++r) b.centre[r] = dot(rows[r], middle) + p.matrix[r][3];
        for (int c = 0; c < 4; ++c) {
            const Vec corner{half[0], (c & 1) != 0 ? half[1] : -half[1], (c & 2) != 0 ? half[2] : -half[2]};
            const Vec at{dot(rows[0], corner), dot(rows[1], corner), dot(rows[2], corner)};
            b.radius = std::max(b.radius, std::sqrt(dot(at, at)));
        }
        b.scale = std::cbrt(dot(rows[0], cross(rows[1], rows[2])));
    }
    if (t->lamps_on)
        for (const gt::track::Lamp& l : table.lamps) t->lamps.push_back(lamp_of(l));
    // The author's exposure is on all light of this time; the sky's is in `light` already.
    for (TrackLamp& l : t->lamps)
        for (int c = 0; c < 3; ++c) l.colour[c] *= t->exposure;
    t->grid = grid_of(t->lamps);
    return t;
}

void TrackModel::gather(const View& view, uint32_t first, uint32_t most, std::vector<uint32_t>& seen, std::vector<TrackDraw>& draws) const {
    const std::span<const gt::track::Placed> placed = file->table().placed;
    // A picture has few of the thousands of placed models: they are collected with their version, then sorted by it.
    struct Found {
        uint32_t model, level, placed;
        float distance;
    };
    static thread_local std::vector<Found> found;
    found.clear();
    for (uint32_t n = 0; n < balls.size(); ++n) {
        const Ball& b = balls[n];
        bool outside = b.radius < view.least;
        for (const Plane& p : view.planes) outside |= p[0] * b.centre[0] + p[1] * b.centre[1] + p[2] * b.centre[2] + p[3] < -b.radius;
        if (outside) continue;
        const Vec way = minus(b.centre, view.eye);
        const float middle = std::sqrt(dot(way, way));
        const Model& m = models[placed[n].model];
        // A ground of hundreds of metres has its middle far away: what has one version is told by its near side.
        const float distance = (m.levels > 1 ? middle / b.scale : std::max(middle - b.radius, 0.0f)) * view.detail;
        uint32_t level = 0;
        while (level < m.levels && distance > m.level[level].until) ++level;
        if (level == m.levels) continue;
        found.push_back({placed[n].model, level, n, std::max(middle - b.radius, 0.0f)});
    }
    std::ranges::sort(found, [](const Found& a, const Found& b) { return std::tie(a.model, a.level, a.distance) < std::tie(b.model, b.level, b.distance); });
    const std::span<const gt::track::Mesh> meshes = file->table().meshes;
    const size_t before = draws.size();
    for (size_t from = 0, to; from < found.size(); from = to) {
        const Found& f = found[from];
        for (to = from; to < found.size() && found[to].model == f.model && found[to].level == f.level; ++to) {}
        const auto count = static_cast<uint32_t>(std::min<size_t>(to - from, most - std::min<size_t>(seen.size(), most)));
        if (count == 0) break;
        const uint32_t at = first + static_cast<uint32_t>(seen.size());
        for (size_t i = from; i < from + count; ++i) seen.push_back(found[i].placed);
        const Level& l = models[f.model].level[f.level];
        for (uint32_t k = l.first_mesh; k < l.first_mesh + l.meshes; ++k) draws.push_back({k, meshes[k].material, at, count, f.distance});
    }
    std::sort(draws.begin() + static_cast<std::ptrdiff_t>(before), draws.end(), [](const TrackDraw& a, const TrackDraw& b) { return a.distance < b.distance; });
}

bool SunView::follow(uint32_t which, const std::array<float, 3>& to_sun, const float eye[3]) {
    const float half = kHalf[which];
    texel = 2 * half / kSide;
    const float step = std::round(half / 8 / texel) * texel;
    const std::array<Vec, 3> axes = look_along({-to_sun[0], -to_sun[1], -to_sun[2]});
    std::array<int64_t, 3> now;
    Vec centre;
    for (size_t a = 0; a < 3; ++a) {
        now[a] = std::llround(dot(axes[a], {eye[0], eye[1], eye[2]}) / step);
        centre[a] = static_cast<float>(now[a]) * step;
    }
    if (now == square) return false;
    square = now;
    // What stands between here and the sun is drawn at the near end of the depth, however far it is.
    const float deep = half * 2 + 400;
    const Vec size{1 / half, 1 / half, 0.5f / deep};
    matrix = {};
    for (size_t r = 0; r < 3; ++r) {
        for (size_t c = 0; c < 3; ++c) matrix[c * 4 + r] = axes[r][c] * size[r];
        matrix[12 + r] = -centre[r] * size[r] + (r == 2 ? 0.5f : 0.0f);
    }
    matrix[15] = 1;
    return true;
}

std::array<Plane, 4> SunView::planes(uint32_t which) const {
    std::array<Plane, 4> out;
    for (size_t i = 0; i < 4; ++i) {
        const size_t r = i / 2;
        const float side = (i & 1) != 0 ? -1.0f : 1.0f, half = kHalf[which];
        out[i] = {side * matrix[r] * half, side * matrix[4 + r] * half, side * matrix[8 + r] * half, (side * matrix[12 + r] + 1) * half};
    }
    return out;
}

CarLamps lamps_on(const TrackModel& track, const float at[3]) {
    CarLamps out;
    std::array<float, 2> best{};
    for (const uint32_t n : track.grid.at(at[0], at[2])) {
        const TrackLamp& l = track.lamps[n];
        const Vec way = minus(l.at, at);
        const float square = dot(way, way), p = power(l, way, square);
        if (p * brightness(l) < 0.002f) continue;
        CarLamps::One one{{l.colour[0] * p, l.colour[1] * p, l.colour[2] * p}, unit(way)};
        float strength = p * brightness(l);
        // The weakest of the three is one of the others.
        for (size_t i = 0; i < 2; ++i)
            if (strength > best[i]) std::swap(strength, best[i]), std::swap(one, out.strongest[i]);
        for (size_t c = 0; c < 3; ++c) out.others[c] += one.colour[c];
        out.count = std::min(out.count + 1, 2u);
    }
    return out;
}

uint64_t picture_bytes(uint32_t width, uint32_t height, uint32_t cut) {
    uint64_t bytes = 0;
    for (uint32_t k = cut; k < picture_sizes(width, height); ++k)
        bytes += uint64_t{(std::max(width >> k, 1u) + 3) / 4} * ((std::max(height >> k, 1u) + 3) / 4) * 16;
    return bytes;
}

std::optional<std::vector<uint8_t>> picture_cuts(std::span<const gt::track::Picture> pictures, uint64_t sky_bytes, uint64_t bytes) {
    constexpr uint32_t kLeast = 64;
    std::vector<uint8_t> cuts(pictures.size());
    std::vector<std::pair<uint32_t, uint32_t>> sides;  // a heap: the longest side now, the picture
    uint64_t all = sky_bytes;
    for (uint32_t n = 0; n < pictures.size(); ++n) {
        all += picture_bytes(pictures[n].width, pictures[n].height);
        sides.emplace_back(std::max(pictures[n].width, pictures[n].height), n);
    }
    std::ranges::make_heap(sides);
    while (all > bytes) {
        if (sides.empty() || sides.front().first <= kLeast) return std::nullopt;
        std::ranges::pop_heap(sides);
        auto& [side, n] = sides.back();
        all -= picture_bytes(pictures[n].width, pictures[n].height, cuts[n]);
        all += picture_bytes(pictures[n].width, pictures[n].height, ++cuts[n]);
        side /= 2;
        std::ranges::push_heap(sides);
    }
    return cuts;
}

std::vector<std::vector<uint32_t>> mirrored_sky(std::span<const uint32_t> sky, uint32_t width, uint32_t height, float most) {
    const auto open = [](uint32_t v) {
        const float scale = std::ldexp(1.0f, static_cast<int>(v >> 27) - 24);
        return std::array<float, 3>{static_cast<float>(v & 511u) * scale, static_cast<float>(v >> 9 & 511u) * scale, static_cast<float>(v >> 18 & 511u) * scale};
    };
    const auto pack = [](const std::array<float, 3>& c) {
        const float top = std::max({c[0], c[1], c[2], 1e-6f});
        int e = std::max(std::ilogb(top) + 1, -15);
        if (std::lround(std::ldexp(top, 9 - e)) > 511) ++e;
        const auto part = [&](float v) { return static_cast<uint32_t>(std::lround(std::ldexp(v, 9 - e))) & 511u; };
        return part(c[0]) | part(c[1]) << 9 | part(c[2]) << 18 | static_cast<uint32_t>(e + 15) << 27;
    };
    const uint32_t step = std::max(width / 1024, 1u);
    uint32_t w = width / step, h = std::max(height / step, 1u);
    std::vector<std::array<float, 3>> now(size_t{w} * h);
    for (uint32_t y = 0; y < h * step; ++y)
        for (uint32_t x = 0; x < w * step; ++x) {
            std::array<float, 3> c = open(sky[size_t{y} * width + x]);
            const float top = std::max({c[0], c[1], c[2]}), less = (top > most ? most / top : 1.0f) / static_cast<float>(step * step);
            auto& to = now[size_t{y / step} * w + x / step];
            for (size_t k = 0; k < 3; ++k) to[k] += c[k] * less;
        }
    std::vector<std::vector<uint32_t>> out;
    for (;;) {
        auto& px = out.emplace_back(now.size());
        std::ranges::transform(now, px.begin(), pack);
        if (w == 1 && h == 1) return out;
        const uint32_t nw = std::max(w / 2, 1u), nh = std::max(h / 2, 1u);
        std::vector<std::array<float, 3>> next(size_t{nw} * nh);
        for (uint32_t y = 0; y < nh; ++y)
            for (uint32_t x = 0; x < nw; ++x)
                for (uint32_t k = 0; k < 4; ++k) {
                    const auto& c = now[size_t{std::min(y * 2 + k / 2, h - 1)} * w + std::min(x * 2 + k % 2, w - 1)];
                    for (size_t i = 0; i < 3; ++i) next[size_t{y} * nw + x][i] += c[i] / 4;
                }
        now = std::move(next);
        w = nw, h = nh;
    }
}

} // namespace gt::platform
