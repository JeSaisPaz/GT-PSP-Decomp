/* GT PSP EBOOT 0x00313f28 - jump thunk to 0x00448b24. */
#include "c2_thunks.h"

void c2_thunk_00313f28(void)
{
    c2_thunk_target_00448b24();
    return;
}
