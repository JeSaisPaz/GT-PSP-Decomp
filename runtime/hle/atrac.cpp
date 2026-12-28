// sceAtrac3plus HLE for GT PSP (MIT): guest pointers and IDs around hle/atrac3p.cpp.
//
// Contract from pspsdk pspatrac3.h (BSD facts) and the guest playback code in rewrite/r5u_core (002c2fe0 init,
// 002c3548 decode, 002c4110 streaming).
#include "hle/hle.hpp"
#include "hle/atrac3p.hpp"

#include <array>
#include <cstdint>
#include <memory>

namespace gt::hle {
namespace {

std::array<std::unique_ptr<Atrac3p>, 6> g_atrac;  // by ID
std::array<std::uint32_t, 6> g_atrac_buffer{};    // guest address of the stream buffer

constexpr std::uint32_t kNoAtracId = 0x80630003u;

std::uint32_t load(psprecomp::Runtime &rt, std::uint32_t id, std::uint32_t buffer, std::uint32_t size) {
    if (!rt.memory().contains(buffer, size)) return Atrac3p::kReadTooSmall;
    g_atrac_buffer[id] = buffer;
    const std::uint8_t *file = rt.memory().raw_pointer(buffer, size);
    const std::uint32_t error = g_atrac[id]->open(file, size);
    if (error == 0u && gt::core::g_music_hook)
        if (auto pcm = gt::core::g_music_hook(file, size)) g_atrac[id]->replace(std::move(pcm));
    return error;
}

std::uint32_t new_id() {
    for (std::uint32_t id = 0; id < g_atrac.size(); ++id)
        if (g_atrac[id] == nullptr) {
            g_atrac[id] = std::make_unique<Atrac3p>();
            return id;
        }
    return kNoAtracId;
}

void store_if(psprecomp::Runtime &rt, std::uint32_t addr, std::uint32_t v) {
    if (addr != 0u && rt.memory().contains(addr, 4u)) rt.memory().store32(addr, v);
}

}  // namespace

void register_atrac(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, "sceAtrac3plus", nid, std::move(fn));
    };
    using Call = std::uint32_t (*)(Runtime &, AllegrexContext &, Atrac3p &);
    auto reg_id = [&reg](std::uint32_t nid, Call fn) {  // functions whose first argument is an ID
        reg(nid, [fn](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t id = ctx.gpr[4];
            const bool valid = id < g_atrac.size() && g_atrac[id] != nullptr;
            ctx.set_gpr(2, valid ? fn(rt, ctx, *g_atrac[id]) : Atrac3p::kBadId);
        });
    };

    reg(0x132F1ECAu, [](Runtime &, AllegrexContext &ctx) {  // sceAtracReinit
        g_atrac = {};
        ctx.set_gpr(2, 0u);
    });
    reg(0x780F88D1u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, new_id()); });  // sceAtracGetAtracID(codecType)
    reg(0x7A20E7AFu, [](Runtime &rt, AllegrexContext &ctx) {  // sceAtracSetDataAndGetID(buf, size)
        std::uint32_t result = new_id();
        if (result < g_atrac.size()) {
            const std::uint32_t id = result;
            const std::uint32_t error = load(rt, id, ctx.gpr[4], ctx.gpr[5]);
            if (error != 0u) {
                log_line("[atrac] cannot play " + hex32(ctx.gpr[4]) + ": " + hex32(error));
                g_atrac[id].reset();
                result = error;
            }
        }
        ctx.set_gpr(2, result);
    });
    reg_id(0x0E2A73ABu, [](Runtime &rt, AllegrexContext &ctx, Atrac3p &) {  // sceAtracSetData(id, buf, size)
        return load(rt, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6]);
    });
    // sceAtracIsSecondBufferNeeded: only for a loop that ends before the file does, which GT has none of.
    reg_id(0xECA32A99u, [](Runtime &, AllegrexContext &, Atrac3p &) { return 0u; });
    reg_id(0xD6A5F2F7u, [](Runtime &rt, AllegrexContext &ctx, Atrac3p &) {  // sceAtracGetMaxSample(id, outMax)
        store_if(rt, ctx.gpr[5], Atrac3p::kFrameSamples);
        return 0u;
    });
    reg_id(0x36FAABFBu, [](Runtime &rt, AllegrexContext &ctx, Atrac3p &a) {  // sceAtracGetNextSample(id, outN)
        store_if(rt, ctx.gpr[5], a.next_samples());
        return 0u;
    });
    reg_id(0xA2BBA8BEu, [](Runtime &rt, AllegrexContext &ctx, Atrac3p &a) {  // sceAtracGetSoundSample(id, end, loopStart, loopEnd)
        store_if(rt, ctx.gpr[5], static_cast<std::uint32_t>(a.end_sample()));
        store_if(rt, ctx.gpr[6], static_cast<std::uint32_t>(a.loop_start()));
        store_if(rt, ctx.gpr[7], static_cast<std::uint32_t>(a.loop_end()));
        return 0u;
    });
    reg_id(0x9AE849A7u, [](Runtime &rt, AllegrexContext &ctx, Atrac3p &a) {  // sceAtracGetRemainFrame(id, outRemainFrame)
        store_if(rt, ctx.gpr[5], static_cast<std::uint32_t>(a.remaining_frames()));
        return 0u;
    });
    reg_id(0x5D268707u, [](Runtime &rt, AllegrexContext &ctx, Atrac3p &a) {  // sceAtracGetStreamDataInfo(id, writePtr, availableBytes, readOffset)
        const Atrac3p::Request r = a.request();
        store_if(rt, ctx.gpr[5], g_atrac_buffer[ctx.gpr[4]] + r.buffer_offset);
        store_if(rt, ctx.gpr[6], r.bytes);
        store_if(rt, ctx.gpr[7], r.file_offset);
        return 0u;
    });
    reg_id(0x7DB31251u, [](Runtime &rt, AllegrexContext &ctx, Atrac3p &a) -> std::uint32_t {  // sceAtracAddStreamData(id, bytesToAdd)
        const std::uint32_t from = g_atrac_buffer[ctx.gpr[4]] + a.request().buffer_offset, bytes = ctx.gpr[5];
        if (!rt.memory().contains(from, bytes)) return Atrac3p::kAddTooBig;
        return a.add(rt.memory().raw_pointer(from, bytes), bytes);
    });
    reg_id(0x868120B5u, [](Runtime &, AllegrexContext &ctx, Atrac3p &a) -> std::uint32_t {  // sceAtracSetLoopNum(id, nloops)
        return a.set_loops(static_cast<std::int32_t>(ctx.gpr[5]));
    });
    reg_id(0x61EB33F5u, [](Runtime &, AllegrexContext &ctx, Atrac3p &) {  // sceAtracReleaseAtracID(id)
        g_atrac[ctx.gpr[4]].reset();
        return 0u;
    });
    reg_id(0x6A8C3CD5u, [](Runtime &rt, AllegrexContext &ctx, Atrac3p &a) -> std::uint32_t {
        // sceAtracDecodeData(id, outSamples, outN, outEnd, outRemainFrame[t0])
        const std::uint32_t out = ctx.gpr[5], bytes = Atrac3p::kFrameSamples * 4u;
        if (!rt.memory().contains(out, bytes)) return 0x80630001u;
        std::uint32_t samples = 0;
        bool finished = false;
        const std::uint32_t result = a.decode(reinterpret_cast<std::int16_t *>(rt.memory().raw_pointer(out, bytes)), samples, finished);
        store_if(rt, ctx.gpr[6], samples);
        store_if(rt, ctx.gpr[7], finished ? 1u : 0u);
        store_if(rt, ctx.gpr[8], static_cast<std::uint32_t>(a.remaining_frames()));
        return result;
    });
}

}  // namespace gt::hle
