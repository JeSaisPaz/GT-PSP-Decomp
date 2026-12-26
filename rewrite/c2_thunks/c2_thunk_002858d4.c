/* GT PSP EBOOT 0x002858d4 - jump thunk to 0x002858c8. */
#include "c2_thunks.h"

u32 c2_thunk_002858d4(void)
{
    return c2_thunk_target_002858c8();
}
