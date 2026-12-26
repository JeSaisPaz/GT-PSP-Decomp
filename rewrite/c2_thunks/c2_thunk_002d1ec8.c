/* GT PSP EBOOT 0x002d1ec8 - jump thunk to 0x002b5cb0. */
#include "c2_thunks.h"

void c2_thunk_002d1ec8(void)
{
    c2_thunk_target_002b5cb0();
    return;
}
