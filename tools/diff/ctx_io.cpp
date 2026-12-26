#include "ctx_io.hpp"

#include <zlib.h>

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <vector>

namespace gt_diff {

namespace {

void put_u32(std::vector<std::uint8_t>& out, std::uint32_t v) {
    std::uint8_t b[4];
    std::memcpy(b, &v, 4);
    out.insert(out.end(), b, b + 4);
}

bool get_u32(const std::vector<std::uint8_t>& in, std::size_t& off, std::uint32_t& v) {
    if (off + 4u > in.size()) return false;
    std::memcpy(&v, in.data() + off, 4);
    off += 4u;
    return true;
}

bool write_file(const std::string& path, const std::vector<std::uint8_t>& data) {
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(path).parent_path(), ec);
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    out.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
    return static_cast<bool>(out);
}

bool read_file(const std::string& path, std::vector<std::uint8_t>& data) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    in.seekg(0, std::ios::end);
    const auto size = in.tellg();
    if (size < 0) return false;
    data.resize(static_cast<std::size_t>(size));
    in.seekg(0, std::ios::beg);
    if (size > 0) in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(size));
    return static_cast<bool>(in) || in.eof();
}

bool compress_buf(const std::uint8_t* src, std::size_t size, std::vector<std::uint8_t>& out) {
    uLongf bound = compressBound(static_cast<uLong>(size));
    out.resize(bound);
    const int rc = compress2(out.data(), &bound, src, static_cast<uLong>(size), 6);
    if (rc != Z_OK) return false;
    out.resize(bound);
    return true;
}

bool decompress_buf(const std::uint8_t* src, std::size_t size, std::size_t expected,
                    std::vector<std::uint8_t>& out) {
    out.resize(expected);
    uLongf dest_len = static_cast<uLongf>(expected);
    const int rc = uncompress(out.data(), &dest_len, src, static_cast<uLong>(size));
    if (rc != Z_OK || dest_len != expected) return false;
    return true;
}

} // namespace

bool save_baseline(const std::string& dir, const std::uint8_t* ram, std::size_t ram_size,
                   const std::uint8_t* vram, std::size_t vram_size) {
    if (ram_size != kRamSize || vram_size != kVramSize) return false;
    std::vector<std::uint8_t> raw(ram_size + vram_size);
    std::memcpy(raw.data(), ram, ram_size);
    std::memcpy(raw.data() + ram_size, vram, vram_size);
    std::vector<std::uint8_t> packed;
    if (!compress_buf(raw.data(), raw.size(), packed)) return false;
    std::vector<std::uint8_t> file(kBaseMagic, kBaseMagic + 8);
    file.insert(file.end(), packed.begin(), packed.end());
    return write_file(dir + "/_base.z", file);
}

bool load_baseline(const std::string& dir, Snapshot& out) {
    std::vector<std::uint8_t> file;
    if (!read_file(dir + "/_base.z", file) || file.size() < 8u) return false;
    if (std::memcmp(file.data(), kBaseMagic, 8u) != 0) return false;
    std::vector<std::uint8_t> raw;
    if (!decompress_buf(file.data() + 8u, file.size() - 8u, kRamSize + kVramSize, raw)) return false;
    out.ram.assign(raw.begin(), raw.begin() + kRamSize);
    out.vram.assign(raw.begin() + kRamSize, raw.end());
    return true;
}

void header_from_regs(const psprecomp::AllegrexContext& ctx, std::uint32_t addr,
                      std::int32_t thread_uid, const char* thread_name,
                      ContextHeader& out) {
    std::memset(&out, 0, sizeof(out));
    std::memcpy(out.magic, kContextMagic, 8u);
    out.addr = addr;
    out.format_version = kFormatVersion;
    for (std::size_t i = 0; i < 32u; ++i) {
        out.gpr[i] = ctx.gpr[i];
        out.fpr_bits[i] = std::bit_cast<std::uint32_t>(ctx.fpr[i]);
    }
    for (std::size_t i = 0; i < 128u; ++i)
        out.vfpu_bits[i] = std::bit_cast<std::uint32_t>(ctx.vfpu[i]);
    for (std::size_t i = 0; i < 16u; ++i) out.vfpu_ctrl[i] = ctx.vfpu_ctrl[i];
    out.hi = ctx.hi;
    out.lo = ctx.lo;
    out.pc = ctx.pc;
    out.fcr31 = ctx.fcr31;
    out.thread_uid = static_cast<std::uint32_t>(thread_uid);
    if (thread_name != nullptr) {
        std::strncpy(out.thread_name, thread_name, sizeof(out.thread_name) - 1u);
    }
}

bool save_context(const std::string& path, const ContextHeader& header,
                  const std::vector<PageRef>& pages,
                  const std::vector<std::uint8_t>& page_bytes) {
    if (page_bytes.size() != pages.size() * kPageSize) return false;
    std::vector<std::uint8_t> payload;
    const auto* hb = reinterpret_cast<const std::uint8_t*>(&header);
    payload.insert(payload.end(), hb, hb + sizeof(ContextHeader));
    put_u32(payload, static_cast<std::uint32_t>(pages.size()));
    for (std::size_t i = 0; i < pages.size(); ++i) {
        put_u32(payload, pages[i].region);
        put_u32(payload, pages[i].index);
        const auto* p = page_bytes.data() + static_cast<std::ptrdiff_t>(i * kPageSize);
        payload.insert(payload.end(), p, p + kPageSize);
    }
    std::vector<std::uint8_t> packed;
    if (!compress_buf(payload.data(), payload.size(), packed)) return false;
    std::vector<std::uint8_t> file(kContextMagic, kContextMagic + 8);
    file.insert(file.end(), packed.begin(), packed.end());
    return write_file(path, file);
}

bool load_context(const std::string& path, ContextFile& out) {
    std::vector<std::uint8_t> file;
    if (!read_file(path, file) || file.size() < 8u) return false;
    if (std::memcmp(file.data(), kContextMagic, 8u) != 0) return false;
    std::size_t off = 8u;
    uLongf expected = 0;
    // Context files are small enough to decompress incrementally by growing the buffer.
    std::vector<std::uint8_t> payload(64u * 1024u);
    for (;;) {
        uLongf dest_len = static_cast<uLongf>(payload.size());
        const int rc = uncompress(payload.data(), &dest_len, file.data() + off, static_cast<uLong>(file.size() - off));
        if (rc == Z_OK) {
            payload.resize(dest_len);
            break;
        }
        if (rc != Z_BUF_ERROR) return false;
        payload.resize(payload.size() * 2u);
        if (payload.size() > 64u * 1024u * 1024u) return false;
    }
    if (payload.size() < sizeof(ContextHeader) + 4u) return false;
    std::memcpy(&out.header, payload.data(), sizeof(ContextHeader));
    if (std::memcmp(out.header.magic, kContextMagic, 8u) != 0) return false;
    std::size_t poff = sizeof(ContextHeader);
    std::uint32_t count = 0;
    if (!get_u32(payload, poff, count)) return false;
    out.changed_pages.clear();
    out.changed_pages.reserve(count);
    out.page_bytes.clear();
    out.page_bytes.reserve(static_cast<std::size_t>(count) * kPageSize);
    for (std::uint32_t i = 0; i < count; ++i) {
        std::uint32_t region = 0;
        std::uint32_t index = 0;
        if (!get_u32(payload, poff, region) || !get_u32(payload, poff, index)) return false;
        if (poff + kPageSize > payload.size()) return false;
        PageRef ref{static_cast<std::uint8_t>(region), index};
        out.changed_pages.push_back(ref);
        out.page_bytes.insert(out.page_bytes.end(), payload.begin() + static_cast<std::ptrdiff_t>(poff),
                              payload.begin() + static_cast<std::ptrdiff_t>(poff + kPageSize));
        poff += kPageSize;
    }
    return true;
}

bool materialize(const Snapshot& baseline, const ContextFile& ctx, Snapshot& out) {
    if (baseline.ram.size() != kRamSize || baseline.vram.size() != kVramSize) return false;
    out.ram = baseline.ram;
    out.vram = baseline.vram;
    for (std::size_t i = 0; i < ctx.changed_pages.size(); ++i) {
        const PageRef& ref = ctx.changed_pages[i];
        const std::uint8_t* src = ctx.page_bytes.data() + i * kPageSize;
        if (ref.region == 0u) {
            if (ref.index >= kRamPages) return false;
            std::memcpy(out.ram.data() + static_cast<std::size_t>(ref.index) * kPageSize, src, kPageSize);
        } else {
            if (ref.index >= kVramPages) return false;
            std::memcpy(out.vram.data() + static_cast<std::size_t>(ref.index) * kPageSize, src, kPageSize);
        }
    }
    return true;
}

std::uint64_t hash_regs_memory(const psprecomp::AllegrexContext& ctx, std::uint32_t addr,
                               const std::uint8_t* ram, std::size_t ram_size,
                               const std::uint8_t* vram, std::size_t vram_size) {
    std::uint64_t h = 0xcbf29ce484222325ULL;
    auto mix = [&h](std::uint64_t v) {
        h ^= v;
        h *= 0x100000001b3ULL;
        h ^= h >> 29u;
    };
    mix(addr);
    for (std::size_t i = 0; i < 32u; ++i) {
        mix(ctx.gpr[i]);
        mix(std::bit_cast<std::uint32_t>(ctx.fpr[i]));
    }
    for (std::size_t i = 0; i < 128u; ++i) mix(std::bit_cast<std::uint32_t>(ctx.vfpu[i]));
    for (std::size_t i = 0; i < 16u; ++i       ) mix(ctx.vfpu_ctrl[i]);
    mix(ctx.hi);
    mix(ctx.lo);
    mix(ctx.fcr31);
    auto hash_bytes = [&mix](const std::uint8_t* p, std::size_t n) {
        std::size_t i = 0;
        for (; i + 8u <= n; i += 8u) {
            std::uint64_t v = 0;
            std::memcpy(&v, p + i, 8);
            mix(v);
        }
        if (i < n) {
            std::uint64_t v = 0;
            std::memcpy(&v, p + i, n - i);
            mix(v);
        }
    };
    hash_bytes(ram, ram_size);
    hash_bytes(vram, vram_size);
    return h;
}

} // namespace gt_diff
