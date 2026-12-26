/* GT PSP EBOOT 0x00191cb8 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

u32 r8u_fn_00191cb8(float value, R8uV00191cb8_0 * value2)
{
    u32 tmp = 0;
    float tmp2 = 0;

    tmp2 = 0.0f;
    tmp = 0;
    if (value < 0.0f) {
        tmp2 = value2->f_144;
        value = value + value2->f_134;
        if (tmp2 < value2->f_134) {
            tmp = 1;
            value2->f_134 = value;
            if (value < tmp2) goto label_00191d20;
        }
    }  else {
        value = value + value2->f_134;
        if (value2->f_134 < 0.0f) {
            tmp = 1;
            value2->f_134 = value;
            if (0.0f < value) {
                label_00191d20: value2->f_134 = tmp2;
                return 1;
            }
        }
    }
    return tmp;
}