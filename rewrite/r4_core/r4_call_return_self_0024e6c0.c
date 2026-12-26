/* GT PSP EBOOT 0x0024e6c0 - call 0x00272aa0, then return self. */
#include "r4_core.h"

void r4_tgt_00272aa0(void *a0, u32 a1, u32 a2, u32 a3);

void *r4_call_return_self_0024e6c0(void *self, u32 a1, u32 a2, u32 a3)
{
    (void)r4_tgt_00272aa0(self, a1, a2, a3);
    return self;
}
