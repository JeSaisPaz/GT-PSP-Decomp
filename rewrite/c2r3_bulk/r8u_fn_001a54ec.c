/* GT PSP EBOOT 0x001a54ec - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

float r8u_fn_001a54ec(float value, float value2, float value3, float value4)
{
    float tmp = 0;

    tmp = value - value2;
    if (r8u_abs(tmp) < value3) {
        value3 = value3 * value4;
        if (0.0f < tmp) {
            value2 = value2 + value3;
        }  else {
            value2 = value2 - value3;
        }
        if (value3 < r8u_abs(value - value2)) {
            return value2;
        }
        value2 = value;
    }  else {
        value2 = value2 + tmp * value4;
        if (r8u_abs(tmp * value4) < 0.01f) {
            value2 = value;
        }
    }
    return value2;
}