/* GT PSP EBOOT 0x0019f18c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00161ce0(u32 p0);
extern u32 r8u_call_00164c84(u32 p0);
extern u32 r8u_call_0019f130(void * p0);

s32 r8u_fn_0019f18c(u8 * self)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;

    tmp3 = 0;
    for (tmp = r8u_call_0019f130(self);
    tmp != 0;
    tmp = r8u_call_00161ce0(tmp)) {
        tmp2 = r8u_call_00164c84(tmp);
        if (tmp2 != 0) {
            tmp3 = tmp;
        }
    }
    return tmp3;
}