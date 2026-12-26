/* GT PSP EBOOT 0x001a500c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

void r8u_fn_001a500c(u32 value, u32 value2, R8uV001a500c_0 * third, R8uV001a500c_1 * fourth)
{
    u64 tmp = 0;
    u8 ptr[16];
    u8 ptr2[16];

    ptr._8_8_ = fourth->f_18;
    ptr._4_4_ = fourth->f_4;
    ptr._0_4_ = fourth->f_0;
    ptr = r8u_word_ptr(vsub_q(*(undefined1 (*) [16])((void *)(((u32 *)fourth)+ 2)),ptr));
    ptr = r8u_word_ptr(vscl_q(ptr,value));
    ptr2._8_8_ = fourth->f_18;
    ptr2._4_4_ = fourth->f_4;
    ptr2._0_4_ = fourth->f_0;
    ptr = r8u_word_ptr(vadd_q(ptr2,ptr));
    tmp = vsub_p(ptr._8_8_,ptr._0_8_);
    tmp = vscl_p(tmp,value2);
    tmp = vadd_p(ptr._0_8_,tmp);
    third->f_0 = (s32)tmp;
    third->f_4 = (s32)((u64)tmp >> 0x20);
    return;
}