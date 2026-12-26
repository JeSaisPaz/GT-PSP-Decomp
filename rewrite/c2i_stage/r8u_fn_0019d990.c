/* GT PSP EBOOT 0x0019d990 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

void r8u_fn_0019d990(u32 value, R8uV0019d990_2 * value2, s32 value3)
{
    R8uV0019d990_0 * tmp = 0;
    R8uV0019d990_0 * tmp2 = 0;

    tmp2 = r8u_word_ptr(value3 * 0x28);
    *(u32 *)(void *)((u8 *)(GT_LOAD_P(R8uV0019d990_0, value2->f_a8)) + ((tmp2) + (0x20))) = value;
    if (((*(s32 *)(void *)((u8 *)(GT_LOAD_P(R8uV0019d990_0, value2->f_a8)) + ((tmp2) + (8))) == 0) && (tmp = GT_LOAD_P(R8uV0019d990_0, value2->f_a8) + (value3 + -1) * 0x28, -1 < value3 + -1)) && (tmp->f_8 == 1)) {
        tmp->f_20 = value;
    }
    tmp = GT_LOAD_P(R8uV0019d990_0, value2->f_a8);
    if (((*(s32 *)(void *)((u8 *)(tmp) + ((tmp2) + (8))) == 1) && (tmp2 = (void *)(((u8 *)tmp)+ (value3 + 1) * 0x28), value3 + 1 < ((s32) ((u32) (((u8 *)(GT_LOAD_P(void, value2->f_ac)) - (u8 *)(tmp)) >> 3) * 0xcccccccdu)))) && (tmp2->f_8 == 0)) {
        tmp2->f_20 = value;
    }
    return;
}