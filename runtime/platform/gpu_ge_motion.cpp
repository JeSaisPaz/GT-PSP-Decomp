#include "platform/gpu_ge_motion.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <unordered_map>

namespace gt::platform {
namespace {

// Another view, not a motion: more than 17 degrees or 5 m (1,080 km/h) in a game frame, or that much more than in the
// one before. The second pair finds cuts between cameras that are close, as on the bumper and behind the car.
constexpr float kCutAngle = 0.3f, kCutMove = 5.0f, kCutAngleChange = 0.1f, kCutMoveChange = 1.0f;
constexpr float kCutZoom = 1.15f;
constexpr float kJump = 5.0f;  // metres an object moves by itself at most
constexpr float kSpin = 0.35f;  // radians; matrices further apart shrink what lies between them

struct Affine {
    float m[3][4];
};
Affine of(const float w[3][4]) {
    Affine a;
    std::memcpy(a.m, w, sizeof a.m);
    return a;
}
Affine operator*(const Affine& a, const Affine& b) {
    Affine r;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j)
            r.m[i][j] = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j] + a.m[i][2] * b.m[2][j] + (j == 3 ? a.m[i][3] : 0.0f);
    return r;
}
bool invert(const Affine& a, Affine& r) {
    const auto& m = a.m;
    const auto minor = [&](int i, int j) {
        const int p = (i + 1) % 3, q = (i + 2) % 3, s = (j + 1) % 3, t = (j + 2) % 3;
        return m[p][s] * m[q][t] - m[p][t] * m[q][s];
    };
    const float det = m[0][0] * minor(0, 0) + m[0][1] * minor(0, 1) + m[0][2] * minor(0, 2);
    if (!(std::fabs(det) > 1e-12f)) return false;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) r.m[i][j] = minor(j, i) / det;
        r.m[i][3] = -(r.m[i][0] * m[0][3] + r.m[i][1] * m[1][3] + r.m[i][2] * m[2][3]);
    }
    return true;
}
float difference(const Affine& a, const Affine& b) {
    float worst = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j) worst = std::max(worst, std::fabs(a.m[i][j] - b.m[i][j]));
    return worst;
}

float length(const float v[3]) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }
float angle_of(const Affine& a) {
    return std::acos(std::clamp((a.m[0][0] + a.m[1][1] + a.m[2][2] - 1.0f) / 2.0f, -1.0f, 1.0f));
}

Pose pose_of(const GeDraw& d) {
    Pose p;
    std::memcpy(p.world, d.world, sizeof p.world);
    std::memcpy(p.view, d.view, sizeof p.view);
    std::memcpy(p.proj, d.proj, sizeof p.proj);
    std::memcpy(p.texm, d.texm, sizeof p.texm);
    std::memcpy(p.uv, d.uv, sizeof p.uv);
    return p;
}

// One camera: what is drawn with the same projection and viewport.
struct Camera {
    const GeDraw* first;
    std::vector<std::pair<uint32_t, uint32_t>> pairs;  // newer and older batch of a mesh
    Affine motion{{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}};
    bool known = false;
    bool sees(const GeDraw& d) const {
        return std::memcmp(first->proj, d.proj, sizeof d.proj) == 0 && std::memcmp(first->vp_scale, d.vp_scale, 3 * sizeof(float)) == 0 &&
               std::memcmp(first->vp_centre, d.vp_centre, 3 * sizeof(float)) == 0;
    }
};

// The motion most of the camera's meshes share: the best of a few of them, judged by a sample.
void find_camera_motion(Camera& c, const FrameDraws& older, const FrameDraws& newer) {
    constexpr size_t kCandidates = 16, kJudges = 64;
    const size_t n = c.pairs.size();
    size_t best = 0;
    for (size_t k = 0; k < std::min(n, kCandidates); ++k) {
        const auto [now, before] = c.pairs[k * n / std::min(n, kCandidates)];
        Affine inverse;
        if (!invert(of(newer.draws[now].world), inverse)) continue;
        const Affine motion = of(older.draws[before].world) * inverse;
        size_t agree = 0;
        for (size_t j = 0; j < std::min(n, kJudges); ++j) {
            const auto [a, b] = c.pairs[j * n / std::min(n, kJudges)];
            const Affine want = of(older.draws[b].world);
            agree += difference(motion * of(newer.draws[a].world), want) < 0.002f * (1.0f + std::fabs(want.m[2][3]));
        }
        if (agree <= best) continue;
        best = agree;
        c.motion = motion;
        c.known = true;
    }
}

} // namespace

uint32_t pictures_per_frame(uint32_t rate, float frame) {
    if (rate % 60u != 0u) return 0u;
    // Whole vblanks: a frame that arrives a few milliseconds off is not another length.
    return rate / 60u * static_cast<uint32_t>(std::max(1L, std::lround(frame * 59.94f)));
}

float picture_time(uint32_t rate, float frame, float since) {
    const uint32_t k = pictures_per_frame(rate, frame);
    if (k == 0u) return std::clamp(since / frame, 0.0f, 1.0f);
    const long shown = std::max(0L, std::lround(since * static_cast<float>(rate)));  // the wake-up's jitter is rounded away
    return std::min(static_cast<float>(shown + 1) / static_cast<float>(k), 1.0f);
}

Motion find_motion(const FrameDraws& older, const FrameDraws& newer, const Motion* before) {
    Motion out;
    std::unordered_map<uint64_t, std::vector<uint32_t>> meshes;  // batches of the older frame, last first
    for (size_t i = older.ids.size(); i-- > 0;)
        if (older.ids[i] != 0) meshes[older.ids[i]].push_back(static_cast<uint32_t>(i));

    std::vector<Camera> cameras;
    std::vector<uint32_t> camera_of(newer.draws.size());
    std::vector<int64_t> match(newer.draws.size(), -1);
    for (uint32_t i = 0; i < newer.draws.size(); ++i) {
        const GeDraw& d = newer.draws[i];
        if (newer.ids[i] == 0) continue;
        const auto at = std::find_if(cameras.begin(), cameras.end(), [&](const Camera& c) { return c.sees(d); });
        camera_of[i] = static_cast<uint32_t>(at - cameras.begin());
        if (at == cameras.end()) cameras.push_back({&d, {}});
        const auto it = meshes.find(newer.ids[i]);
        if (it == meshes.end() || it->second.empty()) continue;
        match[i] = it->second.back();
        it->second.pop_back();
        cameras[camera_of[i]].pairs.emplace_back(i, static_cast<uint32_t>(match[i]));
        ++out.matched;
    }
    const Camera* main = nullptr;  // the one with the largest picture: the mirror looks back and may show more meshes
    const auto width = [](const Camera& c) { return c.first->proj[3][3] == 0.0f ? c.first->vp_scale[0] : 0.0f; };  // 0: flat
    size_t meshes_drawn = 0;
    for (const uint64_t id : newer.ids) meshes_drawn += id != 0;
    for (Camera& c : cameras) {
        find_camera_motion(c, older, newer);
        if (c.known && (main == nullptr || std::pair(width(c), c.pairs.size()) > std::pair(width(*main), main->pairs.size()))) main = &c;
    }
    if (main != nullptr) {
        const Affine& m = main->motion;
        out.known = true;
        out.angle = angle_of(m);
        for (int i = 0; i < 3; ++i) out.move[i] = m.m[i][3];
        const GeDraw& was = older.draws[main->pairs[0].second];
        const float zoom = main->first->proj[1][1] / was.proj[1][1];
        out.cut = out.angle > kCutAngle || length(out.move) > kCutMove || !(zoom < kCutZoom && zoom > 1.0f / kCutZoom);
        if (before != nullptr && before->known && !before->cut) {
            const float change[3] = {out.move[0] - before->move[0], out.move[1] - before->move[1], out.move[2] - before->move[2]};
            out.cut |= length(change) > kCutMoveChange || out.angle > before->angle + kCutAngleChange;
        }
    }
    out.cut |= meshes_drawn >= 50 && out.matched * 3 < meshes_drawn;

    out.from.reserve(newer.draws.size());
    for (uint32_t i = 0; i < newer.draws.size(); ++i) {
        const GeDraw& d = newer.draws[i];
        const auto was = static_cast<size_t>(match[i]);
        Pose p = pose_of(match[i] >= 0 ? older.draws[was] : d);
        if (newer.ids[i] != 0 && cameras[camera_of[i]].known) {
            // Where it was if only the camera moved.
            const Affine still = cameras[camera_of[i]].motion * of(d.world);
            const bool rewritten = match[i] >= 0 && newer.contents[i] != older.contents[was] &&
                                   std::memcmp(d.world, older.draws[was].world, sizeof d.world) == 0;
            const float own[3] = {p.world[0][3] - still.m[0][3], p.world[1][3] - still.m[1][3], p.world[2][3] - still.m[2][3]};
            Affine turn;
            if (match[i] < 0 || rewritten || length(own) > kJump) {
                std::memcpy(p.world, still.m, sizeof p.world);
            } else if (invert(still, turn) && angle_of(of(p.world) * turn) > kSpin) {
                for (int k = 0; k < 3; ++k) std::memcpy(p.world[k], still.m[k], 3 * sizeof(float));  // wheels
            }
        }
        for (int k = 0; k < 4; ++k)  // a texture that scrolls starts over at some point
            if (std::fabs(p.uv[k] - d.uv[k]) > 0.5f) p.uv[k] = d.uv[k];
        out.from.push_back(p);
    }
    return out;
}

} // namespace gt::platform
