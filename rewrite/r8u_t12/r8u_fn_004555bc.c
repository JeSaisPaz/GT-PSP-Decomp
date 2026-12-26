/* GT PSP EBOOT 0x004555bc - translated from EBOOT decompilation */
#include "r8u_t12.h"

extern void r8u_call_00358280(void * p0);
extern void r8u_call_00360654(u32 p0);
extern u8 r8u_data_004d7ad8[];

void r8u_fn_004555bc(R8uV004555bc_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004d7ad8);
    if (self->f_64 != '\0') {
        if (self->f_8 != 0) {
            r8u_call_00360654(self->f_8);
        }
        if (self->f_14 != 0) {
            r8u_call_00360654(self->f_14);
        }
        if (self->f_1c != 0) {
            r8u_call_00360654(self->f_1c);
        }
    }
    r8u_call_00358280(self);
    return;
}