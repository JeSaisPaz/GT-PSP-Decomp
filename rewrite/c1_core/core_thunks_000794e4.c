/* GT PSP EBOOT 0x000794e4 - jump thunk to 0x000793bc */
#include "c1_core.h"

extern void ext_000793bc(void *);

void core_thunks_000794e4(void *object1)
{
    ext_000793bc(object1);
    return;
}
