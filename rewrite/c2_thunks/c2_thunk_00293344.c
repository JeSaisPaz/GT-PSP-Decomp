/* GT PSP EBOOT 0x00293344 - jump thunk to 0x00293338. */
#include "c2_thunks.h"

u32 c2_thunk_00293344(void)
{
    return c2_thunk_target_00293338();
}
