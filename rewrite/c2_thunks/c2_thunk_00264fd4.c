/* GT PSP EBOOT 0x00264fd4 - jump thunk to 0x0026c27c. */
#include "c2_thunks.h"

u32 c2_thunk_00264fd4(void * p0, void * p1)
{
    return c2_thunk_target_0026c27c(p0, p1);
}
