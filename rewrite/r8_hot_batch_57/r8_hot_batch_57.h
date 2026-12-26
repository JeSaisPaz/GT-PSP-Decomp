#ifndef R8_HOT_BATCH_57_H
#define R8_HOT_BATCH_57_H

#include "../include/gt_types.h"

typedef struct R8Vec4 {
    float x, y, z, w;
} R8Vec4;

u64 r8_hb57_pair_a0_a1_00441dac(u32 a, u32 b);
u64 r8_hb57_pair_a0_a1_00441e2c(u32 a, u32 b);
u64 r8_hb57_pair_a0_a1_00441e58(u32 a, u32 b);
u64 r8_hb57_pair_a0_a1_00441e6c(u32 a, u32 b);
u64 r8_hb57_pair_a0_a1_00441f08(u32 a, u32 b);
u64 r8_hb57_pair_a0_a1_00441f1c(u32 a, u32 b);
u64 r8_hb57_pair_a0_a1_00441fa4(u32 a, u32 b);
u64 r8_hb57_pair_a0_a1_00441ff8(u32 a, u32 b);
u64 r8_hb57_pair_float_a0_00441ef0(u32 a, float f);
u64 r8_hb57_pair_float_a0_00441fe0(u32 a, float f);

void r8_hb57_add_components_0044269c(R8Vec4 *out, const R8Vec4 *a, const R8Vec4 *b);

#endif
