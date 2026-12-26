/* GT PSP EBOOT 0x00076c3c - member forward +0x4 */
#include "c1_core.h"

extern void ext_00076b44(float, u32, u32);

void core_accessors_00076c3c(float fvalue, GtCoreU32_4 *self, u32 a1)
{
    ext_00076b44(fvalue, self->value, a1);
    return;
}
