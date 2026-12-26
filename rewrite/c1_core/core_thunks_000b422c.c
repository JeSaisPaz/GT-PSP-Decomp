/* GT PSP EBOOT 0x000b422c - jump thunk to 0x000b3f74 */
#include "c1_core.h"

extern void ext_000b3f74(void *, void *, u32);

void core_thunks_000b422c(void *object1, void *object2, u32 value3)
{
    ext_000b3f74(object1, object2, value3);
    return;
}
