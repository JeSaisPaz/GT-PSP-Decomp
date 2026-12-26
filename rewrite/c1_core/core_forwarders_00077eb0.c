/* GT PSP EBOOT 0x00077eb0 - store vtable 0x004bbe58 and tail-call 0x002ee0e8 */
#include "c1_core.h"

extern const u8 vtable_004bbe58[];
extern u32 ext_002ee0e8(GtCoreVtObject *, u32, u32, u32);

u32 core_forwarders_00077eb0(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    GT_STORE_P(self->vtbl , vtable_004bbe58);
    return ext_002ee0e8(self, a1, a2, a3);
}
