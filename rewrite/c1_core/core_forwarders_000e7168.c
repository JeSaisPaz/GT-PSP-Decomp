/* GT PSP EBOOT 0x000e7168 - store vtable 0x004bf8b8 and tail-call 0x000e912c */
#include "c1_core.h"

extern const u8 vtable_004bf8b8[];
extern u32 ext_000e912c(GtCoreVtObject *, u32, u32, u32);

u32 core_forwarders_000e7168(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    GT_STORE_P(self->vtbl , vtable_004bf8b8);
    return ext_000e912c(self, a1, a2, a3);
}
