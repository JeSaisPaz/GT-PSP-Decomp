/* GT PSP EBOOT 0x001d5e30 - pass field +0x9c as a float argument, then copy +0x80 to +0xa0. */
#include "r4_call.h"

void r4_floatcallee_001d5b88(void *self, float speed);

u32 r4_wrapper_001d5e30(void *a0, void *a1, void *a2, void *a3)
{
    R4CallSelf1d5e30 *self = a0;
    u32 value;

    (void)a1; (void)a2; (void)a3;
    (void)r4_floatcallee_001d5b88(a0, self->field_009c);
    value = self->field_0080;
    self->field_00a0 = value;
    return value;
}
