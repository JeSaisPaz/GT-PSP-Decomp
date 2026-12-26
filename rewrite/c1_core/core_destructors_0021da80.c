/* GT PSP EBOOT 0x0021da80 - reset vtable 0x004cc808, ctor body 0x0021d59c at +0x0, tail 0x002740b0 */
#include "c1_core.h"

extern const u8 vtable_004cc808[];
extern void ext_0021d59c(void *);
extern u32 ext_002740b0(void *);

u32 core_destructors_0021da80(GtCoreVtObject *self)
{
    GT_STORE_P(self->vtbl , vtable_004cc808);
    ext_0021d59c(self);
    return ext_002740b0(self);
}
