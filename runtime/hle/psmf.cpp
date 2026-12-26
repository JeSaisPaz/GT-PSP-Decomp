// scePsmf: reads the header of a PSMF movie (the 13 calls the game makes).
// The disc's PSMF.PRX is not used. Results, error codes and the 0x38-byte work area the game hands in were
// compared with it on every movie of the disc and on damaged headers.
//
// Header, big-endian: 0x00 "PSMF", 0x04 version "0012".."0015", 0x08 header size, 0x0c stream size,
// 0x10/0x14 offset and size of the EP map, 0x50 sequence: 0x54 first and 0x5a last timestamp (48 bits),
// 0x68 bound, 0x69 periods, 0x6a period: size, 0x7b groups, 0x7c group: size, 0x81 streams, 0x82 streams.
// Stream, 16 bytes: id, private id, 4 entry table offset, 8 entry count, 12 width/16, 13 height/16.
// Entry point, 10 bytes: 2 bits picture, 11 bits sectors (from bit 1), timestamp, first sector.
#include "hle/hle.hpp"

#include <array>
#include <string>

namespace gt::hle {
namespace {

using psprecomp::AllegrexContext;
using psprecomp::GuestMemory;
using psprecomp::Runtime;
using u32 = std::uint32_t;

enum : u32 {
    kNotSet = 0x80615001u,
    kBadVersion = 0x80615002u,
    kNotFound = 0x80615025u,
    kBadId = 0x80615100u,
    kBadValue = 0x806151FEu,
    kBadTimestamp = 0x80615500u,
    kBadPsmf = 0x80615501u,
};

// Work area state: bits 0-3 say which of these are chosen, bits 4 and up are the version (0 = "0012").
enum : u32 { kStreamSet = 1u, kGroupSet = 2u, kPeriodSet = 4u, kHeaderSet = 8u, kAllSet = 15u };
constexpr u32 kVersions = 4u;
constexpr u32 kSector = 0x800u;
constexpr u32 kSequence = 0x50u;
constexpr u32 kEpMapEntry = 40u;

enum StreamType : int { kVideo = 0, kAtrac = 1, kPcm = 2, kUserData = 3, kNoStream = -1, kAnyAudio = 15 };

int stream_type(u32 id, u32 private_id) {
    if (id >= 0xE0u && id < 0xF0u) return kVideo;
    if (id == 0xBDu && private_id < 0x30u) return kAtrac + static_cast<int>(private_id >> 4u);
    return kNoStream;
}

struct EntryPoint {
    u32 timestamp, offset, picture, size;
};

// The game's work area, word for word. Pointers are guest addresses.
struct Work {
    u32 state, header_size, stream_size, ep_map_size;
    u32 period_no, group_no, stream_no, header;
    u32 sequence, ep_map, period, group;
    u32 stream, entries;
};
static_assert(sizeof(Work) == 0x38);

class Psmf {
public:
    explicit Psmf(GuestMemory &memory) : mem_(memory) {}
    Psmf(GuestMemory &memory, u32 work) : mem_(memory), at_(work) {
        auto *words = reinterpret_cast<u32 *>(&w_);
        for (u32 i = 0; i < sizeof w_ / 4u; ++i) words[i] = mem_.load32(work + 4u * i);
    }
    void save() const {
        const auto *words = reinterpret_cast<const u32 *>(&w_);
        for (u32 i = 0; i < sizeof w_ / 4u; ++i) mem_.store32(at_ + 4u * i, words[i]);
    }

    // Error unless everything in `parts` has been chosen.
    u32 require(u32 parts) const {
        if ((w_.state & parts) != parts) return kNotSet;
        return (w_.state >> 4u) < kVersions ? 0u : kBadVersion;
    }

    u32 header_size(u32 header, u32 &out) const {
        out = 0u;
        u32 version = 0u;
        if (const u32 error = magic_and_version(header, version)) return error;
        const u32 size = be32(header + 8u);
        if (size == 0u || size % kSector != 0u) return kBadValue;
        out = size;
        return 0u;
    }
    u32 stream_size(u32 header, u32 &out) const {
        out = be32(header + 0xCu);
        if (out % kSector == 0u) return 0u;
        out = 0u;
        return kBadValue;
    }

    u32 set(u32 header) {
        w_.state = 0u;
        w_.header = header;
        if (const u32 error = open(header)) return error;
        // A bad sequence only shows up here if nothing can be chosen from it; verify() is the strict one.
        if (choose_period() || choose_group() || choose_stream(0)) {
            w_.state = 0u;
            return kBadPsmf;
        }
        return 0u;
    }

    u32 verify(u32 header) {
        w_ = Work{};
        w_.header = header;
        if (const u32 error = open(header)) return error;
        if (const u32 error = check_sequence()) return error;
        if (const u32 error = choose_period()) return error;
        if (choose_group()) return kBadPsmf;
        for (const int type : {kVideo, kAtrac, kPcm})
            if (const u32 count = count_streams(type); count >> 31u) return count;
        for (int i = 0; i < mem_.load8(w_.group + 5u); ++i) {
            if (const u32 error = choose_stream(i)) return error;
            if (const u32 error = check_entries()) return error;
        }
        return 0u;
    }

    u32 choose_stream(int index) {
        const u32 error = [&] {
            if (index >= mem_.load8(w_.group + 5u)) {
                w_.stream = w_.entries = 0u;
                return u32{kBadId};
            }
            w_.stream = w_.group + 6u + 16u * static_cast<u32>(index);
            const u32 offset = be32(w_.stream + 4u);
            w_.entries = offset != 0u ? w_.header + offset : 0u;
            return check_stream();
        }();
        w_.state &= ~kStreamSet;
        if (error == 0u) {
            w_.state |= kStreamSet;
            w_.stream_no = static_cast<u32>(index);
        }
        return error;
    }
    void forget_stream() { w_.state &= ~kStreamSet; }

    int type() const { return stream_type(mem_.load8(w_.stream), mem_.load8(w_.stream + 1u)); }
    u32 channel() const { return mem_.load8(w_.stream + (type() == kVideo ? 0u : 1u)) & 15u; }
    u32 version() const { return w_.state >> 4u; }
    bool header_set() const { return (w_.state & kHeaderSet) != 0u; }
    u32 first_timestamp() const { return be32(w_.sequence + 6u); }
    u32 last_timestamp() const { return be32(w_.sequence + 12u); }
    int entry_count() const { return static_cast<int>(be32(w_.stream + 8u)); }

    // Streams of one type (kAnyAudio: ATRAC and PCM), or an error (bit 31) when there are too many or no video.
    u32 count_streams(int wanted) const {
        Psmf each = *this;
        const int streams = mem_.load8(w_.group + 5u);
        u32 count = 0u;
        for (int i = 0; i < streams && streams <= 64; ++i) {
            if (const u32 error = each.choose_stream(i)) return error;
            const int type = each.type();
            count += wanted == kAnyAudio ? type == kAtrac || type == kPcm : type == wanted;
        }
        const u32 most = wanted == kAnyAudio ? 32u : wanted >= kVideo && wanted <= kPcm ? 16u : ~0u;
        return count > most || (wanted == kVideo && count == 0u) ? u32{kBadPsmf} : count;
    }

    u32 video_size(u32 &width, u32 &height) const {
        if (type() != kVideo) return kBadId;
        width = 16u * mem_.load8(w_.stream + 12u);
        if (width > 480u) return kBadPsmf;
        height = 16u * mem_.load8(w_.stream + 13u);
        return height > 272u ? u32{kBadPsmf} : 0u;
    }

    u32 entry_point(int index, EntryPoint &e) const {
        if (entry_count() <= 0) return kNotFound;
        if (index < 0 || index >= entry_count()) return kBadId;
        const u32 at = w_.entries + 10u * static_cast<u32>(index);
        const u32 bits = mem_.load8(at) << 8u | mem_.load8(at + 1u);
        e.offset = be32(at + 6u) * kSector;
        if (e.offset > w_.stream_size) return kBadPsmf;
        e.timestamp = be32(at + 2u);
        e.picture = (bits >> 14u) + 1u;
        e.size = ((bits >> 1u) % 0x800u + 1u) * kSector;
        return e.size > w_.stream_size ? u32{kBadPsmf} : 0u;
    }

    // The last entry point at or before `timestamp`.
    u32 entry_point_at(u32 timestamp, EntryPoint &e) const {
        if (entry_count() <= 0) return kNotFound;
        int next = 0;
        while (next < entry_count() && be32(w_.entries + 10u * static_cast<u32>(next) + 2u) <= timestamp) ++next;
        return next == 0 ? u32{kBadTimestamp} : entry_point(next - 1, e);
    }

private:
    u32 be32(u32 at) const {
        return u32{mem_.load8(at)} << 24u | u32{mem_.load8(at + 1u)} << 16u | u32{mem_.load8(at + 2u)} << 8u |
               mem_.load8(at + 3u);
    }
    u32 end() const { return w_.header + w_.header_size; }

    u32 magic_and_version(u32 header, u32 &version) const {
        if (be32(header) != 0x50534D46u) return kBadPsmf;  // "PSMF"
        version = be32(header + 4u) - 0x30303132u;           // "0012"
        return version < kVersions ? 0u : kBadVersion;
    }

    // Sizes, version and EP map; leaves the state 0 on error.
    u32 open(u32 header) {
        u32 version = 0u;
        if (const u32 error = magic_and_version(header, version)) return error;
        if (const u32 error = header_size(header, w_.header_size)) return error;
        if (const u32 error = stream_size(header, w_.stream_size)) return error;
        w_.sequence = header + kSequence;
        const u32 offset = be32(header + 0x10u), size = be32(header + 0x14u);
        w_.ep_map = offset != 0u || size != 0u ? header + offset : 0u;
        w_.ep_map_size = w_.ep_map != 0u ? size : 0u;
        if (w_.ep_map != 0u)
            if (const u32 error = check_ep_map()) return error;
        w_.state = version << 4u | kHeaderSet;
        return 0u;
    }

    bool plays_at(u32 timestamp) const { return timestamp >= first_timestamp() && timestamp < last_timestamp(); }

    u32 check_ep_map() const {
        const u32 count = u32{mem_.load8(w_.ep_map + 4u)} << 8u | mem_.load8(w_.ep_map + 5u);
        if (count == 0u || 6u + kEpMapEntry * count != w_.ep_map_size) return kBadPsmf;
        for (u32 i = 0; i < count; ++i)
            if (!plays_at(be32(w_.ep_map + 12u + kEpMapEntry * i))) return kBadPsmf;
        return 0u;
    }

    u32 check_sequence() const {
        if (w_.header_size < be32(w_.sequence) + kSequence + 4u || first_timestamp() >= last_timestamp())
            return kBadPsmf;
        const u32 bound = mem_.load8(w_.sequence + 0x18u);
        return bound >= 1u && bound <= 64u && mem_.load8(w_.sequence + 0x19u) == 1u ? 0u : u32{kBadPsmf};
    }

    u32 choose_period() {
        if (mem_.load8(w_.sequence + 0x19u) == 0u) return kBadId;
        w_.period = w_.sequence + 0x1Au;
        if (end() < w_.period + 0x12u || end() < w_.period + be32(w_.period) + 4u ||
            mem_.load8(w_.period + 0x11u) != 1u)
            return kBadPsmf;
        w_.state |= kPeriodSet;
        w_.period_no = 0u;
        return 0u;
    }

    u32 choose_group() {
        w_.group = w_.period + 0x12u;
        if (end() < w_.group + 6u) return kBadPsmf;
        const u32 size = be32(w_.group), streams = mem_.load8(w_.group + 5u);
        if (end() < w_.group + size + 4u || streams == 0u || streams > 64u || size + 4u != 6u + 16u * streams)
            return kBadPsmf;
        w_.state |= kGroupSet;
        w_.group_no = 0u;
        return 0u;
    }

    u32 check_stream() const {
        if (end() < w_.stream + 12u) return kBadPsmf;
        if (type() == kNoStream) return kBadId;
        const int count = entry_count();
        if (count < 0 || (count == 0 && w_.entries != 0u) ||
            (count > 0 && end() < w_.entries + 10u * static_cast<u32>(count)))
            return kBadPsmf;
        u32 width = 0u, height = 0u;
        return type() == kVideo && video_size(width, height) ? u32{kBadPsmf} : 0u;
    }

    u32 check_entries() const {
        EntryPoint e{};
        for (int i = 0; i < entry_count(); ++i)
            if (entry_point(i, e) || !plays_at(e.timestamp)) return kBadPsmf;
        return 0u;
    }

    GuestMemory &mem_;
    u32 at_ = 0u;
    Work w_{};
};

using Call = u32 (*)(GuestMemory &, const std::array<u32, 3> &);

template <u32 (Psmf::*Read)(u32, u32 &) const>
u32 query(GuestMemory &mem, const std::array<u32, 3> &a) {
    u32 value = 0u;
    const u32 result = (Psmf(mem).*Read)(a[0], value);
    mem.store32(a[1], value);
    return result;
}

template <u32 (Psmf::*Read)() const>
u32 timestamp(GuestMemory &mem, const std::array<u32, 3> &a) {
    const Psmf psmf(mem, a[0]);
    const u32 error = psmf.require(kHeaderSet);
    if (error == 0u || !psmf.header_set()) mem.store32(a[1], error == 0u ? (psmf.*Read)() : 0u);
    return error;
}

u32 set_psmf(GuestMemory &mem, const std::array<u32, 3> &a) {
    Psmf psmf(mem, a[0]);
    const u32 result = psmf.set(a[1]);
    psmf.save();
    return result;
}

u32 specify_stream(GuestMemory &mem, const std::array<u32, 3> &a) {
    Psmf psmf(mem, a[0]);
    u32 error = psmf.require(kHeaderSet | kPeriodSet | kGroupSet);
    if (error == kNotSet) return error;
    if (error != 0u) psmf.forget_stream();
    else error = psmf.choose_stream(static_cast<int>(a[1]));
    psmf.save();
    return error;
}

u32 current_stream_type(GuestMemory &mem, const std::array<u32, 3> &a) {
    const Psmf psmf(mem, a[0]);
    if (const u32 error = psmf.require(kAllSet)) return error;
    mem.store32(a[1], static_cast<u32>(psmf.type()));
    mem.store32(a[2], psmf.channel());
    return 0u;
}

u32 number_of_specific_streams(GuestMemory &mem, const std::array<u32, 3> &a) {
    const Psmf psmf(mem, a[0]);
    const u32 error = psmf.require(kHeaderSet | kPeriodSet | kGroupSet);
    return error != 0u ? error : psmf.count_streams(static_cast<int>(a[1]));
}

u32 video_info(GuestMemory &mem, const std::array<u32, 3> &a) {
    const Psmf psmf(mem, a[0]);
    if (const u32 error = psmf.require(kAllSet)) return error;
    u32 width = mem.load32(a[1]), height = mem.load32(a[1] + 4u);
    const u32 result = psmf.video_size(width, height);
    mem.store32(a[1], width);
    mem.store32(a[1] + 4u, height);
    return result;
}

u32 check_ep_map(GuestMemory &mem, const std::array<u32, 3> &a) {
    const Psmf psmf(mem, a[0]);
    if (const u32 error = psmf.require(kAllSet)) return error;
    return psmf.entry_count() > 0 ? 0u : u32{kNotFound};
}

u32 entry_point_with_timestamp(GuestMemory &mem, const std::array<u32, 3> &a) {
    const Psmf psmf(mem, a[0]);
    if (const u32 error = psmf.require(kAllSet)) return error;
    EntryPoint e{mem.load32(a[2]), mem.load32(a[2] + 4u), mem.load32(a[2] + 8u), mem.load32(a[2] + 12u)};
    const u32 result = psmf.entry_point_at(a[1], e);
    mem.store32(a[2], e.timestamp);
    mem.store32(a[2] + 4u, e.offset);
    mem.store32(a[2] + 8u, e.picture);
    mem.store32(a[2] + 12u, e.size);
    return result;
}

u32 psmf_version(GuestMemory &mem, const std::array<u32, 3> &a) {
    const Psmf psmf(mem, a[0]);
    if (!psmf.header_set()) return kNotSet;
    return psmf.version() < kVersions ? 12u + psmf.version() : u32{kBadId};
}

} // namespace

bool psmf_load_module(Runtime &, const std::string &name) {
    if (name.find("PSMF.PRX") == std::string::npos) return false;
    // The game still loads the module: keep its memory taken, so that later allocations land where they do on the PSP.
    static bool reserved = false;
    if (!reserved) gt::core::user_mem_reserve(0x0910E000u, 0x0910E000u + 0x2A00u);
    reserved = true;
    return true;
}

void register_psmf(Runtime &rt) {
    struct Export {
        u32 nid;
        Call call;
    };
    static constexpr Export kExports[] = {
        {0x0BA514E5u, video_info},
        {0x2673646Bu, [](GuestMemory &mem, const std::array<u32, 3> &a) { return Psmf(mem).verify(a[0]); }},
        {0x4BC9BDE0u, specify_stream},
        {0x5B70FCC1u, query<&Psmf::header_size>},  // scePsmfQueryStreamOffset: the streams follow the header
        {0x68D42328u, number_of_specific_streams},
        {0x76D3AEBAu, timestamp<&Psmf::first_timestamp>},
        {0x7C0E7AC3u, entry_point_with_timestamp},
        {0x9553CC91u, query<&Psmf::stream_size>},
        {0x971A3A90u, check_ep_map},
        {0xBD8AE0D8u, timestamp<&Psmf::last_timestamp>},
        {0xC22C8327u, set_psmf},
        {0xC7DB3A5Bu, current_stream_type},
        {0xE1283895u, psmf_version},
    };
    for (const auto &[nid, call] : kExports)
        gt::core::hle_register(rt, "scePsmf", nid, [call = call](Runtime &r, AllegrexContext &ctx) {
            ctx.set_gpr(2, call(r.memory(), {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6]}));
        });
}

} // namespace gt::hle
