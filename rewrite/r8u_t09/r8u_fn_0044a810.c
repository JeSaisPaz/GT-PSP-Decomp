/* GT PSP EBOOT 0x0044a810 - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern void r8u_call_003306b4(u32 p0);
extern void r8u_call_00360654(u32 p0);

void r8u_fn_0044a810(R8uV0044a810_0 * value)
{
    s32 tmp;

    tmp = value->f_c;
    if (tmp == 0) {
        return;
    }
    r8u_call_003306b4(tmp);
    r8u_call_00360654(tmp);
    return;
}