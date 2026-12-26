/* GT PSP EBOOT 0x0019ea00 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00209d40(void * p0);
extern u8 r8u_data_004b6aa8[];
extern u8 r8u_data_004b6d00[];

void r8u_fn_0019ea00(R8uV0019ea00_0 * self)
{
    GT_STORE_P(self->f_38 , r8u_data_004b6d00);
    GT_STORE_P(self->f_0 , r8u_data_004b6aa8);
    r8u_call_00209d40(self);
    return;
}