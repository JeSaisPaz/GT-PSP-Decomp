/* GT PSP EBOOT 0x001b6380 - store vtable 0x004b8990 and tail-call 0x001f9e00 */
#include "c1_core.h"

extern const u8 vtable_004b8990[];
extern u32 ext_001f9e00(GtCoreVtObject *, u32, u32, u32);

u32 core_forwarders_001b6380(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    GT_STORE_P(self->vtbl , vtable_004b8990);
    return ext_001f9e00(self, a1, a2, a3);
}
