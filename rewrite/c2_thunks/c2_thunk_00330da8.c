/* GT PSP EBOOT 0x00330da8 - jump thunk to 0x00330d24. */
#include "c2_thunks.h"

void c2_thunk_00330da8(void * p0)
{
    c2_thunk_target_00330d24(p0);
    return;
}
