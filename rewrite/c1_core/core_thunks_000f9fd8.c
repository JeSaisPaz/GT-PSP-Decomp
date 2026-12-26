/* GT PSP EBOOT 0x000f9fd8 - jump thunk to 0x000f9f98 */
#include "c1_core.h"

extern void ext_000f9f98(void *);

void core_thunks_000f9fd8(void *object1)
{
    ext_000f9f98(object1);
    return;
}
