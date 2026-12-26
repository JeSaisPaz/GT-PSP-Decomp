/* GT PSP EBOOT 0x0026d9b8 - jump thunk to 0x0026d9ac. */
#include "c2_thunks.h"

u32 c2_thunk_0026d9b8(void)
{
    return c2_thunk_target_0026d9ac();
}
