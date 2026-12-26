/* GT PSP EBOOT 0x001bd6c8 - store vtable 0x004caff8 and tail-call 0x00257b5c */
#include "c1_core.h"

extern const u8 vtable_004caff8[];
extern void ext_00257b5c(GtCoreVtObject *, u32, u32, u32);

void core_forwarders_001bd6c8(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    GT_STORE_P(self->vtbl , vtable_004caff8);
    ext_00257b5c(self, a1, a2, a3);
    return;
}
