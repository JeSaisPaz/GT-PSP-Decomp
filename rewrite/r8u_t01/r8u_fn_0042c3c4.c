/* GT PSP EBOOT 0x0042c3c4 - translated from EBOOT decompilation */
#include "r8u_t01.h"

s32 r8u_fn_0042c3c4(R8uV0042c3c4_0 * self, s32 value2)
{
    s32 tmp;
    s32 tmp2;

    tmp = self->f_0;
    tmp2 = 0;
    if (value2 * 4 <= tmp) {
        tmp = tmp + value2 * -4;
        tmp2 = 4;
        if (value2 * 4 <= tmp) {
            tmp = tmp + value2 * -4;
            tmp2 = 8;
        }
    }
    if (value2 * 2 <= tmp) {
        tmp = tmp + value2 * -2;
        tmp2 = tmp2 + 2;
    }
    if (value2 <= tmp) {
        tmp = tmp - value2;
        tmp2 = tmp2 + 1;
    }
    self->f_0 = tmp;
    return tmp2;
}