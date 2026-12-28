#include "hle/hle.hpp"
#include "hle/sas.hpp"
namespace gt::hle {
namespace {
// PSP has 8 mixer channels (sceAudioChReserve allocates downward from 7).
bool g_audio_channel_reserved[8]{};
std::uint32_t g_audio_channel_samples[8]{};
std::uint32_t g_audio_src_samples = 512u;
Sas g_sas;
std::uint32_t g_sas_grain = 512u;
std::uint32_t g_sas_output_mode = 0u;
constexpr std::uint32_t kSasBadVoice = 0x80420010u;
}
void register_audio(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        // ---------- HLE: audio (SAS/audio blocking: yield for the buffer duration) ----------
        reg("sceAudio", 0x5EC81C55u, [](Runtime &, AllegrexContext &ctx) {
            // sceAudioChReserve(chan, sampleCount, format)
            std::int32_t chan = static_cast<std::int32_t>(ctx.gpr[4]);
            const std::uint32_t sample_count = ctx.gpr[5];
            const std::uint32_t format = ctx.gpr[6];
            if (chan < 0) {
                chan = -1;
                for (int i = 7; i >= 0; --i) {
                    if (!g_audio_channel_reserved[i] && g_audio_channel_samples[i] == 0u) { chan = i; break; }
                }
                if (chan < 0) { ctx.set_gpr(2, 0x80090005u); return; }
            } else if (chan >= 8) { ctx.set_gpr(2, 0x80090001u); return; }
            if (g_audio_channel_reserved[chan]) { ctx.set_gpr(2, 0x80090001u); return; }
            if ((sample_count & 63u) != 0u || sample_count == 0u || sample_count > 65536u - 64u) {
                ctx.set_gpr(2, 0x80090004u); return;
            }
            if (format != 0u && format != 1u) { ctx.set_gpr(2, 0x80090006u); return; }
            g_audio_channel_reserved[chan] = true;
            g_audio_channel_samples[chan] = sample_count;
            ctx.set_gpr(2, static_cast<std::uint32_t>(chan));
        });
        reg("sceAudio", 0x6FC46853u, [](Runtime &, AllegrexContext &ctx) {
            const std::uint32_t chan = ctx.gpr[4];
            if (chan >= 8u || !g_audio_channel_reserved[chan]) { ctx.set_gpr(2, 0x80090002u); return; }
            g_audio_channel_reserved[chan] = false;
            g_audio_channel_samples[chan] = 0u;
            ctx.set_gpr(2, 0u);
        });
        reg("sceAudio", 0x01562BA3u, [](Runtime &, AllegrexContext &ctx) {
            // sceAudioOutput2Reserve(sampleCount): SRC channel
            const std::uint32_t sample_count = ctx.gpr[4] & 0x7FFFFFFFu;
            if (sample_count < 17u || sample_count > 4111u) { ctx.set_gpr(2, 0x800201c9u); return; }
            g_audio_src_samples = sample_count;
            ctx.set_gpr(2, 0u);
        });
        reg("sceAudio", 0x2D53F36Eu, [](Runtime &rt, AllegrexContext &ctx) {
            // sceAudioOutput2OutputBlocking(vol, dataPtr): returns sample count.
            const std::uint32_t count = g_audio_src_samples;
            if ((g_audio_output_hook || g_audio_mix_hook) && rt.memory().contains(ctx.gpr[5], count * 4u)) {
                std::vector<std::int16_t> pcm(count * 2u);
                std::memcpy(pcm.data(), rt.memory().raw_pointer(ctx.gpr[5], count * 4u), count * 4u);
                const std::int32_t volume = static_cast<std::int32_t>(std::min(ctx.gpr[4], 0x8000u)); // 0x8000 = full
                if (volume != 0x8000)
                    for (std::int16_t &sample : pcm) sample = static_cast<std::int16_t>(sample * volume / 0x8000);
                if (g_audio_mix_hook) g_audio_mix_hook(pcm.data(), count);
                if (g_audio_output_hook) g_audio_output_hook(pcm.data(), count);
            }
            const std::uint64_t us = (static_cast<std::uint64_t>(count) * 1000000ull) / 44100ull;
            delay_current_thread(rt, ctx, static_cast<std::uint32_t>(us == 0u ? 1u : us), count);
        });
        auto audio_blocking = [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t chan = ctx.gpr[4];
            const std::uint32_t count = chan < 8u ? g_audio_channel_samples[chan] : 512u;
            const std::uint64_t us = (static_cast<std::uint64_t>(count) * 1000000ull) / 44100ull;
            delay_current_thread(rt, ctx, static_cast<std::uint32_t>(us == 0u ? 1u : us), count);
        };
        reg("sceAudio", 0x136CAF51u, audio_blocking);
        reg("sceAudio", 0x13F592BCu, audio_blocking);
        reg("sceAudio", 0xE2D56B2Du, audio_blocking);
        reg("sceAudio", 0x43196845u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceAudio", 0xB011922Fu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, g_audio_src_samples); });
        reg("sceAudio", 0x95FD0C2Du, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceAudio", 0xB7E1D8E7u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceAudio", 0xCB2E439Eu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        // ---------- HLE: SAS (sceSasCore): GT keeps one core in stereo output mode; hle/sas.cpp mixes ----------
        auto voice_call = [&reg](std::uint32_t nid, std::uint32_t (*fn)(Sas::Voice &, std::uint32_t voice, const std::uint32_t *arg)) {
            // __sceSas*(core, voice, ...): arg[0] is the third argument
            reg("sceSasCore", nid, [fn](Runtime &, AllegrexContext &ctx) {
                const std::uint32_t voice = ctx.gpr[5];
                ctx.set_gpr(2, voice < Sas::kVoices ? fn(g_sas.voices[voice], voice, &ctx.gpr[6]) : kSasBadVoice);
            });
        };
        reg("sceSasCore", 0x42778A9Fu, [](Runtime &rt, AllegrexContext &ctx) {
            // __sceSasInit(core, grain, maxVoices, outputMode, rate[t0])
            const std::uint32_t core = ctx.gpr[4];
            const std::uint32_t grain = ctx.gpr[5];
            const std::uint32_t max_voices = ctx.gpr[6];
            const std::uint32_t output_mode = ctx.gpr[7];
            const std::uint32_t rate = ctx.gpr[8];
            if (core == 0u || (core & 63u) != 0u || !rt.memory().contains(core, 1u)) {
                ctx.set_gpr(2, 0x80420005u); return;
            }
            if (max_voices < 1u || max_voices > 32u) { ctx.set_gpr(2, 0x80420002u); return; }
            if (grain < 0x40u || grain > 0x800u || (grain & 0x1Fu) != 0u) {
                ctx.set_gpr(2, 0x80420001u); return;
            }
            if (output_mode > 1u) { ctx.set_gpr(2, 0x80420003u); return; }
            if (rate != 44100u) { ctx.set_gpr(2, 0x80420004u); return; }
            g_sas = {};
            g_sas_grain = grain;
            g_sas_output_mode = output_mode;
            ctx.set_gpr(2, 0u);
        });
        reg("sceSasCore", 0xE175EF66u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_sas_output_mode);
        });
        voice_call(0x99944089u, [](Sas::Voice &v, std::uint32_t, const std::uint32_t *arg) -> std::uint32_t {
            // __sceSasSetVoice(core, voice, vagAddr, size, loop)
            if (arg[1] == 0u || (arg[1] & 15u) != 0u) return 0x80420014u;
            if (arg[2] > 1u) return 0x80420015u;
            v.vag = arg[0];
            v.size = arg[1];
            v.loop = arg[2] != 0u;
            return 0u;
        });
        voice_call(0xCBCD4F79u, [](Sas::Voice &v, std::uint32_t, const std::uint32_t *arg) -> std::uint32_t {
            // __sceSasSetSimpleADSR(core, voice, env1, env2)
            return v.env.set_simple(arg[0], arg[1]) ? 0u : 0x80420013u;
        });
        reg("sceSasCore", 0x76F01ACAu, [](Runtime &rt, AllegrexContext &ctx) {  // __sceSasSetKeyOn(core, voice)
            const std::uint32_t voice = ctx.gpr[5];
            if (voice >= Sas::kVoices) { ctx.set_gpr(2, kSasBadVoice); return; }
            const bool on = g_sas.key_on(voice);
            if (on) {
                Sas::Voice &v = g_sas.voices[voice];
                v.muted = g_sample_hook && rt.memory().contains(v.vag, v.size) &&
                          g_sample_hook(rt.memory().raw_pointer(v.vag, v.size), v.size, v.volume[0], v.volume[1]);
            }
            ctx.set_gpr(2, on ? 0u : 0x80420016u);
        });
        voice_call(0xA0CF2FA4u, [](Sas::Voice &, std::uint32_t voice, const std::uint32_t *) -> std::uint32_t {
            return g_sas.key_off(voice) ? 0u : 0x80420016u;
        });
        reg("sceSasCore", 0x68A46B95u, [](Runtime &, AllegrexContext &ctx) {
            // __sceSasGetEndFlag: bit set when the voice is not playing (finished/never started).
            ctx.set_gpr(2, g_sas.end_flags());
        });
        voice_call(0x440CA7D8u, [](Sas::Voice &v, std::uint32_t, const std::uint32_t *arg) -> std::uint32_t {
            // __sceSasSetVolume(core, voice, left, right, effectLeft, effectRight)
            for (int i = 0; i < 4; ++i)
                if (arg[i] + 0x1000u > 0x2000u) return 0x80420018u;
            for (int i = 0; i < 4; ++i) v.volume[i] = static_cast<std::int32_t>(arg[i]);
            return 0u;
        });
        voice_call(0xAD84D37Fu, [](Sas::Voice &v, std::uint32_t, const std::uint32_t *arg) -> std::uint32_t {
            // __sceSasSetPitch(core, voice, pitch)
            if (arg[0] > 0x4000u) return 0x80420012u;
            v.pitch = arg[0];
            return 0u;
        });
        auto sas_core = [](Runtime &rt, AllegrexContext &ctx, bool with_mix) {
            // __sceSasCore(core, out) and __sceSasCoreWithMix(core, inout, leftVol, rightVol): one grain, stereo.
            if (g_sas_output_mode != 0u) { ctx.set_gpr(2, 0x80000004u); return; }
            const std::uint32_t out = ctx.gpr[5];
            const std::uint32_t bytes = g_sas_grain * 4u;
            if (!rt.memory().contains(out, bytes)) { ctx.set_gpr(2, 0x80420014u); return; }
            auto &mem = rt.memory();
            g_sas.mix([&mem](std::uint32_t addr, std::uint8_t (&block)[16]) {
                if (!mem.contains(addr, 16u)) return false;
                std::memcpy(block, mem.raw_pointer(addr, 16u), 16u);
                return true;
            }, reinterpret_cast<std::int16_t *>(mem.raw_pointer(out, bytes)), g_sas_grain,
               with_mix ? static_cast<std::int32_t>(ctx.gpr[6]) : 0, with_mix ? static_cast<std::int32_t>(ctx.gpr[7]) : 0);
            ctx.set_gpr(2, 0u);
        };
        reg("sceSasCore", 0xA3589D81u, [sas_core](Runtime &rt, AllegrexContext &ctx) { sas_core(rt, ctx, false); });
        reg("sceSasCore", 0x50A14DFCu, [sas_core](Runtime &rt, AllegrexContext &ctx) { sas_core(rt, ctx, true); });
        reg("sceSasCore", 0x33D4AB37u, [](Runtime &, AllegrexContext &ctx) {
            // __sceSasRevType(core, type)
            const auto type = static_cast<std::int32_t>(ctx.gpr[5]);
            if (type < -1 || type > 8) { ctx.set_gpr(2, 0x80420020u); return; }
            g_sas.reverb.set_type(type);
            ctx.set_gpr(2, 0u);
        });
        reg("sceSasCore", 0x267A6DD2u, [](Runtime &, AllegrexContext &ctx) {
            // __sceSasRevParam(core, delay, feedback)
            const std::uint32_t delay = ctx.gpr[5], feedback = ctx.gpr[6];
            if (delay > 127u) { ctx.set_gpr(2, 0x80420022u); return; }
            if (feedback > 127u) { ctx.set_gpr(2, 0x80420021u); return; }
            g_sas.reverb.set_param(static_cast<int>(delay), static_cast<int>(feedback));
            ctx.set_gpr(2, 0u);
        });
        reg("sceSasCore", 0xD5A229C9u, [](Runtime &, AllegrexContext &ctx) {
            // __sceSasRevEVOL(core, left, right)
            if (ctx.gpr[5] > 0x1000u || ctx.gpr[6] > 0x1000u) { ctx.set_gpr(2, 0x80420023u); return; }
            g_sas.reverb_volume[0] = static_cast<std::int32_t>(ctx.gpr[5]);
            g_sas.reverb_volume[1] = static_cast<std::int32_t>(ctx.gpr[6]);
            ctx.set_gpr(2, 0u);
        });
        reg("sceSasCore", 0xF983B186u, [](Runtime &, AllegrexContext &ctx) {
            // __sceSasRevVON(core, dry, wet)
            g_sas.dry = ctx.gpr[5] != 0u;
            g_sas.wet = ctx.gpr[6] != 0u;
            ctx.set_gpr(2, 0u);
        });
}
}
