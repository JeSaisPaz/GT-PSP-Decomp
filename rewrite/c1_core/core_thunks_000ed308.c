/* GT PSP EBOOT 0x000ed308 - jump thunk to 0x000ed2e0 */
#include "c1_core.h"

extern void ext_000ed2e0(s32);

void core_thunks_000ed308(u32 value1)
{
    ext_000ed2e0(value1);
    return;
}
