/* GT PSP EBOOT 0x00344804 - jump thunk to 0x003447b8. */
#include "c2_thunks.h"

void c2_thunk_00344804(void * p0)
{
    c2_thunk_target_003447b8(p0);
    return;
}
