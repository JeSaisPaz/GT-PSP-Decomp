/* GT PSP EBOOT 0x000672e0 - member forward +0x4 */
#include "c1_core.h"

extern u32 ext_0031bdb0(u32, u32, u32, u32);

u32 core_accessors_000672e0(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_0031bdb0(self->value, a1, a2, a3);
}
