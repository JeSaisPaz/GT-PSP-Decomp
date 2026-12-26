/* GT PSP EBOOT 0x00239150 - reset vtable 0x004cda10, ctor body 0x00324be0 at +0x14, tail 0x002740b0 */
#include "c1_core.h"

extern const u8 vtable_004cda10[];
extern void ext_00324be0(void *);
extern u32 ext_002740b0(void *);

u32 core_destructors_00239150(GtCoreVtObject *self)
{
    GT_STORE_P(self->vtbl , vtable_004cda10);
    ext_00324be0((void *)((u8 *)self + 0x14));
    return ext_002740b0(self);
}
