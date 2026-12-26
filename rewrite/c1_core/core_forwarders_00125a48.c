/* GT PSP EBOOT 0x00125a48 - store vtable 0x004c22d0 and tail-call 0x00125de0 */
#include "c1_core.h"

extern const u8 vtable_004c22d0[];
extern void ext_00125de0(GtCoreVtObject *, u32, u32, u32);

void core_forwarders_00125a48(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    GT_STORE_P(self->vtbl , vtable_004c22d0);
    ext_00125de0(self, a1, a2, a3);
    return;
}
