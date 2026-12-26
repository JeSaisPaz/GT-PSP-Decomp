/* GT PSP EBOOT 0x00437db0 - translated from EBOOT decompilation */
#include "r8u_t02.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b5c(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004d1e30[];

void r8u_fn_00437db0(R8uV00437db0_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004d1e30);
    r8u_call_002579ec((void *)(((u32 *)self)+ 3));
    r8u_call_00257b5c(self);
    r8u_call_00331254(self,0x14,4);
    return;
}