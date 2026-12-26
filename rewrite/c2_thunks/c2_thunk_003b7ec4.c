/* GT PSP EBOOT 0x003b7ec4 - jump thunk to 0x003b7e94. */
#include "c2_thunks.h"

float c2_thunk_003b7ec4(void * p0, void * p1)
{
    return c2_thunk_target_003b7e94(p0, p1);
}
