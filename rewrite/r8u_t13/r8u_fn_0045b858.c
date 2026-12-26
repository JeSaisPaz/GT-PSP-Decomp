/* GT PSP EBOOT 0x0045b858 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern void r8u_call_0045b3e4(u32 p0, u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6);

void r8u_fn_0045b858(u32 value, s8 value2, u32 value3, u32 value4, u32 value5, u32 value6, R8uV0045b858_0 * arg_ptr_6)
{
    (void)value;

    r8u_call_0045b3e4(value4,(s32)value2,value5,value6,value3,arg_ptr_6->f_0,1);
    arg_ptr_6->f_0 = value3;
    return;
}