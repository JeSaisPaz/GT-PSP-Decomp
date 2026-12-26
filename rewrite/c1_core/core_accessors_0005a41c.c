/* GT PSP EBOOT 0x0005a41c - member forward +0x0 */
#include "c1_core.h"

extern u32 ext_00059dd8(u32, u32, u32, u32);

u32 core_accessors_0005a41c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_00059dd8(self->value, a1, a2, a3);
}
