/* GT PSP EBOOT 0x00190e10 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001fe98c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004c4ec0[];
extern u8 r8u_data_004c5118[];

void r8u_fn_00190e10(R8uV00190e10_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c4ec0);
    GT_STORE_P(self->f_38 , r8u_data_004c5118);
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x47));
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x46));
    r8u_call_001fe98c(self);
    r8u_call_00331254(self,0x120,4);
}