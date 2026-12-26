#pragma once

#include "ctx_format.hpp"
#include "psprecomp/allegrex_context.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace gt_diff {

struct Snapshot {
    std::vector<std::uint8_t> ram;
    std::vector<std::uint8_t> vram;
};

bool save_baseline(const std::string& dir, const std::uint8_t* ram, std::size_t ram_size,
                   const std::uint8_t* vram, std::size_t vram_size);
bool load_baseline(const std::string& dir, Snapshot& out);

void header_from_regs(const psprecomp::AllegrexContext& ctx, std::uint32_t addr,
                      std::int32_t thread_uid, const char* thread_name,
                      ContextHeader& out);

bool save_context(const std::string& path, const ContextHeader& header,
                  const std::vector<PageRef>& pages,
                  const std::vector<std::uint8_t>& page_bytes);
bool load_context(const std::string& path, ContextFile& out);

bool materialize(const Snapshot& baseline, const ContextFile& ctx, Snapshot& out);

std::uint64_t hash_regs_memory(const psprecomp::AllegrexContext& ctx, std::uint32_t addr,
                               const std::uint8_t* ram, std::size_t ram_size,
                               const std::uint8_t* vram, std::size_t vram_size);

} // namespace gt_diff
