/* GT PSP EBOOT 0x0012bc8c - reset vtable 0x004c2798, ctor body 0x0012bbe0 at +0x0, tail 0x00360654 */
#include "c1_core.h"

extern const u8 vtable_004c2798[];
extern void ext_0012bbe0(void *);
extern void ext_00360654(void *);

void core_destructors_0012bc8c(GtCoreVtObject *self)
{
    GT_STORE_P(self->vtbl , vtable_004c2798);
    ext_0012bbe0(self);
    ext_00360654(self);
    return;
}
