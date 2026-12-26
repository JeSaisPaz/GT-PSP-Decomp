/* GT PSP EBOOT 0x00083f0c - jump thunk to 0x000837dc */
#include "c1_core.h"

extern void ext_000837dc(void *, void *, void *);

void core_thunks_00083f0c(void *object1, void *object2, void *object3)
{
    ext_000837dc(object1, object2, object3);
    return;
}
