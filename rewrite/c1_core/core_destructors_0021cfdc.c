/* GT PSP EBOOT 0x0021cfdc - reset vtable 0x004cc918, ctor body 0x0021c858 at +0x0, tail 0x002740b0 */
#include "c1_core.h"

extern const u8 vtable_004cc918[];
extern void ext_0021c858(void *);
extern u32 ext_002740b0(void *);

u32 core_destructors_0021cfdc(GtCoreVtObject *self)
{
    GT_STORE_P(self->vtbl , vtable_004cc918);
    ext_0021c858(self);
    return ext_002740b0(self);
}
