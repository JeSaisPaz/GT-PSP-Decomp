/* GT PSP EBOOT 0x00472afc - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern void r8u_call_00360654(u32 p0);

void r8u_fn_00472afc(R8uV00472afc_0 * value)
{
    if (value->f_80 != '\0') {
        if (value->f_78 != 0) {
            r8u_call_00360654(value->f_78);
        }
        value->f_78 = 0;
        value->f_80 = 0;
    }
    if (value->f_94 != 0) {
        r8u_call_00360654(value->f_94);
    }
    value->f_a0 = 0;
    value->f_94 = 0;
    value->f_98 = 0;
    value->f_9c = 0;
    return;
}