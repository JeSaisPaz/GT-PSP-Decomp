/* GT PSP EBOOT 0x002cc820 - jump thunk to 0x0032ace0. */
#include "c2_thunks.h"

void c2_thunk_002cc820(void)
{
    c2_thunk_target_0032ace0();
    return;
}
