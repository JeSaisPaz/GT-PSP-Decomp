/* GT PSP EBOOT 0x0022dd30 - base ctor 0x00272acc then vtable 0x004cd5d0 */
#include "c1_core.h"

extern const u8 vtable_004cd5d0[];
extern void ext_00272acc(void *, u32, u32, u32);

const void * core_constructors_0022dd30(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    ext_00272acc(self, a1, a2, a3);
    GT_STORE_P(self->vtbl , vtable_004cd5d0);
    return vtable_004cd5d0;
}
