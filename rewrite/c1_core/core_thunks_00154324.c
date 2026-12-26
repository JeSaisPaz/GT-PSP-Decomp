/* GT PSP EBOOT 0x00154324 - jump thunk to 0x001542f8 */
#include "c1_core.h"

extern void ext_001542f8(void *);

void core_thunks_00154324(void *object1)
{
    ext_001542f8(object1);
    return;
}
