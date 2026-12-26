/* GT PSP EBOOT 0x00248f7c - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_0024ccb0(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_00248f7c(void * a0, void * a1, void * a2, void * a3)
{
    R4CallCount74 *self = a0;
    u32 value;
    (void)r4_tgt_0024ccb0(a0, a1, a2, a3);
    value = self->count - 1u;
    self->count = value;
    return value;
}
