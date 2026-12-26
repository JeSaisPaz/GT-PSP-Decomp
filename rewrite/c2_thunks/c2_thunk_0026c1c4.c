/* GT PSP EBOOT 0x0026c1c4 - jump thunk to 0x0026c1b8. */
#include "c2_thunks.h"

u32 c2_thunk_0026c1c4(void)
{
    return c2_thunk_target_0026c1b8();
}
