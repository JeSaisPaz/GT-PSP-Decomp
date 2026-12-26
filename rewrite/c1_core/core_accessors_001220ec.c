/* GT PSP EBOOT 0x001220ec - member forward +0x1e0 */
#include "c1_core.h"

extern void *ext_001233d8(u32, u32, u32, u32);

void *core_accessors_001220ec(GtCoreU32_1e0 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_001233d8(self->value, a1, a2, a3);
}
