/* GT PSP EBOOT 0x003282d8 - jump thunk to 0x00330db0. */
#include "c2_thunks.h"

void c2_thunk_003282d8(void)
{
    c2_thunk_target_00330db0();
    return;
}
