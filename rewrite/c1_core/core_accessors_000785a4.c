/* GT PSP EBOOT 0x000785a4 - member forward +0x4 */
#include "c1_core.h"

extern void ext_000783ac(u32, u32, u32, u32);

void core_accessors_000785a4(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3)
{
    ext_000783ac(self->value, a1, a2, a3);
    return;
}
