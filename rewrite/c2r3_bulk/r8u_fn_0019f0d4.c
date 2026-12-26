/* GT PSP EBOOT 0x0019f0d4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001ecafc(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u8 r8u_data_004f2ed8[];

void r8u_fn_0019f0d4(R8uV0019f0d4_0 * value)
{
    u32 ptr[4];

    if (value->f_150 != 0) {
        r8u_call_001ecafc(value->f_150);
        r8u_call_00257ab8(ptr,r8u_data_004f2ed8);
        if ((void *)((void *)(((u8 *)value)+ 0x150)) != (void *)ptr) {
            r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x150)),ptr[0]);
        }
        r8u_call_002579ec(ptr);
    }
    return;
}