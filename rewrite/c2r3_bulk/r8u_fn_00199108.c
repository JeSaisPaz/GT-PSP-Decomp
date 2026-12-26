/* GT PSP EBOOT 0x00199108 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

void r8u_fn_00199108(float value, R8uV00199108_0 * value2)
{
    float tmp = 0;
    float tmp2 = 0;

    tmp = value2->f_124;
    if (!(value < value2->f_124)) {
        tmp = value;
    }
    tmp2 = value2->f_128;
    if (!(value2->f_128 < tmp)) {
        tmp2 = tmp;
    }
    value2->f_14c = tmp2;
    value2->f_13c = value2->f_13c | 0x40;
    return;
}