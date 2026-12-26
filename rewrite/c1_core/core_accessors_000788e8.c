/* GT PSP EBOOT 0x000788e8 - member forward +0x0 */
#include "c1_core.h"

extern void ext_00331254(u32, u32, u32, u32);

void core_accessors_000788e8(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    ext_00331254(self->value, a1, a2, a3);
    return;
}
