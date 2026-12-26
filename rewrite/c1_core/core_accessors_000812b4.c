/* GT PSP EBOOT 0x000812b4 - member forward +0xc */
#include "c1_core.h"

extern void ext_00080eb4(u32, u32, u32, u32);

void core_accessors_000812b4(GtCoreU32_c *self, u32 a1, u32 a2, u32 a3)
{
    ext_00080eb4(self->value, a1, a2, a3);
    return;
}
