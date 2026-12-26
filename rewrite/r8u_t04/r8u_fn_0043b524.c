/* GT PSP EBOOT 0x0043b524 - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern void r8u_call_00331254(u32 p0);
extern void r8u_call_00360654(void * p0);
extern void r8u_call_0038a4d0(u32 p0, u32 p1, void * p2);
extern u8 r8u_data_004d30f8[];
extern u8 r8u_data_004d3118[];

void r8u_fn_0043b524(R8uV0043b524_0 * self)
{
    u8 ptr[16];

    GT_STORE_P(self->f_0 , r8u_data_004d30f8);
    r8u_call_0038a4d0(self->f_4,self->f_8,ptr);
    if (self->f_4 != 0) {
        r8u_call_00331254(self->f_4);
    }
    GT_STORE_P(self->f_0 , r8u_data_004d3118);
    r8u_call_00360654(self);
    return;
}