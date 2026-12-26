/* GT PSP EBOOT 0x002cb12c - jump thunk to 0x00354ee4. */
#include "c2_thunks.h"

void c2_thunk_002cb12c(void)
{
    c2_thunk_target_00354ee4();
    return;
}
