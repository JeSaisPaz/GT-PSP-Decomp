#pragma once

#include <cstdint>
#include "fpu_c.h"

namespace gt_vfpu {

// Allegrex scalar FPU result semantics, measured on hardware:
// - IEEE-754 single precision with the FCSR rounding mode (bits 0..1).
// - NaN operands: signaling NaN wins over quiet NaN; ties pick the first
//   operand; the chosen NaN is quieted (payload and sign kept).
// - Invalid operations produce the positive default NaN 0x7FC00000.
// - abs/neg quiet signaling NaNs (neg preserves the NaN sign bit).
// - FCSR bit 24 (FS) flushes denormal results to signed zero.
//
// The bit-exact implementation lives in fpu_c.h so readable C rewrites and
// the recompiler share one rule set; this header only adapts types/names.

inline constexpr std::uint32_t kFpuDefaultNan = GT_FPU_DEFAULT_NAN;
inline constexpr std::uint32_t kFpuSign = GT_FPU_SIGN;
inline constexpr std::uint32_t kFpuQuietBit = GT_FPU_QUIET_BIT;
inline constexpr std::uint32_t kFpuFsBit = GT_FPU_FS_BIT;
inline constexpr std::uint32_t kFpuInf = GT_FPU_INF;

// Exception flag bits (the same ordering the FCSR exposes at bits 2..6).
inline constexpr std::uint32_t kFpuExInexact = GT_FPU_EX_INEXACT;
inline constexpr std::uint32_t kFpuExUnderflow = GT_FPU_EX_UNDERFLOW;
inline constexpr std::uint32_t kFpuExOverflow = GT_FPU_EX_OVERFLOW;
inline constexpr std::uint32_t kFpuExDivZero = GT_FPU_EX_DIVZERO;
inline constexpr std::uint32_t kFpuExInvalid = GT_FPU_EX_INVALID;

inline std::uint32_t fpu_fcsr_with_exceptions(std::uint32_t fcr31,
                                              std::uint32_t ex) noexcept {
    return gt_fpu_fcsr_with_exceptions(fcr31, ex);
}

inline std::uint32_t fpu_finish(std::uint32_t result, std::uint32_t fcr31,
                                std::uint32_t ex,
                                std::uint32_t *next_fcr) noexcept {
    return gt_fpu_finish(result, fcr31, ex, next_fcr);
}

inline bool fpu_is_nan(std::uint32_t bits) noexcept {
    return gt_fpu_is_nan(bits) != 0;
}
inline bool fpu_is_snan(std::uint32_t bits) noexcept {
    return gt_fpu_is_snan(bits) != 0;
}
inline bool fpu_is_inf(std::uint32_t bits) noexcept {
    return gt_fpu_is_inf(bits) != 0;
}
inline bool fpu_is_zero(std::uint32_t bits) noexcept {
    return gt_fpu_is_zero(bits) != 0;
}
inline std::uint32_t fpu_quiet(std::uint32_t bits) noexcept {
    return gt_fpu_quiet(bits);
}
inline std::uint32_t fpu_binary_nan(std::uint32_t a, std::uint32_t b) noexcept {
    return gt_fpu_binary_nan(a, b);
}
inline bool fpu_any_nan(std::uint32_t a, std::uint32_t b) noexcept {
    return gt_fpu_any_nan(a, b) != 0;
}
inline std::uint32_t fpu_flush_result(std::uint32_t result,
                                      std::uint32_t fcr31) noexcept {
    return gt_fpu_flush_result(result, fcr31);
}
inline std::uint32_t fpu_round_mode(std::uint32_t fcr31) noexcept {
    return gt_fpu_round_mode(fcr31);
}
inline std::uint64_t fpu_sqrt_u64(std::uint64_t n) noexcept {
    return gt_fpu_sqrt_u64(n);
}
inline std::uint32_t fpu_round_ratio(bool neg, std::uint64_t num, std::uint64_t den,
                                     int exp2, std::uint32_t mode,
                                     std::uint32_t *ex = nullptr) noexcept {
    return gt_fpu_round_ratio(neg ? 1 : 0, num, den, exp2, mode, ex);
}

inline std::uint32_t fpu_add_bits(std::uint32_t a, std::uint32_t b,
                                  std::uint32_t fcr31,
                                  std::uint32_t *next_fcr = nullptr) noexcept {
    return gt_fpu_add_bits(a, b, fcr31, next_fcr);
}
inline std::uint32_t fpu_sub_bits(std::uint32_t a, std::uint32_t b,
                                  std::uint32_t fcr31,
                                  std::uint32_t *next_fcr = nullptr) noexcept {
    return gt_fpu_sub_bits(a, b, fcr31, next_fcr);
}
inline std::uint32_t fpu_mul_bits(std::uint32_t a, std::uint32_t b,
                                  std::uint32_t fcr31,
                                  std::uint32_t *next_fcr = nullptr) noexcept {
    return gt_fpu_mul_bits(a, b, fcr31, next_fcr);
}
inline std::uint32_t fpu_div_bits(std::uint32_t a, std::uint32_t b,
                                  std::uint32_t fcr31,
                                  std::uint32_t *next_fcr = nullptr) noexcept {
    return gt_fpu_div_bits(a, b, fcr31, next_fcr);
}
inline std::uint32_t fpu_sqrt_bits(std::uint32_t a, std::uint32_t fcr31,
                                   std::uint32_t *next_fcr = nullptr) noexcept {
    return gt_fpu_sqrt_bits(a, fcr31, next_fcr);
}

inline std::uint32_t fpu_abs_bits(std::uint32_t a) noexcept {
    return gt_fpu_abs_bits(a);
}
inline std::uint32_t fpu_neg_bits(std::uint32_t a) noexcept {
    return gt_fpu_neg_bits(a);
}
inline std::uint32_t fpu_mov_bits(std::uint32_t a) noexcept {
    return gt_fpu_mov_bits(a);
}
inline std::uint32_t fpu_abs_bits_fcr(std::uint32_t a,
                                      std::uint32_t &fcr31) noexcept {
    return gt_fpu_abs_bits_fcr(a, &fcr31);
}
inline std::uint32_t fpu_neg_bits_fcr(std::uint32_t a,
                                      std::uint32_t &fcr31) noexcept {
    return gt_fpu_neg_bits_fcr(a, &fcr31);
}

inline std::uint32_t fpu_float_to_word_bits(std::uint32_t a, std::uint32_t mode,
                                            std::uint32_t fcr31,
                                            std::uint32_t *next_fcr = nullptr) noexcept {
    return gt_fpu_float_to_word_bits(a, mode, fcr31, next_fcr);
}
inline std::uint32_t fpu_round_w_bits(std::uint32_t a,
                                      std::uint32_t fcr31) noexcept {
    return gt_fpu_round_w_bits(a, fcr31);
}
inline std::uint32_t fpu_trunc_w_bits(std::uint32_t a,
                                      std::uint32_t fcr31) noexcept {
    return gt_fpu_trunc_w_bits(a, fcr31);
}
inline std::uint32_t fpu_ceil_w_bits(std::uint32_t a,
                                     std::uint32_t fcr31) noexcept {
    return gt_fpu_ceil_w_bits(a, fcr31);
}
inline std::uint32_t fpu_floor_w_bits(std::uint32_t a,
                                      std::uint32_t fcr31) noexcept {
    return gt_fpu_floor_w_bits(a, fcr31);
}
inline std::uint32_t fpu_cvt_w_bits(std::uint32_t a,
                                    std::uint32_t fcr31) noexcept {
    return gt_fpu_cvt_w_bits(a, fcr31);
}
inline std::uint32_t fpu_cvt_s_w_bits(std::uint32_t src, std::uint32_t fcr31,
                                      std::uint32_t *next_fcr = nullptr) noexcept {
    return gt_fpu_cvt_s_w_bits(src, fcr31, next_fcr);
}

// Reference wrappers that update the FCR31 exception flags and cause bits in place.
inline std::uint32_t fpu_add_bits_fcr(std::uint32_t a, std::uint32_t b,
                                      std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_add_bits(a, b, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_sub_bits_fcr(std::uint32_t a, std::uint32_t b,
                                      std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_sub_bits(a, b, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_mul_bits_fcr(std::uint32_t a, std::uint32_t b,
                                      std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_mul_bits(a, b, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_div_bits_fcr(std::uint32_t a, std::uint32_t b,
                                      std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_div_bits(a, b, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_sqrt_bits_fcr(std::uint32_t a,
                                       std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_sqrt_bits(a, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_round_w_bits_fcr(std::uint32_t a,
                                          std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_float_to_word_bits(a, 0u, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_trunc_w_bits_fcr(std::uint32_t a,
                                          std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_float_to_word_bits(a, 1u, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_ceil_w_bits_fcr(std::uint32_t a,
                                         std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_float_to_word_bits(a, 2u, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_floor_w_bits_fcr(std::uint32_t a,
                                          std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_float_to_word_bits(a, 3u, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_cvt_w_bits_fcr(std::uint32_t a,
                                        std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_float_to_word_bits(a, 4u, fcr31, &next);
    fcr31 = next;
    return r;
}
inline std::uint32_t fpu_cvt_s_w_bits_fcr(std::uint32_t a,
                                          std::uint32_t &fcr31) noexcept {
    std::uint32_t next = fcr31;
    const std::uint32_t r = fpu_cvt_s_w_bits(a, fcr31, &next);
    fcr31 = next;
    return r;
}

} // namespace gt_vfpu
