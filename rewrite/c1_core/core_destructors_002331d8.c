/* GT PSP EBOOT 0x002331d8 - reset vtable 0x004cdc30, ctor body 0x00344804 at +0x14, tail 0x002740b0 */
#include "c1_core.h"

extern const u8 vtable_004cdc30[];
extern void ext_00344804(void *);
extern u32 ext_002740b0(void *);

u32 core_destructors_002331d8(GtCoreVtObject *self)
{
    GT_STORE_P(self->vtbl , vtable_004cdc30);
    ext_00344804((void *)((u8 *)self + 0x14));
    return ext_002740b0(self);
}
