/* GT PSP EBOOT 0x000a2ab4 - member forward +0x0 */
#include "c1_core.h"

extern u32 ext_000a293c(u32, u32, u32, u32);

u32 core_accessors_000a2ab4(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_000a293c(self->value, a1, a2, a3);
}
