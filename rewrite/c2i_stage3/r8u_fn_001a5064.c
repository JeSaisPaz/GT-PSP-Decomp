/* GT PSP EBOOT 0x001a5064 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

void r8u_fn_001a5064(u32 value, u32 value2, R8uV001a5064_0 * third, R8uV001a5064_0 * fourth)
{
    u8 ptr[16];
    u8 ptr2[16];

    ptr = r8u_word_ptr(vsub_q(fourth->f_4,fourth->f_0));
    ptr = r8u_word_ptr(vscl_q(ptr,value));
    ptr = r8u_word_ptr(vadd_q(fourth->f_0,ptr));
    ptr2 = r8u_word_ptr(vsub_q(fourth->f_8,fourth->f_c));
    ptr2 = r8u_word_ptr(vscl_q(ptr2,value));
    ptr2 = r8u_word_ptr(vadd_q(fourth->f_c,ptr2));
    ptr2 = r8u_word_ptr(vsub_q(ptr2,ptr));
    ptr2 = r8u_word_ptr(vscl_q(ptr2,value2));
    ptr = r8u_word_ptr(vadd_q(ptr,ptr2));
    third->f_0 = ptr._0_4_;
    third->f_4 = ptr._4_4_;
    third->f_8 = ptr._8_4_;
    third->f_c = ptr._12_4_;
    return;
}