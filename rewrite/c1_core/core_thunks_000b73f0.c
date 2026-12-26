/* GT PSP EBOOT 0x000b73f0 - jump thunk to 0x000b7178 */
#include "c1_core.h"

extern void ext_000b7178(void *, void *, void *, void *, void *, s32);

void core_thunks_000b73f0(void *object1, void *object2, void *object3, void *object4, void *object5, u32 value6)
{
    ext_000b7178(object1, object2, object3, object4, object5, value6);
    return;
}
