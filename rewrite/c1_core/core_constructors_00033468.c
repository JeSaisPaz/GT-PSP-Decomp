/* GT PSP EBOOT 0x00033468 - base ctor 0x00272acc then vtable 0x004b9bc8 */
#include "c1_core.h"

extern const u8 vtable_004b9bc8[];
extern void ext_00272acc(void *, u32, u32, u32);

const void * core_constructors_00033468(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    ext_00272acc(self, a1, a2, a3);
    GT_STORE_P(self->vtbl , vtable_004b9bc8);
    return vtable_004b9bc8;
}
