/* GT PSP EBOOT 0x000a1e54 - member forward +0x0 */
#include "c1_core.h"

extern void ext_000a1d50(u32, u32, u32, u32);

void core_accessors_000a1e54(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    ext_000a1d50(self->value, a1, a2, a3);
    return;
}
