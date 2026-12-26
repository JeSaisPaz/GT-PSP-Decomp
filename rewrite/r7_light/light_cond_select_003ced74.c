/* GT PSP EBOOT 0x003ced74 - conditional select: value_b defaults to value_a when zero;
 * when flag is zero the result is value_b, otherwise value_a. */
#include "r7_light.h"

s32 light_cond_select_003ced74(s8 flag, s32 value_a, s32 value_b)
{
    if (value_b == 0)
        value_b = value_a;
    if (flag == 0)
        value_a = value_b;
    return value_a;
}
