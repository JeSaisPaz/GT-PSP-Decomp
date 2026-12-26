/* GT PSP EBOOT 0x0021e38c - reset vtable 0x004ba7f8, ctor body 0x002b46a8 at +0x14, tail 0x002740b0 */
#include "c1_core.h"

extern const u8 vtable_004ba7f8[];
extern void ext_002b46a8(void *);
extern u32 ext_002740b0(void *);

u32 core_destructors_0021e38c(GtCoreVtObject *self)
{
    GT_STORE_P(self->vtbl , vtable_004ba7f8);
    ext_002b46a8((void *)((u8 *)self + 0x14));
    return ext_002740b0(self);
}
