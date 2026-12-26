/* GT PSP EBOOT 0x0018f1c0 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00209d40(void * p0);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004c8098[];
extern u8 r8u_data_004c82f0[];

void r8u_fn_0018f1c0(R8uV0018f1c0_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c8098);
    GT_STORE_P(self->f_38 , r8u_data_004c82f0);
    if (self->f_130 != 0) {
        r8u_call_00257930(self->f_130);
    }
    if (self->f_12c != 0) {
        r8u_call_00257930(self->f_12c);
    }
    r8u_call_00209d40(self);
    r8u_call_00331254(self,0x140,4);
}