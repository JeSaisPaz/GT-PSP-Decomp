/* GT PSP EBOOT 0x00067d48 - member forward +0x4 */
#include "c1_core.h"

extern void ext_0031bbec(u32, u32, u32, u32);

void core_accessors_00067d48(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3)
{
    ext_0031bbec(self->value, a1, a2, a3);
    return;
}
