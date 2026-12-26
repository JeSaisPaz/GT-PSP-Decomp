/* GT PSP EBOOT 0x001bd614 - base ctor 0x00257828 then vtable 0x004caff8 */
#include "c1_core.h"

extern const u8 vtable_004caff8[];
extern void ext_00257828(void *, u32, u32, u32);

const void * core_constructors_001bd614(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    ext_00257828(self, a1, a2, a3);
    GT_STORE_P(self->vtbl , vtable_004caff8);
    return vtable_004caff8;
}
