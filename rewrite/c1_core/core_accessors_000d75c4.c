/* GT PSP EBOOT 0x000d75c4 - member forward +0x14 */
#include "c1_core.h"

extern u32 ext_000fa518(u32, u32, u32, u32);

u32 core_accessors_000d75c4(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_000fa518(self->value, a1, a2, a3);
}
