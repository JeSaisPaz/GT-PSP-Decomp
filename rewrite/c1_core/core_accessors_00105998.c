/* GT PSP EBOOT 0x00105998 - member forward +0x0 */
#include "c1_core.h"

extern void ext_002ee654(u32, u32, u32, u32);

void core_accessors_00105998(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    ext_002ee654(self->value, a1, a2, a3);
    return;
}
