/* GT PSP EBOOT 0x0008f6dc - member forward +0x0 */
#include "c1_core.h"

extern u32 ext_0008f62c(u32, u32, u32, u32);

u32 core_accessors_0008f6dc(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_0008f62c(self->value, a1, a2, a3);
}
