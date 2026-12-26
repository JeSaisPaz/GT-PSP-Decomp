/* GT PSP EBOOT 0x001a0284 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u32 r8u_call_003f23a8(void * p0, u32 p1);

u32 r8u_fn_001a0284(void * value, void * value2, u32 value3)
{
    R8uV001a0284_0 * tmp = 0;
    u32 tmp2 = 0;
    s32 tmp3 = 0;

    tmp3 = r8u_call_003f23a8((void *)(((u8 *)value)+ 0x16c),value3);
    tmp2 = 0;
    if (((void *)(((u8 *)value)+ 0x170 )!= tmp3) && (tmp2 = 1, value2 != tmp3 + 0x14)) {
        r8u_call_00257ad8(value2,tmp->f_14);
        tmp2 = 1;
    }
    return tmp2;
}