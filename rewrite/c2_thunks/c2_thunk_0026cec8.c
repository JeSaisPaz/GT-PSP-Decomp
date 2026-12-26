/* GT PSP EBOOT 0x0026cec8 - jump thunk to 0x00272ab4. */
#include "c2_thunks.h"

u32 c2_thunk_0026cec8(void * p0, void * p1)
{
    return c2_thunk_target_00272ab4(p0, p1);
}
