/* GT PSP EBOOT 0x001258c0 - jump thunk to 0x001258a8 */
#include "c1_core.h"

extern void ext_001258a8(void *);

void core_thunks_001258c0(void *object1)
{
    ext_001258a8(object1);
    return;
}
