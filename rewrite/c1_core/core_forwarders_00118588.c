/* GT PSP EBOOT 0x00118588 - store vtable 0x004c1cc0 and tail-call 0x00121ff8 */
#include "c1_core.h"

extern const u8 vtable_004c1cc0[];
extern void ext_00121ff8(GtCoreVtObject *, u32, u32, u32);

void core_forwarders_00118588(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3)
{
    GT_STORE_P(self->vtbl , vtable_004c1cc0);
    ext_00121ff8(self, a1, a2, a3);
    return;
}
