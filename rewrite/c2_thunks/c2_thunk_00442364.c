/* GT PSP EBOOT 0x00442364 - jump thunk to 0x00442324. */
#include "c2_thunks.h"

float c2_thunk_00442364(void * p0, void * p1)
{
    return c2_thunk_target_00442324(p0, p1);
}
