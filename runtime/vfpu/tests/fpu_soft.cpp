// The integer implementation of fpu_c.h, for fpu_ops_test to compare the host fast paths with.
#define GT_FPU_SOFT_ONLY 1
#include "../fpu_c.h"

#include <cstdint>

std::uint32_t soft_fpu(int op, std::uint32_t a, std::uint32_t b, std::uint32_t fcr31, std::uint32_t *next) {
    switch (op) {
    case 0: return gt_fpu_add_bits(a, b, fcr31, next);
    case 1: return gt_fpu_sub_bits(a, b, fcr31, next);
    case 2: return gt_fpu_mul_bits(a, b, fcr31, next);
    case 3: return gt_fpu_div_bits(a, b, fcr31, next);
    case 4: return gt_fpu_cvt_s_w_bits(a, fcr31, next);
    default: return gt_fpu_sqrt_bits(a, fcr31, next);
    }
}
