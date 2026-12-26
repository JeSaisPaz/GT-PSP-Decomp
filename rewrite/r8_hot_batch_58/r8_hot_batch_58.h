#ifndef R8_HOT_BATCH_58_H
#define R8_HOT_BATCH_58_H

#include "../include/gt_types.h"

typedef struct R8Vec4 {
    float x, y, z, w;
} R8Vec4;

typedef struct R8Vtbl {
    u32 slot[1];
} R8Vtbl;

typedef struct R8InitObj58 {
    GT_PTR32(const R8Vtbl) vtbl;
    u32 w4, w8, wc;
    u8 pad10[4];
    u8 byte14;
    u8 byte15;
} R8InitObj58;

extern const R8Vtbl r8_vt_004d30e0[];

u64 r8_hb58_pair_a0_a1_00441e18(u32 a, u32 b);
u64 r8_hb58_pair_a0_a1_00441e80(u32 a, u32 b);
u64 r8_hb58_pair_a0_a1_00441e94(u32 a, u32 b);
u64 r8_hb58_pair_a0_a1_00441ec8(u32 a, u32 b);
u64 r8_hb58_pair_a0_a1_00441edc(u32 a, u32 b);
u64 r8_hb58_pair_a0_a1_00441f44(u32 a, u32 b);
u64 r8_hb58_pair_a0_a1_00441f6c(u32 a, u32 b);
u64 r8_hb58_pair_a0_a1_00441fcc(u32 a, u32 b);
u64 r8_hb58_pair_a0_a1_0044200c(u32 a, u32 b);
u64 r8_hb58_pair_float_a0_00441de0(u32 a, float f);
u64 r8_hb58_pair_float_a0_00441e40(u32 a, float f);

void r8_hb58_init_obj_003d72f4(R8InitObj58 *obj, u8 a, u8 b);
void r8_hb58_sub_components_00442658(R8Vec4 *out, const R8Vec4 *a, const R8Vec4 *b);

#endif
