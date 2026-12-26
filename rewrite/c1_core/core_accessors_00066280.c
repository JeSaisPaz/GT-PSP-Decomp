/* GT PSP EBOOT 0x00066280 - member forward +0x4 */
#include "c1_core.h"

extern u32 ext_0006613c(u32, u32, u32, u32);

u32 core_accessors_00066280(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_0006613c(self->value, a1, a2, a3);
}
