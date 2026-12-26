/* GT PSP EBOOT 0x0044b0a8 - translated from EBOOT decompilation */
#include "r8u_t10.h"

u32 r8u_fn_0044b0a8(R8uV0044b0a8_0 * value, R8uV0044b0a8_1 * other)
{
    s16 tmp;
    u32 tmp2;

    tmp = ((u16) value->f_8);
    if (tmp == 10) {
        if (other->f_14 == other->f_0) {
            tmp2 = 1;
            other->f_10 = other->f_4;
        }  else {
            tmp2 = 0;
        }
    }  else if (tmp == 0xb) {
        if (other->f_14 == other->f_4) {
            tmp2 = 1;
        }  else {
            tmp2 = 0;
        }
    }  else if (tmp == 2) {
        tmp2 = 1;
    }  else if (tmp == 3) {
        tmp2 = 1;
    }  else {
        tmp2 = 0;
    }
    return tmp2;
}