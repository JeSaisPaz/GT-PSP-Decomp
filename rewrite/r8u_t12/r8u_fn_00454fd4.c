/* GT PSP EBOOT 0x00454fd4 - translated from EBOOT decompilation */
#include "r8u_t12.h"

extern void r8u_call_00358280(void * p0);
extern void r8u_call_00360654(u32 p0);
extern u8 r8u_data_004d7ac8[];

void r8u_fn_00454fd4(R8uV00454fd4_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004d7ac8);
    if (self->f_43 != '\0') {
        if (self->f_8 != 0) {
            r8u_call_00360654(self->f_8);
        }
        if (self->f_14 != 0) {
            r8u_call_00360654(self->f_14);
        }
        if (self->f_1c != 0) {
            r8u_call_00360654(self->f_1c);
        }
        if (self->f_24 != 0) {
            r8u_call_00360654(self->f_24);
        }
    }
    r8u_call_00358280(self);
    return;
}