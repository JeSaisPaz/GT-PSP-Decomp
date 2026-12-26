/* GT PSP EBOOT 0x001a4dfc - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_0036ae4c(u32 p0, u32 p1, u32 p2, u32 p3);
extern float r8u_call_0036af68(u32 p0, u32 p1);

float r8u_fn_001a4dfc(R8uV001a4dfc_0 * value)
{
    s32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    float tmp4 = 0;

    tmp3 = value->f_10c;
    tmp2 = value->f_108;
    tmp = r8u_call_0036ae4c(tmp2,tmp3,0,0);
    if (tmp < 1) {
        tmp4 = (float)r8u_call_0036af68((tmp2 & 1)| tmp3 << 0x1f | tmp2 >> 1,tmp3 >> 1);
        tmp4 = tmp4 + tmp4;
    }  else {
        tmp4 = (float)r8u_call_0036af68(tmp2,tmp3);
    }
    return tmp4 / 60.0f;
}