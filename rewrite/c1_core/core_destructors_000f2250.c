/* GT PSP EBOOT 0x000f2250 - reset vtable 0x004bfe50, ctor body 0x000f20dc at +0x0, tail 0x00360654 */
#include "c1_core.h"

extern const u8 vtable_004bfe50[];
extern void ext_000f20dc(void *);
extern void ext_00360654(void *);

void core_destructors_000f2250(GtCoreVtObject *self)
{
    GT_STORE_P(self->vtbl , vtable_004bfe50);
    ext_000f20dc(self);
    ext_00360654(self);
    return;
}
