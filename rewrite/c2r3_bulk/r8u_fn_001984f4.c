/* GT PSP EBOOT 0x001984f4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001b6380(void * p0);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004b8ab0[];

void r8u_fn_001984f4(R8uV001984f4_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004b8ab0);
    r8u_call_002579ec((void *)(((u32 *)self)+ 10));
    r8u_call_002579ec((void *)(((u32 *)self)+ 9));
    if (self->f_20 != 0) {
        r8u_call_00257930(self->f_20);
    }
    r8u_call_001b6380(self);
    r8u_call_00331254(self,0x2c,4);
    return;
}