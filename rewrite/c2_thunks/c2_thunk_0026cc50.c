/* GT PSP EBOOT 0x0026cc50 - jump thunk to 0x0026cc44. */
#include "c2_thunks.h"

u32 c2_thunk_0026cc50(void)
{
    return c2_thunk_target_0026cc44();
}
