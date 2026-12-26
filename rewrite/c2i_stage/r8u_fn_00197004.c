/* GT PSP EBOOT 0x00197004 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00190d78(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004c5138[];
extern u8 r8u_data_004c5390[];

u32 r8u_fn_00197004(R8uV00197004_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c5138);
    GT_STORE_P(self->f_38 , r8u_data_004c5390);
    r8u_call_00190d78(self);
    r8u_call_00331254(self,0x130,4);
    return 0;
}