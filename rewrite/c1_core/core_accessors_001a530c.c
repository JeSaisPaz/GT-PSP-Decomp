/* GT PSP EBOOT 0x001a530c - member forward +0x14 */
#include "c1_core.h"

extern u32 ext_00177b18(u32, u32, u32, u32);

u32 core_accessors_001a530c(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_00177b18(self->value, a1, a2, a3);
}
