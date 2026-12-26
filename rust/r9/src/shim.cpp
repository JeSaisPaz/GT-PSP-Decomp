// C ABI over the measured Allegrex FPU/VFPU semantics shared with the recompiler.
#include "fpu_c.h"
#include "vfpu.hpp"

extern "C" {
std::uint32_t r9_fpu_add(std::uint32_t a, std::uint32_t b, std::uint32_t *fcr) { return gt_fpu_add_bits(a, b, *fcr, fcr); }
std::uint32_t r9_fpu_sub(std::uint32_t a, std::uint32_t b, std::uint32_t *fcr) { return gt_fpu_sub_bits(a, b, *fcr, fcr); }
std::uint32_t r9_fpu_mul(std::uint32_t a, std::uint32_t b, std::uint32_t *fcr) { return gt_fpu_mul_bits(a, b, *fcr, fcr); }
std::uint32_t r9_fpu_div(std::uint32_t a, std::uint32_t b, std::uint32_t *fcr) { return gt_fpu_div_bits(a, b, *fcr, fcr); }
std::uint32_t r9_fpu_sqrt(std::uint32_t a, std::uint32_t *fcr) { return gt_fpu_sqrt_bits(a, *fcr, fcr); }
std::uint32_t r9_fpu_abs(std::uint32_t a, std::uint32_t *fcr) { return gt_fpu_abs_bits_fcr(a, fcr); }
std::uint32_t r9_fpu_neg(std::uint32_t a, std::uint32_t *fcr) { return gt_fpu_neg_bits_fcr(a, fcr); }
// mode: 0 round, 1 trunc, 2 ceil, 3 floor, 4 the FCR31 rounding mode
std::uint32_t r9_fpu_to_word(std::uint32_t a, std::uint32_t mode, std::uint32_t *fcr) { return gt_fpu_float_to_word_bits(a, mode, *fcr, fcr); }
std::uint32_t r9_fpu_from_word(std::uint32_t a, std::uint32_t *fcr) { return gt_fpu_cvt_s_w_bits(a, *fcr, fcr); }

bool r9_vfpu_exec(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) { return gt_vfpu::execute_register(reg, ctrl, word); }
std::uint32_t r9_vfpu_quad_lane(std::uint32_t field, std::uint32_t lane) { return gt_vfpu::vector_lane_index(field, 4u, lane); }
}
