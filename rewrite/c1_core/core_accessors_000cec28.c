/* GT PSP EBOOT 0x000cec28 - member forward +0x0 */
#include "c1_core.h"

extern float ext_000d6460(u32, u32, u32, u32);

float core_accessors_000cec28(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_000d6460(self->value, a1, a2, a3);
}
