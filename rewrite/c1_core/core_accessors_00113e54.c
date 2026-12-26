/* GT PSP EBOOT 0x00113e54 - member forward +0x8 */
#include "c1_core.h"

extern u32 ext_001232f4(u32, u32, u32, u32);

u32 core_accessors_00113e54(GtCoreU32_8 *self, u32 a1, u32 a2, u32 a3)
{
    return ext_001232f4(self->value, a1, a2, a3);
}
