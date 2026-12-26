/* GT PSP EBOOT 0x000c157c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000c157c_op(u32 value, u32 value_b, s32 value_c)
{
    r2_ext_000c14ac(value, value_c + 1, value_b);
    __asm__ __volatile__("" ::: "memory");
    return;
}
