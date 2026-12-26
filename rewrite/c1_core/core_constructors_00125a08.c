/* GT PSP EBOOT 0x00125a08 - base ctor 0x00125dd0 then vtable 0x004c22d0 */
#include "c1_core.h"

extern const u8 vtable_004c22d0[];
extern void ext_00125dd0(void *, u32, u32, u32);

const void * core_constructors_00125a08(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    ext_00125dd0(self, a1, a2, a3);
    GT_STORE_P(self->vtbl , vtable_004c22d0);
    return vtable_004c22d0;
}
