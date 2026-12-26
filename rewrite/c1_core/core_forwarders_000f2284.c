/* GT PSP EBOOT 0x000f2284 - store vtable 0x004bfe50 and tail-call 0x000f20dc */
#include "c1_core.h"

extern const u8 vtable_004bfe50[];
extern void ext_000f20dc(GtCoreVtObject *, u32, u32, u32);

void core_forwarders_000f2284(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    GT_STORE_P(self->vtbl , vtable_004bfe50);
    ext_000f20dc(self, a1, a2, a3);
    return;
}
