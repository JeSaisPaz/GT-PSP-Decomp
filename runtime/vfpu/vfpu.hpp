#pragma once

#include <cstddef>
#include <cstdint>

namespace gt_vfpu {

constexpr std::uint32_t kDefaultNan = 0x7F800001u;
constexpr std::uint32_t kInf = 0x7F800000u;
constexpr std::uint32_t kNinf = 0xFF800000u;
constexpr std::uint32_t kOne = 0x3F800000u;
constexpr std::uint32_t kIdentityPrefix = 0x000000E4u;

// VFPU register file: 128 scalar lanes, stored as bit patterns.
// The index mapping is field -> 4*(field & 31) + ((field >> 5) & 3).
inline constexpr std::size_t scalar_index(std::uint32_t field) noexcept {
    return static_cast<std::size_t>(4u * (field & 0x1Fu) + ((field >> 5u) & 3u));
}

// Control registers: 0 SPFX, 1 TPFX, 2 DPFX, 3 CC, 4..15 (INF4/REV/RCX).
struct State {
    std::uint32_t reg[128]{};
    std::uint32_t ctrl[16]{};
};

void init_state(State &state) noexcept;

// Register lane index for a vector operand field and length 1..4.
std::uint32_t vector_lane_index(std::uint32_t field, std::uint32_t length,
                                std::uint32_t lane) noexcept;

// Read/write a vector operand of length n from/to raw register file.
void read_vector(const std::uint32_t *reg, std::uint32_t field, std::uint32_t length,
                 std::uint32_t out[4]) noexcept;
void write_vector(std::uint32_t *reg, std::uint32_t field, std::uint32_t length,
                  const std::uint32_t in[4]) noexcept;

// Execute one register-to-register VFPU instruction word (no memory or GPR
// side effects). Returns true when the word is a recognised VFPU ALU/prefix
// instruction, false for memory/COP2/branch words left to the caller.
bool execute_register(State &state, std::uint32_t word) noexcept;

// Execute one register instruction given separate register/control arrays.
bool execute_register(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept;

// Memory-facing helpers used by the recompiler lowering.
void load_scalar(std::uint32_t *reg, std::uint32_t field, std::uint32_t value) noexcept;
[[nodiscard]] std::uint32_t store_scalar(const std::uint32_t *reg, std::uint32_t field) noexcept;

[[nodiscard]] bool is_vfpu_memory_op(std::uint32_t word) noexcept;
[[nodiscard]] bool is_vfpu_register_op(std::uint32_t word) noexcept;

// Lane-level reference helpers (exposed for tests and the hardware predictor).
[[nodiscard]] std::uint32_t vadd_bits(std::uint32_t a, std::uint32_t b) noexcept;
[[nodiscard]] std::uint32_t vsub_bits(std::uint32_t a, std::uint32_t b) noexcept;
[[nodiscard]] std::uint32_t vmul_bits(std::uint32_t a, std::uint32_t b) noexcept;
[[nodiscard]] std::uint32_t vdiv_bits(std::uint32_t a, std::uint32_t b) noexcept;
[[nodiscard]] std::uint32_t vsqrt_bits(std::uint32_t a) noexcept;
[[nodiscard]] std::uint32_t vrcp_bits(std::uint32_t a) noexcept;
[[nodiscard]] std::uint32_t vrsq_bits(std::uint32_t a) noexcept;
[[nodiscard]] std::uint32_t vexp2_bits(std::uint32_t a) noexcept;
[[nodiscard]] std::uint32_t vlog2_bits(std::uint32_t a) noexcept;
[[nodiscard]] std::uint32_t vdot_bits(const std::uint32_t s[4], const std::uint32_t t[4]) noexcept;

// Hardware programme length helpers.
[[nodiscard]] std::uint32_t vsin_bits(std::uint32_t radians_quarter) noexcept;
[[nodiscard]] std::uint32_t vcos_bits(std::uint32_t radians_quarter) noexcept;
void vsincos_bits(std::uint32_t arg, std::uint32_t &sin_out, std::uint32_t &cos_out) noexcept;

} // namespace gt_vfpu
