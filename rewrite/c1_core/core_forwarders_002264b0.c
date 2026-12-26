/* GT PSP EBOOT 0x002264b0 - store vtable 0x004b7ab0 and tail-call 0x002740b0 */
#include "c1_core.h"

extern const u8 vtable_004b7ab0[];
extern u32 ext_002740b0(GtCoreVtObject *, u32, u32, u32);

u32 core_forwarders_002264b0(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    GT_STORE_P(self->vtbl , vtable_004b7ab0);
    return ext_002740b0(self, a1, a2, a3);
}
