/* GT PSP EBOOT 0x0018da80 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_002740b0(void * p0);
extern u8 r8u_data_004c8620[];

u32 r8u_fn_0018da80(R8uV0018da80_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c8620);
    return r8u_call_002740b0(self);
}