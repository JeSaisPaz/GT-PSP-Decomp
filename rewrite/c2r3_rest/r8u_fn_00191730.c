/* GT PSP EBOOT 0x00191730 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00190d78(void * p0);
extern u8 r8u_data_004c5ae8[];
extern u8 r8u_data_004c5d40[];

void r8u_fn_00191730(R8uV00191730_0 * self)
{
    GT_STORE_P(self->f_38 , r8u_data_004c5d40);
    GT_STORE_P(self->f_0 , r8u_data_004c5ae8);
    r8u_call_00190d78(self);
    return;
}