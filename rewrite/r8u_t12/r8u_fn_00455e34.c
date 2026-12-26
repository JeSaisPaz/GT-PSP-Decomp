/* GT PSP EBOOT 0x00455e34 - translated from EBOOT decompilation */
#include "r8u_t12.h"

extern void * r8u_call_0045542c(void * p0, u32 p1, u32 p2, u32 p3, u32 p4, u32 p5);

void r8u_fn_00455e34(u32 value, u32 value2, u32 value3, s8 value4, u32 value5, void * value6, s32 value7, R8uV00455e34_1 * arg_ptr_7)
{
    void * tmp;

    (void)value;
    (void)value5;

    tmp = r8u_call_0045542c(value6,(s32)value4,value2,value3,value7,arg_ptr_7->f_0 + value7);
    arg_ptr_7->f_0 = (u8 *)(tmp) - (u8 *)(value6);
    return;
}