/* GT PSP EBOOT 0x0019e528 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00209658(void * p0);
extern u8 r8u_data_004b6aa8[];
extern u8 r8u_data_004b6d00[];

void r8u_fn_0019e528(R8uV0019e528_0 * self)
{
    r8u_call_00209658(self);
    GT_STORE_P(self->f_38 , r8u_data_004b6d00);
    GT_STORE_P(self->f_0 , r8u_data_004b6aa8);
    return;
}