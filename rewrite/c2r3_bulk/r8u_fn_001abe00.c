/* GT PSP EBOOT 0x001abe00 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0019f54c(void * p0, u32 p1);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_001abc78(u32 p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a10c4[];

void r8u_fn_001abe00(u32 value, u32 value2, s32 value3, u32 value4)
{
    s32 tmp = 0;
    u32 ptr[3];

    (void)value;

    if (value3 == 1) {
        r8u_call_0019f54c(ptr,value4);
        r8u_call_001a7370(&tmp,value2);
        if (tmp == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
        }
        r8u_call_001abc78(tmp,ptr[0]);
        r8u_call_002579ec(&tmp);
        r8u_call_002579ec(ptr);
    }
    return;
}