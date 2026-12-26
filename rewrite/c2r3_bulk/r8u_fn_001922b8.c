/* GT PSP EBOOT 0x001922b8 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0031c920(void * p0, void * p1);
extern u32 r8u_call_0031ca54(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004881c4[];

u32 r8u_fn_001922b8(R8uV001922b8_0 * value, R8uV001922b8_1 * other)
{
    u32 tmp = 0;
    u8 ptr[16];

    r8u_call_0031c920(ptr,r8u_data_004881c4);
    tmp = r8u_call_0031ca54(ptr,other->f_0,0);
    value->f_120 = tmp;
    return tmp;
}