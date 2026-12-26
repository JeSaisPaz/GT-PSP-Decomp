/* GT PSP EBOOT 0x00221054 - member forward +0x14 */
#include "c1_core.h"

extern void ext_00220e54(u32, u32, u32, u32);

void core_accessors_00221054(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3)
{
    ext_00220e54(self->value, a1, a2, a3);
    return;
}
