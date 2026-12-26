// sceMpeg HLE for GT PSP (MIT).
//
// Behaviour follows the public PSPSDK interface (BSD facts), the community
// PPSSPP documentation and the boot trace (return values/state); this is an
// independent implementation for the GT Beyond runtime. The ringbuffer callback is
// invoked as a guest call so GT's PSMF.PRX callback can perform its own file I/O.
#include "hle/hle.hpp"
#include "hle/avc_decode.hpp"
#include "hle/atrac3p.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

namespace gt::hle {
namespace {

// sceMpeg error codes (PSPSDK + PPSSPP facts).
constexpr std::uint32_t kErrIllegalAddress = 0x800200D3u;
constexpr std::uint32_t kErrMpegNoMemory = 0x80610022u;
constexpr std::uint32_t kErrMpegBadVersion = 0x80610002u;
constexpr std::uint32_t kErrMpegInvalidStream = 0x806101FEu;
constexpr std::uint32_t kErrMpegBadArg = 0x80610103u;
constexpr std::uint32_t kErrMpegNoData = 0x80618001u;
constexpr std::uint32_t kErrMpegNotInit = 0x80618009u;
constexpr std::uint32_t kErrMpegAvcFatal = 0x80628002u;


constexpr std::uint32_t kRingSize = 0x30u;
constexpr std::uint32_t kPacketSize = 2048u;
constexpr std::uint32_t kPsmfHeaderSize = 0x800u;
constexpr std::uint32_t kPsmfTimestampStepVideo = 3003u;
constexpr std::uint32_t kPsmfTimestampStepAudio = 4180u;
constexpr std::uint32_t kDefaultFirstTimestamp = 90000u;

// SceMpegRingbuffer offsets.
constexpr std::uint32_t kRingPackets = 0x00u;
constexpr std::uint32_t kRingPacketsRead = 0x04u;
constexpr std::uint32_t kRingWritePos = 0x08u;
constexpr std::uint32_t kRingPacketsAvail = 0x0Cu;
constexpr std::uint32_t kRingPacketSize = 0x10u;
constexpr std::uint32_t kRingData = 0x14u;
constexpr std::uint32_t kRingCallback = 0x18u;
constexpr std::uint32_t kRingCallbackArg = 0x1Cu;
constexpr std::uint32_t kRingDataUpper = 0x20u;
constexpr std::uint32_t kRingMpeg = 0x28u;
constexpr std::uint32_t kRingGp = 0x2Cu;

// SceMpegAu offsets; 64-bit timestamps are stored high word first in guest RAM.
constexpr std::uint32_t kAuPts = 0x00u;
constexpr std::uint32_t kAuDts = 0x08u;
constexpr std::uint32_t kAuEsBuffer = 0x10u;
constexpr std::uint32_t kAuEsSize = 0x14u;
constexpr std::uint32_t kAuSize = 0x18u;

std::uint32_t read_be32(const std::uint8_t *p) {
    return (static_cast<std::uint32_t>(p[0]) << 24u) |
           (static_cast<std::uint32_t>(p[1]) << 16u) |
           (static_cast<std::uint32_t>(p[2]) << 8u) |
           static_cast<std::uint32_t>(p[3]);
}

std::uint32_t read_le32(const std::uint8_t *p) {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8u) |
           (static_cast<std::uint32_t>(p[2]) << 16u) |
           (static_cast<std::uint32_t>(p[3]) << 24u);
}

std::uint64_t psmf_timestamp(const std::uint8_t *p) {
    // 6-byte big-endian PSMF timestamp (48-bit value).
    return (static_cast<std::uint64_t>(p[0]) << 40u) |
           (static_cast<std::uint64_t>(p[1]) << 32u) |
           (static_cast<std::uint64_t>(p[2]) << 24u) |
           (static_cast<std::uint64_t>(p[3]) << 16u) |
           (static_cast<std::uint64_t>(p[4]) << 8u) |
           static_cast<std::uint64_t>(p[5]);
}

struct PsmfStream {
    std::uint8_t stream_id{};
    std::uint8_t private_id{};
    std::int32_t type{-1};   // 0 AVC, 1 ATRAC, 2 PCM
    std::uint32_t channel{};
    std::uint32_t ep_offset{};
    std::uint32_t ep_entries{};
    std::uint32_t width{};
    std::uint32_t height{};
    std::uint32_t audio_channels{};
    std::uint32_t audio_freq_code{};
};

struct PsmfHeader {
    std::uint32_t version{};
    std::uint32_t stream_offset{};
    std::uint32_t stream_size{};
    std::uint64_t start_time64{};
    std::uint64_t end_time64{};
    std::uint32_t start_time{};
    std::uint32_t end_time{};
    std::vector<PsmfStream> streams;
    std::vector<std::uint8_t> raw;
};

enum class PsmfParse : int { Ok = 0, BadMagic, BadVersion, BadTable };

PsmfParse parse_psmf(const std::vector<std::uint8_t> &bytes, PsmfHeader &out) {
    out = PsmfHeader{};
    if (bytes.size() < 0x82u) return PsmfParse::BadMagic;
    if (std::memcmp(bytes.data(), "PSMF", 4u) != 0) return PsmfParse::BadMagic;
    out.version = read_le32(bytes.data() + 4u);
    if (out.version == 0u) return PsmfParse::BadVersion;
    out.stream_offset = read_be32(bytes.data() + 0x08u);
    out.stream_size = read_be32(bytes.data() + 0x0Cu);
    if (bytes.size() >= 0x60u) {
        out.start_time64 = psmf_timestamp(bytes.data() + 0x54u);
        out.end_time64 = psmf_timestamp(bytes.data() + 0x5Au);
        out.start_time = static_cast<std::uint32_t>(out.start_time64);
        out.end_time = static_cast<std::uint32_t>(out.end_time64);
    }
    const std::uint32_t count = (static_cast<std::uint32_t>(bytes[0x80u]) << 8u) | bytes[0x81u];
    if (0x82u + static_cast<std::size_t>(count) * 16u > bytes.size()) return PsmfParse::BadTable;
    out.streams.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::size_t at = 0x82u + static_cast<std::size_t>(i) * 16u;
        PsmfStream s;
        s.stream_id = bytes[at + 0u];
        s.private_id = bytes[at + 1u];
        if ((s.stream_id & 0xF0u) == 0xE0u) {
            s.type = 0;
            s.channel = s.stream_id & 0x0Fu;
            s.ep_offset = read_be32(bytes.data() + at + 4u);
            s.ep_entries = read_be32(bytes.data() + at + 8u);
            s.width = static_cast<std::uint32_t>(bytes[at + 12u]) * 16u;
            s.height = static_cast<std::uint32_t>(bytes[at + 13u]) * 16u;
        } else if (s.stream_id == 0xBDu) {
            s.type = (s.private_id & 0xF0u) != 0u ? 2 : 1;
            s.channel = s.private_id & 0x0Fu;
            s.audio_channels = bytes[at + 14u];
            s.audio_freq_code = bytes[at + 15u];
        }
        out.streams.push_back(s);
    }
    out.raw = bytes;
    return PsmfParse::Ok;
}

bool read_psmf_bytes(psprecomp::Runtime &rt, std::uint32_t address, std::vector<std::uint8_t> &out) {
    std::size_t length = 0;
    if (rt.memory().contains(address, kPsmfHeaderSize)) {
        length = kPsmfHeaderSize;
    } else if (rt.memory().contains(address, 0x82u)) {
        length = 0x82u;
    } else {
        return false;
    }
    out.resize(length);
    rt.memory().copy_out(address, out);
    return true;
}

struct MpegState {
    std::uint32_t handle{};
    std::uint32_t mpeg_ptr{};
    std::uint32_t ring{};
    std::uint32_t frame_width{};
    std::uint32_t pixel_mode{3};  // 3 = 8888 (default)
    bool avc_es_buffer[2]{false, false};
    bool video_end{false};
    std::vector<std::uint32_t> stream_ids;
    std::unordered_map<std::uint32_t, std::uint32_t> stream_nums;  // stream id -> RegistStream num
    PsmfHeader header;
    bool header_known{false};
    std::uint32_t video_count{};
    std::uint32_t audio_count{};
    std::uint32_t avc_ring_consumed{};
    GtAvcDecoder *avc{};
    std::uint64_t avc_fed_bytes{};
    bool avc_flushed{};
    PsmfAudio audio;
};

std::unordered_map<std::uint32_t, MpegState> g_mpeg;             // key: SceMpeg handle
std::unordered_map<std::uint32_t, std::uint32_t> g_mpeg_alias;    // pointer/handle -> handle
std::uint32_t g_next_stream_id = 1u;

std::uint32_t resolve_mpeg(psprecomp::Runtime &rt, std::uint32_t arg) {
    if (g_mpeg.find(arg) != g_mpeg.end()) return arg;
    if (const auto a = g_mpeg_alias.find(arg); a != g_mpeg_alias.end() &&
        g_mpeg.find(a->second) != g_mpeg.end()) {
        return a->second;
    }
    if (rt.memory().contains(arg, 4u)) {
        const std::uint32_t value = rt.memory().load32(arg);
        if (g_mpeg.find(value) != g_mpeg.end()) return value;
    }
    return 0u;
}

MpegState *find_mpeg(psprecomp::Runtime &rt, std::uint32_t arg) {
    const std::uint32_t key = resolve_mpeg(rt, arg);
    if (key == 0u) return nullptr;
    const auto it = g_mpeg.find(key);
    return it != g_mpeg.end() ? &it->second : nullptr;
}

void destroy_avc(MpegState *ctx) {
    if (ctx != nullptr && ctx->avc != nullptr) {
        gt_avc_destroy(ctx->avc);
        ctx->avc = nullptr;
    }
}

void erase_mpeg(std::uint32_t handle) {
    if (const auto it = g_mpeg.find(handle); it != g_mpeg.end()) destroy_avc(&it->second);
    g_mpeg.erase(handle);
    for (auto it = g_mpeg_alias.begin(); it != g_mpeg_alias.end();) {
        if (it->second == handle) it = g_mpeg_alias.erase(it);
        else ++it;
    }
}

std::int64_t read_au_ts(psprecomp::Runtime &rt, std::uint32_t address) {
    const std::uint64_t hi = rt.memory().load32(address);
    const std::uint64_t lo = rt.memory().load32(address + 4u);
    return static_cast<std::int64_t>((hi << 32u) | lo);
}

void write_au_ts(psprecomp::Runtime &rt, std::uint32_t address, std::int64_t value) {
    const std::uint64_t bits = static_cast<std::uint64_t>(value);
    rt.memory().store32(address, static_cast<std::uint32_t>(bits >> 32u));
    rt.memory().store32(address + 4u, static_cast<std::uint32_t>(bits & 0xFFFFFFFFull));
}

void write_au(psprecomp::Runtime &rt, std::uint32_t au, std::int64_t pts, std::int64_t dts,
              std::uint32_t es_buffer, std::uint32_t es_size) {
    write_au_ts(rt, au + kAuPts, pts);
    write_au_ts(rt, au + kAuDts, dts);
    rt.memory().store32(au + kAuEsBuffer, es_buffer);
    rt.memory().store32(au + kAuEsSize, es_size);
}

void store_u32_if(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    if (address != 0u && rt.memory().contains(address, 4u)) rt.memory().store32(address, value);
}

const PsmfStream *video_stream(const MpegState *ctx) {
    if (ctx == nullptr || !ctx->header_known) return nullptr;
    for (const auto &s : ctx->header.streams) if (s.type == 0) return &s;
    return nullptr;
}

GtAvcDecoder *ensure_avc(MpegState *ctx) {
    if (ctx == nullptr || ctx->pixel_mode != 3u) return nullptr;
    if (ctx->avc != nullptr) return ctx->avc;
    const PsmfStream *video = video_stream(ctx);
    GtAvcConfig cfg{};
    cfg.width = (video != nullptr && video->width != 0u) ? video->width : 480u;
    cfg.height = (video != nullptr && video->height != 0u) ? video->height : 272u;
    cfg.frame_width = ctx->frame_width != 0u ? ctx->frame_width : cfg.width;
    cfg.pixel_mode = 3u;
    ctx->avc = gt_avc_create(&cfg);
    return ctx->avc;
}

void update_ring_from_avc(psprecomp::Runtime &rt, MpegState *ctx) {
    if (ctx == nullptr || ctx->avc == nullptr || !rt.memory().contains(ctx->ring, kRingSize)) return;
    // PPSSPP refreshes ring->packetsAvail from MediaEngine::getRemainSize():
    // occupied = bytes still in the input queue plus the 8192-byte AVIO read
    // buffer. MpegReadbuffer refills in 8192-byte (4-packet) pops, so the
    // visible free count releases 4-packet units; with the last pop's bytes
    // still counted as occupied, occupied_packets = fed - 4*floor(consumed/8192).
    const std::uint32_t packets = rt.memory().load32(ctx->ring + kRingPackets);
    const std::uint64_t fed = ctx->avc_fed_bytes / kPacketSize;
    std::uint64_t occupied = 0u;
    if (gt_avc_finished(ctx->avc) != 0) {
        occupied = 0u;  // video end: queue and AVIO buffer are drained
    } else {
        const std::uint64_t consumed = gt_avc_consumed_bytes(ctx->avc);
        const std::uint64_t released = 4ull * (consumed / 8192ull);
        occupied = fed > released ? fed - released : 0u;
    }
    if (occupied > packets) occupied = packets;
    rt.memory().store32(ctx->ring + kRingPacketsAvail, static_cast<std::uint32_t>(occupied));
}

std::uint32_t first_timestamp(const MpegState *ctx) {
    if (ctx != nullptr && ctx->header_known && ctx->header.start_time != 0u) return ctx->header.start_time;
    return kDefaultFirstTimestamp;
}

std::uint64_t stream_duration(const MpegState *ctx) {
    if (ctx == nullptr || !ctx->header_known) return 0u;
    if (ctx->header.end_time64 > ctx->header.start_time64) {
        return ctx->header.end_time64 - ctx->header.start_time64;
    }
    if (ctx->header.end_time > ctx->header.start_time) {
        return static_cast<std::uint64_t>(ctx->header.end_time) - ctx->header.start_time;
    }
    return 0u;
}

std::uint32_t video_frame_count(const MpegState *ctx) {
    const std::uint64_t duration = stream_duration(ctx);
    if (duration == 0u) return 0u;
    return static_cast<std::uint32_t>(duration / kPsmfTimestampStepVideo);
}

std::uint32_t audio_au_count(const MpegState *ctx) {
    const std::uint64_t duration = stream_duration(ctx);
    if (duration == 0u) return 0u;
    return static_cast<std::uint32_t>(duration / kPsmfTimestampStepAudio);
}

void consume_ring_packets(psprecomp::Runtime &rt, MpegState *ctx, std::uint32_t packets) {
    if (ctx == nullptr || packets == 0u || !rt.memory().contains(ctx->ring, kRingSize)) return;
    const std::int32_t avail = static_cast<std::int32_t>(rt.memory().load32(ctx->ring + kRingPacketsAvail));
    if (avail <= 0) return;
    const std::int32_t left = std::max(0, avail - static_cast<std::int32_t>(packets));
    rt.memory().store32(ctx->ring + kRingPacketsAvail, static_cast<std::uint32_t>(left));
}

bool stream_registered(const MpegState *ctx, std::uint32_t stream_id) {
    if (ctx == nullptr) return false;
    return std::find(ctx->stream_ids.begin(), ctx->stream_ids.end(), stream_id) != ctx->stream_ids.end();
}

bool store_header_in_mpeg(MpegState *ctx, const PsmfHeader &header) {
    if (ctx == nullptr) return false;
    ctx->header = header;
    ctx->header_known = true;
    return true;
}

// Queue one ringbuffer callback as a deferred guest call (HLE Put semantics);
// Put returns only after the callback finishes and the ring is updated.

std::uint32_t mpeg_query_mem_size() { return 0x10000u; }

}  // namespace

void register_mpeg(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };

    // ---------------- sceMpeg ----------------
    reg("sceMpeg", 0x682A619Bu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
    reg("sceMpeg", 0x874624D6u, [](Runtime &, AllegrexContext &ctx) {
        for (auto &entry : g_mpeg) destroy_avc(&entry.second);
        g_mpeg.clear();
        g_mpeg_alias.clear();
        if (gt::core::virtual_time_us() >= 100000000ull) gt::hle::g_movie_finished = true;
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0xD7A29F46u, [](Runtime &, AllegrexContext &ctx) {
        // sceMpegRingbufferQueryMemSize(packets) = packets * (2048 + 104)
        const std::int32_t packets = static_cast<std::int32_t>(ctx.gpr[4]);
        const std::int64_t bytes = static_cast<std::int64_t>(packets) * (2048 + 104);
        ctx.set_gpr(2, static_cast<std::uint32_t>(bytes));
    });
    reg("sceMpeg", 0x37295ED8u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegRingbufferConstruct(ring, numPackets, data, size, callback, callbackArg)
        const std::uint32_t ring = ctx.gpr[4];
        const std::int32_t packets = static_cast<std::int32_t>(ctx.gpr[5]);
        const std::uint32_t data = ctx.gpr[6];
        const std::int32_t size = static_cast<std::int32_t>(ctx.gpr[7]);
        const std::uint32_t callback = ctx.gpr[8];
        const std::uint32_t callback_arg = ctx.gpr[9];
        if (!rt.memory().contains(ring, kRingSize)) { ctx.set_gpr(2, kErrIllegalAddress); return; }
        if (packets < 0 || size < 0 ||
            static_cast<std::uint64_t>(packets) * (2048u + 104u) > static_cast<std::uint64_t>(size)) {
            ctx.set_gpr(2, kErrMpegNoMemory);
            return;
        }
        const std::uint64_t data_bytes = static_cast<std::uint64_t>(packets) * kPacketSize;
        if (!rt.memory().contains(data, static_cast<std::size_t>(data_bytes))) {
            ctx.set_gpr(2, kErrIllegalAddress);
            return;
        }
        rt.memory().zero(ring, kRingSize);
        rt.memory().store32(ring + kRingPackets, static_cast<std::uint32_t>(packets));
        rt.memory().store32(ring + kRingPacketsRead, 0u);
        rt.memory().store32(ring + kRingWritePos, 0u);
        rt.memory().store32(ring + kRingPacketsAvail, 0u);
        rt.memory().store32(ring + kRingPacketSize, kPacketSize);
        rt.memory().store32(ring + kRingData, data);
        rt.memory().store32(ring + kRingCallback, callback);
        rt.memory().store32(ring + kRingCallbackArg, callback_arg);
        rt.memory().store32(ring + kRingDataUpper, data + static_cast<std::uint32_t>(data_bytes));
        rt.memory().store32(ring + kRingGp, ctx.gpr[28]);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x13407F13u, [](Runtime &, AllegrexContext &ctx) {
        // sceMpegRingbufferDestruct: no-op
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0xC132E22Fu, [](Runtime &, AllegrexContext &ctx) {
        // sceMpegQueryMemSize(mode)
        ctx.set_gpr(2, mpeg_query_mem_size());
    });
    reg("sceMpeg", 0xD8C5F121u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegCreate(mpegPtr, dataPtr, size, ring, frameWidth, mode, ddrTop)
        const std::uint32_t mpeg_ptr = ctx.gpr[4];
        const std::uint32_t data = ctx.gpr[5];
        const std::int32_t size = static_cast<std::int32_t>(ctx.gpr[6]);
        const std::uint32_t ring = ctx.gpr[7];
        if (!rt.memory().contains(mpeg_ptr, 4u) || !rt.memory().contains(ring, kRingSize)) {
            ctx.set_gpr(2, kErrMpegBadArg);
            return;
        }
        if (size < static_cast<std::int32_t>(mpeg_query_mem_size())) {
            ctx.set_gpr(2, kErrMpegNoMemory);
            return;
        }
        const std::uint32_t handle = data + 0x30u;
        if (!rt.memory().contains(handle, 24u)) {
            ctx.set_gpr(2, kErrIllegalAddress);
            return;
        }
        rt.memory().store32(mpeg_ptr, handle);
        static const std::uint8_t magic[8] = {'L','I','B','M','P','E','G',0};
        static const std::uint8_t version[4] = {'0','0','1',0};
        rt.memory().copy_in(handle + 0u, std::span<const std::uint8_t>(magic, 8));
        rt.memory().copy_in(handle + 8u, std::span<const std::uint8_t>(version, 4));
        rt.memory().store32(handle + 12u, 0xFFFFFFFFu);
        rt.memory().store32(handle + 16u, ring);
        rt.memory().store32(handle + 20u, rt.memory().load32(ring + kRingDataUpper));
        rt.memory().store32(ring + kRingMpeg, mpeg_ptr);
        rt.memory().store32(ring + kRingPacketsAvail, 0u);
        MpegState state;
        state.handle = handle;
        state.mpeg_ptr = mpeg_ptr;
        state.ring = ring;
        state.frame_width = ctx.gpr[8];
        state.pixel_mode = 3u;
        g_mpeg[handle] = std::move(state);
        g_mpeg_alias[mpeg_ptr] = handle;
        g_mpeg_alias[handle] = handle;
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x606A4649u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegDelete(mpegPtr)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        const std::uint32_t handle = state->handle;
        const std::uint32_t ring = state->ring;
        destroy_avc(state);
        erase_mpeg(handle);
        if (rt.memory().contains(ring, kRingSize)) rt.memory().store32(ring + kRingMpeg, 0u);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0xA11C7026u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegAvcDecodeMode(mpegPtr, modeAddr): { mode, pixelMode }
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        const std::uint32_t mode_ptr = ctx.gpr[5];
        if (state == nullptr || !rt.memory().contains(mode_ptr, 8u)) {
            ctx.set_gpr(2, kErrMpegBadArg);
            return;
        }
        const std::uint32_t pixel_mode = rt.memory().load32(mode_ptr + 4u);
        if (pixel_mode > 3u) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        if (state->pixel_mode != pixel_mode || pixel_mode != 3u) destroy_avc(state);
        state->pixel_mode = pixel_mode;
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x4571CC64u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegAvcDecodeFlush(mpegPtr, ...)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        if (state != nullptr && state->avc != nullptr) {
            gt_avc_flush(state->avc);
            state->avc_flushed = true;
        }
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x707B7629u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
    reg("sceMpeg", 0x21FF80E4u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegQueryStreamOffset(mpegPtr, header, outOffset)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        const std::uint32_t header_ptr = ctx.gpr[5];
        const std::uint32_t out = ctx.gpr[6];
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        if (!rt.memory().contains(out, 4u)) { ctx.set_gpr(2, kErrMpegBadArg); return; }
        std::vector<std::uint8_t> bytes;
        PsmfHeader header;
        if (!read_psmf_bytes(rt, header_ptr, bytes)) { store_u32_if(rt, out, 0u); ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        const PsmfParse parsed = parse_psmf(bytes, header);
        if (parsed == PsmfParse::BadVersion) { store_u32_if(rt, out, 0u); ctx.set_gpr(2, kErrMpegBadVersion); return; }
        if (parsed != PsmfParse::Ok || header.stream_offset == 0u || (header.stream_offset & 2047u) != 0u) {
            store_u32_if(rt, out, 0u);
            ctx.set_gpr(2, kErrMpegInvalidStream);
            return;
        }
        store_header_in_mpeg(state, header);
        store_u32_if(rt, out, header.stream_offset);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x611E9E11u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegQueryStreamSize(header, outSize)
        const std::uint32_t header_ptr = ctx.gpr[4];
        const std::uint32_t out = ctx.gpr[5];
        if (!rt.memory().contains(out, 4u)) { ctx.set_gpr(2, kErrMpegBadArg); return; }
        std::vector<std::uint8_t> bytes;
        PsmfHeader header;
        if (!read_psmf_bytes(rt, header_ptr, bytes)) { store_u32_if(rt, out, 0u); ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        const PsmfParse parsed = parse_psmf(bytes, header);
        if (parsed == PsmfParse::BadVersion) { store_u32_if(rt, out, 0u); ctx.set_gpr(2, kErrMpegBadVersion); return; }
        if (parsed != PsmfParse::Ok || header.stream_offset == 0u || (header.stream_offset & 2047u) != 0u) {
            store_u32_if(rt, out, 0u);
            ctx.set_gpr(2, kErrMpegInvalidStream);
            return;
        }
        store_u32_if(rt, out, header.stream_size);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x42560F23u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegRegistStream(mpegPtr, type, num)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        const std::uint32_t id = g_next_stream_id++;
        state->stream_ids.push_back(id);
        state->stream_nums[id] = ctx.gpr[6];  // RegistStream num field; Get*Au writes it to AU esBuffer
        ctx.set_gpr(2, id);
    });
    reg("sceMpeg", 0x591A4AA2u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegUnRegistStream(mpegPtr, streamId)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        const std::uint32_t id = ctx.gpr[5];
        state->stream_ids.erase(std::remove(state->stream_ids.begin(), state->stream_ids.end(), id), state->stream_ids.end());
        state->stream_nums.erase(id);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0xA780CF7Eu, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegMallocAvcEsBuf(mpegPtr): returns slot 1/2 or 0
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        for (int i = 0; i < 2; ++i) {
            if (!state->avc_es_buffer[i]) {
                state->avc_es_buffer[i] = true;
                ctx.set_gpr(2, static_cast<std::uint32_t>(i + 1));
                return;
            }
        }
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0xCEB870B1u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegFreeAvcEsBuf(mpegPtr, buf)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        const std::uint32_t buf = ctx.gpr[5];
        if (state == nullptr || buf == 0u || buf > 2u) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        state->avc_es_buffer[buf - 1u] = false;
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0xF8DCB679u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegQueryAtracEsSize(mpegPtr, outEsSize, outOutputSize)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        store_u32_if(rt, ctx.gpr[5], 2112u);
        store_u32_if(rt, ctx.gpr[6], 8192u);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x167AFD9Eu, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegInitAu(mpegPtr, esBuffer, auPtr)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        const std::uint32_t es_buffer = ctx.gpr[5];
        const std::uint32_t au = ctx.gpr[6];
        if (state == nullptr || !rt.memory().contains(au, kAuSize)) { ctx.set_gpr(2, kErrMpegBadArg); return; }
        rt.memory().zero(au, kAuSize);
        const bool video_buf = (es_buffer == 1u || es_buffer == 2u) && state->avc_es_buffer[es_buffer - 1u];
        if (video_buf) {
            write_au(rt, au, 0, 0, 0u, 2048u);
        } else {
            write_au(rt, au, 0, -1, 0u, 2112u);
        }
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0xFE246728u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegGetAvcAu(mpegPtr, streamId, auPtr, attrPtr)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        const std::uint32_t stream_id = ctx.gpr[5];
        const std::uint32_t au = ctx.gpr[6];
        const std::uint32_t attr = ctx.gpr[7];
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        if (!rt.memory().contains(au, kAuSize)) { ctx.set_gpr(2, kErrMpegBadArg); return; }
        const std::uint32_t packetsRead = rt.memory().load32(state->ring + kRingPacketsRead);
        const std::uint32_t packetsAvail = rt.memory().load32(state->ring + kRingPacketsAvail);
        if (packetsRead == 0u || packetsAvail == 0u) {
            write_au_ts(rt, au + kAuPts, 0);
            write_au_ts(rt, au + kAuDts, 0);
            ctx.set_gpr(2, kErrMpegNoData);
            return;
        }
        if (!stream_registered(state, stream_id)) { ctx.set_gpr(2, 0xFFFFFFFFu); return; }
        const std::uint32_t frames = video_frame_count(state);
        const bool avc_eos = state->video_end ||
                             (state->avc != nullptr ? gt_avc_finished(state->avc) != 0
                                                    : (frames > 0u && state->video_count >= frames));
        if (avc_eos) {
            if (state->avc != nullptr) gt::hle::g_movie_eos = true;
            write_au_ts(rt, au + kAuPts,
                        static_cast<std::int64_t>(first_timestamp(state)) +
                            static_cast<std::int64_t>(state->video_count) * kPsmfTimestampStepVideo);
            write_au_ts(rt, au + kAuDts, -1);
            ctx.set_gpr(2, kErrMpegNoData);
            return;
        }
        const std::int64_t pts = static_cast<std::int64_t>(first_timestamp(state)) +
                                 static_cast<std::int64_t>(state->video_count) * kPsmfTimestampStepVideo;
        const std::int64_t dts = pts - static_cast<std::int64_t>(kPsmfTimestampStepVideo);
        write_au_ts(rt, au + kAuPts, pts);
        write_au_ts(rt, au + kAuDts, dts);
        const auto num_it = state->stream_nums.find(stream_id);
        rt.memory().store32(au + kAuEsBuffer, num_it != state->stream_nums.end() ? num_it->second : 0u);
        store_u32_if(rt, attr, 1u);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0xE1CE83A7u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegGetAtracAu(mpegPtr, streamId, auPtr, attrPtr)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        const std::uint32_t stream_id = ctx.gpr[5];
        const std::uint32_t au = ctx.gpr[6];
        const std::uint32_t attr = ctx.gpr[7];
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        if (!rt.memory().contains(au, kAuSize)) { ctx.set_gpr(2, kErrMpegBadArg); return; }
        const std::uint32_t packetsAvail = rt.memory().load32(state->ring + kRingPacketsAvail);
        if (packetsAvail == 0u) {
            write_au_ts(rt, au + kAuPts, 0);
            write_au_ts(rt, au + kAuDts, 0);
            ctx.set_gpr(2, kErrMpegNoData);
            return;
        }
        if (!stream_registered(state, stream_id)) { ctx.set_gpr(2, 0xFFFFFFFFu); return; }
        const std::uint32_t aus = audio_au_count(state);
        if (aus > 0u && state->audio_count >= aus) {
            write_au_ts(rt, au + kAuPts,
                        static_cast<std::int64_t>(first_timestamp(state)) +
                            static_cast<std::int64_t>(state->audio_count) * kPsmfTimestampStepAudio);
            write_au_ts(rt, au + kAuDts, -1);
            ctx.set_gpr(2, kErrMpegNoData);
            return;
        }
        const std::int64_t pts = static_cast<std::int64_t>(first_timestamp(state)) +
                                 static_cast<std::int64_t>(state->audio_count) * kPsmfTimestampStepAudio;
        write_au_ts(rt, au + kAuPts, pts);
        write_au_ts(rt, au + kAuDts, pts);
        const auto num_it = state->stream_nums.find(stream_id);
        rt.memory().store32(au + kAuEsBuffer, num_it != state->stream_nums.end() ? num_it->second : 0u);
        store_u32_if(rt, attr, 0u);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x0E3C2E9Du, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegAvcDecode(mpegPtr, auPtr, frameWidth, bufPtrPtr, statusPtr)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        const std::uint32_t au = ctx.gpr[5];
        std::uint32_t frame_width = ctx.gpr[6];
        const std::uint32_t buffer_ptr_ptr = ctx.gpr[7];
        const std::uint32_t status_ptr = ctx.gpr[8];
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        if (!rt.memory().contains(au, kAuSize) || !rt.memory().contains(buffer_ptr_ptr, 4u) ||
            !rt.memory().contains(status_ptr, 4u)) {
            ctx.set_gpr(2, kErrMpegBadArg);
            return;
        }
        if (state->video_end) {
            store_u32_if(rt, status_ptr, 0u);
            ctx.set_gpr(2, kErrMpegAvcFatal);
            return;
        }
        const PsmfStream *video = video_stream(state);
        const std::uint32_t height = (video != nullptr && video->height != 0u) ? video->height : 272u;
        if (frame_width == 0u) frame_width = state->frame_width != 0u ? state->frame_width
                                          : ((video != nullptr && video->width != 0u) ? video->width : 480u);
        const std::uint32_t dest = rt.memory().load32(buffer_ptr_ptr);
        if (GtAvcDecoder *avc = ensure_avc(state)) {
            if (!state->avc_flushed && state->header_known && state->header.stream_size > 0u &&
                state->avc_fed_bytes >= static_cast<std::uint64_t>(state->header.stream_size)) {
                gt_avc_flush(avc);
                state->avc_flushed = true;
            }
            GtAvcFrame frame{};
            const int got = gt_avc_decode(avc, &frame);
            if (got == 1) {
                const std::uint64_t frame_bytes =
                    static_cast<std::uint64_t>(frame.stride_bytes) * frame.height;
                if (dest != 0u && frame_bytes <= 0xFFFFFFFFull &&
                    rt.memory().contains(dest, static_cast<std::size_t>(frame_bytes))) {
                    rt.memory().copy_in(dest, std::span<const std::uint8_t>(
                                                  frame.data, static_cast<std::size_t>(frame_bytes)));
                }
                ++state->video_count;
                // Title-card movie frame (frame index 3730, note 61): reference
                // title state is 3 decodes later, before sceMpegFinish.
                if (state->video_count == 3733u) gt::hle::g_movie_title_ready = true;
                write_au_ts(rt, au + kAuPts,
                            static_cast<std::int64_t>(first_timestamp(state)) +
                                static_cast<std::int64_t>(state->video_count) * kPsmfTimestampStepVideo);
                store_u32_if(rt, status_ptr, 1u);
                update_ring_from_avc(rt, state);
                ctx.set_gpr(2, 0u);
                return;
            }
            if (got == 0) {
                store_u32_if(rt, status_ptr, 0u);
                update_ring_from_avc(rt, state);
                ctx.set_gpr(2, 0u);
                return;
            }
            if (got == -1) {
                // PPSSPP's stepVideo sees the empty input queue and sets IsVideoEnd on
                // this call, reports no frame, and returns success; later calls return
                // AVC_DECODE_FATAL while GetAvcAu reports NO_DATA.
                gt::hle::g_movie_eos = true;
                state->video_end = true;
                store_u32_if(rt, status_ptr, 0u);
                update_ring_from_avc(rt, state);
                ctx.set_gpr(2, 0u);
                return;
            }
        }
        const std::uint32_t packetsAvail = rt.memory().load32(state->ring + kRingPacketsAvail);
        const std::int64_t dts = read_au_ts(rt, au + kAuDts);
        const std::uint32_t frames = video_frame_count(state);
        if (packetsAvail == 0u || dts == -1 || (frames > 0u && state->video_count >= frames)) {
            store_u32_if(rt, status_ptr, 0u);
            ctx.set_gpr(2, kErrMpegAvcFatal);
            return;
        }
        const std::uint32_t bpp = state->pixel_mode == 3u ? 4u : 2u;
        const std::uint64_t bytes = static_cast<std::uint64_t>(frame_width) * height * bpp;
        if (dest != 0u && bytes <= 0xFFFFFFFFull && rt.memory().contains(dest, static_cast<std::size_t>(bytes))) {
            rt.memory().zero(dest, static_cast<std::size_t>(bytes));
        }
        ++state->video_count;
        write_au_ts(rt, au + kAuPts,
                    static_cast<std::int64_t>(first_timestamp(state)) +
                        static_cast<std::int64_t>(state->video_count) * kPsmfTimestampStepVideo);
        store_u32_if(rt, status_ptr, 1u);
        if (frames > 0u) {
            std::uint64_t total_packets = static_cast<std::uint64_t>(frames) * 4u;
            if (state->header_known && state->header.stream_size >= kPacketSize &&
                (state->header.stream_size % kPacketSize) == 0u) {
                total_packets = state->header.stream_size / kPacketSize;
            }
            const std::uint32_t target = static_cast<std::uint32_t>(
                total_packets * state->video_count / frames);
            const std::uint32_t delta = target > state->avc_ring_consumed
                                            ? target - state->avc_ring_consumed
                                            : 0u;
            state->avc_ring_consumed = target;
            consume_ring_packets(rt, state, delta);
        } else {
            consume_ring_packets(rt, state, 4u);
        }
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x800C44DFu, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegAtracDecode(mpegPtr, auPtr, outPcmPtr, init)
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        const std::uint32_t au = ctx.gpr[5];
        const std::uint32_t out_pcm = ctx.gpr[6];
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        if (!rt.memory().contains(au, kAuSize)) { ctx.set_gpr(2, kErrMpegBadArg); return; }
        if (!rt.memory().contains(out_pcm, 8192u)) { ctx.set_gpr(2, 0xFFFFFFFFu); return; }
        std::int16_t pcm[2 * Atrac3pDecoder::kFrameSamples]{};
        state->audio.decode(pcm);
        std::memcpy(rt.memory().raw_pointer(out_pcm, sizeof pcm), pcm, sizeof pcm);
        const std::uint32_t packets_avail = rt.memory().load32(state->ring + kRingPacketsAvail);
        const std::uint32_t aus = audio_au_count(state);
        if (packets_avail > 0u && (aus == 0u || state->audio_count < aus)) {
            ++state->audio_count;
            write_au_ts(rt, au + kAuPts,
                        static_cast<std::int64_t>(first_timestamp(state)) +
                            static_cast<std::int64_t>(state->audio_count) * kPsmfTimestampStepAudio);
        }
        update_ring_from_avc(rt, state);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0x740FCCD1u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegAvcDecodeStop(mpegPtr, ...): writes status 0
        MpegState *state = find_mpeg(rt, ctx.gpr[4]);
        if (state == nullptr) { ctx.set_gpr(2, kErrMpegInvalidStream); return; }
        store_u32_if(rt, ctx.gpr[7], 0u);
        ctx.set_gpr(2, 0u);
    });
    reg("sceMpeg", 0xB240A59Eu, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegRingbufferPut(ring, numPackets, available)
        const std::uint32_t ring = ctx.gpr[4];
        std::int32_t requested = static_cast<std::int32_t>(ctx.gpr[5]);
        const std::int32_t caller_available = static_cast<std::int32_t>(ctx.gpr[6]);
        if (!rt.memory().contains(ring, kRingSize)) { ctx.set_gpr(2, kErrMpegBadArg); return; }
        const std::int32_t packets = static_cast<std::int32_t>(rt.memory().load32(ring + kRingPackets));
        const std::int32_t avail = static_cast<std::int32_t>(rt.memory().load32(ring + kRingPacketsAvail));
        const std::int32_t write_pos = static_cast<std::int32_t>(rt.memory().load32(ring + kRingWritePos));
        const std::uint32_t data = rt.memory().load32(ring + kRingData);
        const std::uint32_t callback = rt.memory().load32(ring + kRingCallback);
        const std::uint32_t callback_arg = rt.memory().load32(ring + kRingCallbackArg);
        const std::int32_t free_packets = std::max(0, packets - avail);
        requested = std::min({requested, caller_available, free_packets});
        if (packets <= 0 || requested <= 0 || callback == 0u) { ctx.set_gpr(2, 0u); return; }
        const std::int32_t write_mod = ((write_pos % packets) + packets) % packets;
        const std::int32_t count = std::min(requested, packets - write_mod);
        if (count <= 0) { ctx.set_gpr(2, 0u); return; }
        const std::uint32_t dest = data + static_cast<std::uint32_t>(write_mod) * kPacketSize;
        HleDeferredOp op{};
        op.func = callback;
        op.nargs = 3u;
        op.args[0] = dest;
        op.args[1] = static_cast<std::uint32_t>(count);
        op.args[2] = callback_arg;
        std::vector<HleDeferredOp> ops{op};
        schedule_hle_deferred(
            rt, ctx, 0ull, 0u, std::move(ops),
            [ring, count, dest](Runtime &rt, AllegrexContext &res, std::vector<HleDeferredOp> &done) {
                const std::int32_t produced = static_cast<std::int32_t>(done[0].result);
                const std::int32_t added = std::clamp(produced, 0, count);
                MpegState *state = rt.memory().contains(ring, kRingSize)
                                       ? find_mpeg(rt, rt.memory().load32(ring + kRingMpeg))
                                       : nullptr;
                if (added > 0 && rt.memory().contains(ring, kRingSize)) {
                    rt.memory().store32(
                        ring + kRingPacketsRead,
                        rt.memory().load32(ring + kRingPacketsRead) + static_cast<std::uint32_t>(added));
                    rt.memory().store32(
                        ring + kRingWritePos,
                        rt.memory().load32(ring + kRingWritePos) + static_cast<std::uint32_t>(added));
                    rt.memory().store32(
                        ring + kRingPacketsAvail,
                        rt.memory().load32(ring + kRingPacketsAvail) + static_cast<std::uint32_t>(added));
                    if (state != nullptr) if (GtAvcDecoder *avc = ensure_avc(state)) {
                        std::vector<std::uint8_t> tmp(static_cast<std::size_t>(added) * kPacketSize);
                        rt.memory().copy_out(dest, tmp);
                        if (gt_avc_feed(avc, tmp.data(), tmp.size()) == 0)
                            state->avc_fed_bytes += static_cast<std::uint64_t>(added) * kPacketSize;
                        state->audio.feed(tmp.data(), tmp.size());
                    }
                }
                if (state != nullptr && state->avc != nullptr) {
                    if (!state->avc_flushed &&
                        (produced <= 0 ||
                         (state->header_known && state->header.stream_size > 0u &&
                          state->avc_fed_bytes >= static_cast<std::uint64_t>(state->header.stream_size)))) {
                        gt_avc_flush(state->avc);
                        state->avc_flushed = true;
                    }
                    update_ring_from_avc(rt, state);
                }
                res.set_gpr(2, static_cast<std::uint32_t>(added));
            });
    });
    reg("sceMpeg", 0xB5F6DC87u, [](Runtime &rt, AllegrexContext &ctx) {
        // sceMpegRingbufferAvailableSize(ring): free packets
        const std::uint32_t ring = ctx.gpr[4];
        if (!rt.memory().contains(ring, kRingSize)) { ctx.set_gpr(2, kErrMpegBadArg); return; }
        const std::uint32_t mpeg = rt.memory().load32(ring + kRingMpeg);
        if (mpeg == 0u) { ctx.set_gpr(2, kErrMpegNotInit); return; }
        MpegState *state = find_mpeg(rt, mpeg);
        if (state != nullptr && state->avc != nullptr) update_ring_from_avc(rt, state);
        const std::int32_t packets = static_cast<std::int32_t>(rt.memory().load32(ring + kRingPackets));
        const std::int32_t read = static_cast<std::int32_t>(rt.memory().load32(ring + kRingPacketsRead));
        const std::int32_t avail = static_cast<std::int32_t>(rt.memory().load32(ring + kRingPacketsAvail));
        std::int32_t free_packets = packets - avail;
        // Before the media engine is initialized its header packet occupies one slot.
        if ((state == nullptr || state->avc == nullptr) && read == 0 && free_packets > 0) --free_packets;
        ctx.set_gpr(2, static_cast<std::uint32_t>(std::max(0, free_packets)));
    });
}

}  // namespace gt::hle
