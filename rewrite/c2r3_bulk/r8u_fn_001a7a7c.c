/* GT PSP EBOOT 0x001a7a7c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0019f54c(void * p0, u32 p1);
extern void r8u_call_001a6b80(u32 p0, u32 p1);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern u32 r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a10c4[];

u32 r8u_fn_001a7a7c(u32 value, u32 value2, s32 value3, u32 value4)
{
    u32 tmp = 0;
    s32 tmp2 = 0;
    u32 ptr[3];

    (void)value;

    tmp = 0;
    if (0 < value3) {
        r8u_call_0019f54c(ptr,value4);
        r8u_call_002579ec(ptr);
        tmp = ptr[0];
    }
    r8u_call_001a7370(&tmp2,value2);
    if (tmp2 == 0) {
        r8u_call_00257b7c(r8u_data_004a10c4);
    }
    r8u_call_001a6b80(tmp2,tmp);
    return r8u_call_002579ec(&tmp2);
}