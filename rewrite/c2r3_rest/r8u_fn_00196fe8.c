/* GT PSP EBOOT 0x00196fe8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00190d78(void * p0);
extern u8 r8u_data_004c5138[];
extern u8 r8u_data_004c5390[];

void r8u_fn_00196fe8(R8uV00196fe8_0 * self)
{
    GT_STORE_P(self->f_38 , r8u_data_004c5390);
    GT_STORE_P(self->f_0 , r8u_data_004c5138);
    r8u_call_00190d78(self);
    return;
}