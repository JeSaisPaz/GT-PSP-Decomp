/* GT PSP EBOOT 0x001a531c - member forward +0x14 */
#include "c1_core.h"

extern void ext_0017476c(u32, u32, u32, u32);

void core_accessors_001a531c(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3)
{
    ext_0017476c(self->value, a1, a2, a3);
    return;
}
