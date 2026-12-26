/* GT PSP EBOOT 0x00438784 - translated from EBOOT decompilation */
#include "r8u_t03.h"

extern void r8u_call_0030823c(void * p0);
extern void r8u_call_00309ddc(void * p0);
extern void r8u_call_00360654(void * p0);
extern u8 r8u_data_004d24b8[];
extern u8 r8u_data_004d24e8[];

void r8u_fn_00438784(R8uV00438784_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004d24b8);
    GT_STORE_P(self->f_f8 , r8u_data_004d24e8);
    r8u_call_0030823c((void *)(((u32 *)self)+ 0x3e));
    r8u_call_00309ddc(self);
    r8u_call_00360654(self);
    return;
}