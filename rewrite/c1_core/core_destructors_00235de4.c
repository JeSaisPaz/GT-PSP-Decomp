/* GT PSP EBOOT 0x00235de4 - reset vtable 0x004c8730, ctor body 0x004174a0 at +0x14, tail 0x002740b0 */
#include "c1_core.h"

extern const u8 vtable_004c8730[];
extern void ext_004174a0(void *);
extern u32 ext_002740b0(void *);

u32 core_destructors_00235de4(GtCoreVtObject *self)
{
    GT_STORE_P(self->vtbl , vtable_004c8730);
    ext_004174a0((void *)((u8 *)self + 0x14));
    return ext_002740b0(self);
}
