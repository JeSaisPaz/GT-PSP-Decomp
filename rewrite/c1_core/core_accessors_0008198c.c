/* GT PSP EBOOT 0x0008198c - member forward +0xc */
#include "c1_core.h"

extern void ext_000818b0(u32, u32, u32, u32);

void core_accessors_0008198c(GtCoreU32_c *self, u32 a1, u32 a2, u32 a3)
{
    ext_000818b0(self->value, a1, a2, a3);
    return;
}
