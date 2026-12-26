/* GT PSP EBOOT 0x00372a84 - jump thunk to 0x00372940. */
#include "c2_thunks.h"

u32 c2_thunk_00372a84(void * p0)
{
    return c2_thunk_target_00372940(p0);
}
