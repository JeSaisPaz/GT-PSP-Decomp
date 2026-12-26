/* GT PSP EBOOT 0x0019a304 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0019e9e4(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004c75f8[];
extern u8 r8u_data_004c7850[];

void r8u_fn_0019a304(R8uV0019a304_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c75f8);
    GT_STORE_P(self->f_38 , r8u_data_004c7850);
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x5b));
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x5a));
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x59));
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x58));
    r8u_call_0019e9e4(self);
    r8u_call_00331254(self,0x170,4);
}