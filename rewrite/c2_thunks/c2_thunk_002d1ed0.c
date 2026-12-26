/* GT PSP EBOOT 0x002d1ed0 - jump thunk to 0x002b5cfc. */
#include "c2_thunks.h"

void c2_thunk_002d1ed0(void)
{
    c2_thunk_target_002b5cfc();
    return;
}
