/* GT PSP EBOOT 0x002b1e5c - jump thunk to 0x002b1e50. */
#include "c2_thunks.h"

u32 c2_thunk_002b1e5c(void)
{
    return c2_thunk_target_002b1e50();
}
