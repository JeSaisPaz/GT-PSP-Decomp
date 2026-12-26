/* GT PSP EBOOT 0x000fa388 - member forward +0x0 */
#include "c1_core.h"

extern u32 ext_000f6ed4(u32, u32, u32, u32);

u32 core_accessors_000fa388(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_000f6ed4(self->value, a1, a2, a3);
}
