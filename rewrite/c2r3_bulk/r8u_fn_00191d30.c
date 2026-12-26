/* GT PSP EBOOT 0x00191d30 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

u32 r8u_fn_00191d30(float value, R8uV00191d30_0 * value2)
{
    u32 tmp = 0;
    float tmp2 = 0;

    tmp2 = 0.0f;
    tmp = 0;
    if (value < 0.0f) {
        tmp2 = value2->f_148;
        value = value + value2->f_138;
        if (tmp2 < value2->f_138) {
            tmp = 1;
            value2->f_138 = value;
            if (value < tmp2) goto label_00191d98;
        }
    }  else {
        value = value + value2->f_138;
        if (value2->f_138 < 0.0f) {
            tmp = 1;
            value2->f_138 = value;
            if (0.0f < value) {
                label_00191d98: value2->f_138 = tmp2;
                return 1;
            }
        }
    }
    return tmp;
}