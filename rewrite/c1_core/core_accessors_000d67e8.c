/* GT PSP EBOOT 0x000d67e8 - member forward +0x618 */
#include "c1_core.h"

extern void ext_000cde14(u32, u32, u32, u32);

void core_accessors_000d67e8(GtCoreU32_618 *self, u32 a1, u32 a2, u32 a3)
{
    ext_000cde14(self->value, a1, a2, a3);
    return;
}
