/* GT PSP EBOOT 0x000b35d0 - jump thunk to 0x000b33d0 */
#include "c1_core.h"

extern void ext_000b33d0(void *, void *);

void core_thunks_000b35d0(void *object1, void *object2)
{
    ext_000b33d0(object1, object2);
    return;
}
