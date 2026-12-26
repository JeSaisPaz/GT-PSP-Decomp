/* GT PSP EBOOT 0x001021d0 - member forward +0x48 */
#include "c1_core.h"

extern void ext_00102160(u32, u32, u32, u32);

void core_accessors_001021d0(GtCoreU32_48 *self, u32 a1, u32 a2, u32 a3)
{
    ext_00102160(self->value, a1, a2, a3);
    return;
}
