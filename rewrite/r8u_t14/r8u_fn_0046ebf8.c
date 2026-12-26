/* GT PSP EBOOT 0x0046ebf8 - translated from EBOOT decompilation */
#include "r8u_t14.h"

extern void r8u_call_0035934c(void * p0);
extern u8 r8u_data_004d7df0[];

void r8u_fn_0046ebf8(R8uV0046ebf8_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004d7df0);
    r8u_call_0035934c((void *)(((u32 *)self)+ 7));
    return;
}