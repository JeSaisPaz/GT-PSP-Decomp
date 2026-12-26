/* GT PSP EBOOT 0x00147f50 - jump thunk to 0x00147efc */
#include "c1_core.h"

extern void ext_00147efc(void *);

void core_thunks_00147f50(void *object1)
{
    ext_00147efc(object1);
    return;
}
