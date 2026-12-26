/* GT PSP EBOOT 0x0042d304 - tail call with a1 sign-extended from the low byte */
#include "r8_hot_batch_101.h"

void *r8_hb101_tail_s8_0042d304(R8VtblObj *obj, u32 value)
{
    return r8_ext_0029d95c(obj, (u32)(s32)(s8)value);
}
