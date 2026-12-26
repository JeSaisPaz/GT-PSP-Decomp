/* GT PSP EBOOT 0x0044d2f4 - translated from EBOOT decompilation */
#include "r8u_t10.h"

extern void r8u_call_00331254(void * p0);
extern void r8u_call_00360654(u32 p0);
extern void r8u_call_0044d2f4(u32 p0, u32 p1);

void r8u_fn_0044d2f4(u32 value, R8uV0044d2f4_0 * value2)
{
    R8uV0044d2f4_0 * tmp;

    while (value2 != 0) {
        r8u_call_0044d2f4(value,value2->f_c);
        tmp = GT_LOAD_P(R8uV0044d2f4_0, value2->f_8);
        if (value2->f_14 != 0) {
            r8u_call_00360654(value2->f_14);
        }
        r8u_call_00331254(value2);
        value2 = tmp;
    }
    return;
}