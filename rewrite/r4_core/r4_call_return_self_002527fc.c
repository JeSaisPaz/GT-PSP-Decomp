/* GT PSP EBOOT 0x002527fc - call 0x00252784, then return self. */
#include "r4_core.h"

u32 r4_tgt_00252784(void *a0, u32 a1, u32 a2, u32 a3);

void *r4_call_return_self_002527fc(void *self, u32 a1, u32 a2, u32 a3)
{
    (void)r4_tgt_00252784(self, a1, a2, a3);
    return self;
}
