/* GT PSP EBOOT 0x00350808 - jump thunk to 0x003507b4. */
#include "c2_thunks.h"

void c2_thunk_00350808(void * p0)
{
    c2_thunk_target_003507b4(p0);
    return;
}
