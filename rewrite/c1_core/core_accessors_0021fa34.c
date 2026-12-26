/* GT PSP EBOOT 0x0021fa34 - member forward +0x14 */
#include "c1_core.h"

extern void ext_0021f838(u32, u32, u32, u32);

void core_accessors_0021fa34(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3)
{
    ext_0021f838(self->value, a1, a2, a3);
    return;
}
