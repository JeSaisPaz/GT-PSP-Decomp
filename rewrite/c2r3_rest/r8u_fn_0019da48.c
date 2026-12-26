/* GT PSP EBOOT 0x0019da48 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_fpu.h"

void r8u_fn_0019da48(float value_float, R8uV0019da48_2 * value2, s32 value3)
{
    u32 value = gt_fpu_bits(value_float);
    R8uV0019da48_0 * tmp = 0;
    R8uV0019da48_0 * tmp2 = 0;
    s32 off = 0;

    off = value3 * 0x28;
    *(u32 *)(void *)((u8 *)(GT_LOAD_P(R8uV0019da48_0, value2->f_a8)) + (off + 0x24)) = value;
    if (((*(s32 *)(void *)((u8 *)(GT_LOAD_P(R8uV0019da48_0, value2->f_a8)) + (off + 8)) == 1) && (tmp = (void *) (GT_LOAD_P(u8, value2->f_a8) + (value3 + -1) * 0x28), -1 < value3 + -1)) && (tmp->f_8 == 0)) {
        tmp->f_24 = value;
    }
    tmp = GT_LOAD_P(R8uV0019da48_0, value2->f_a8);
    if (((*(s32 *)(void *)((u8 *)(tmp) + (off + 8)) == 0) && (tmp2 = (void *)(((u8 *)tmp)+ (value3 + 1) * 0x28), value3 + 1 < ((s32) ((u32) (((u8 *)(GT_LOAD_P(void, value2->f_ac)) - (u8 *)(tmp)) >> 3) * 0xcccccccdu)))) && (tmp2->f_8 == 1)) {
        tmp2->f_24 = value;
    }
    return;
}