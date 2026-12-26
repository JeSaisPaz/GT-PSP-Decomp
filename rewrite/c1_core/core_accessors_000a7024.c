/* GT PSP EBOOT 0x000a7024 - member forward +0x0 */
#include "c1_core.h"

extern void ext_000a6f00(u32, u32, u32, u32);

void core_accessors_000a7024(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    ext_000a6f00(self->value, a1, a2, a3);
    return;
}
