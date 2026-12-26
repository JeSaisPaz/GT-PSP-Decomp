/* GT PSP EBOOT 0x0008f87c - member forward +0x0 */
#include "c1_core.h"

extern void ext_0008f7e0(u32, u32, u32, u32);

void core_accessors_0008f87c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    ext_0008f7e0(self->value, a1, a2, a3);
    return;
}
