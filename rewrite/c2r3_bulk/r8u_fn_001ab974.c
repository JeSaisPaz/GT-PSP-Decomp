/* GT PSP EBOOT 0x001ab974 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_001a3120(u32 p0);
extern u32 r8u_call_001a317c(u32 p0);
extern u32 r8u_call_001a6658(void * p0, u32 p1);
extern u32 r8u_call_001ab91c(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a10ac[];

s32 r8u_fn_001ab974(u32 value)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;
    s32 ptr[4];

    r8u_call_001a6658(ptr,value);
    tmp = r8u_call_001ab91c(value);
    tmp2 = ptr[0];
    if (ptr[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a10ac);
    }
    tmp2 = r8u_call_001a317c(tmp2);
    if (tmp2 != 0) {
        if (ptr[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a10ac);
        }
        tmp2 = r8u_call_001a3120(ptr[0]);
        tmp3 = 1;
        if (tmp2 != 0) goto label_001ab9f0;
    }
    tmp3 = 0;
    label_001ab9f0: r8u_call_002579ec(ptr);
    return tmp3 + tmp;
}