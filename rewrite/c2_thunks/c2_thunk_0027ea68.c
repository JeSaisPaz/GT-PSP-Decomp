/* GT PSP EBOOT 0x0027ea68 - jump thunk to 0x0027ea5c. */
#include "c2_thunks.h"

u32 c2_thunk_0027ea68(void)
{
    return c2_thunk_target_0027ea5c();
}
