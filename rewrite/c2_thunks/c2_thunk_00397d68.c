/* GT PSP EBOOT 0x00397d68 - jump thunk to 0x00397cb8. */
#include "c2_thunks.h"

u32 c2_thunk_00397d68(void)
{
    return c2_thunk_target_00397cb8();
}
