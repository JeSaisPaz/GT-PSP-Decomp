/* GT PSP EBOOT 0x00076cb0 - member forward +0x4 */
#include "c1_core.h"

extern void ext_00076a74(u32, u32, u32, u32);

void core_accessors_00076cb0(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3)
{
    ext_00076a74(self->value, a1, a2, a3);
    return;
}
