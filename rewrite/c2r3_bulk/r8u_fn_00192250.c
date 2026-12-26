/* GT PSP EBOOT 0x00192250 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0031c920(void * p0, void * p1);
extern u32 r8u_call_0031c968(void * p0, u32 p1);
extern void r8u_call_00381eb8(u32 p0, u32 p1, void * p2);
extern u8 r8u_data_004881c4[];

u32 r8u_fn_00192250(u32 value, R8uV00192250_0 * value2)
{
    u32 tmp = 0;
    u8 ptr[4];
    u8 ptr2[12];

    r8u_call_0031c920(ptr2,r8u_data_004881c4);
    tmp = r8u_call_0031c968(ptr2,value2->f_120);
    r8u_call_00381eb8(value,tmp,ptr);
    return value;
}