/* GT PSP EBOOT 0x002afd54 - jump thunk to 0x002afd48. */
#include "c2_thunks.h"

u32 c2_thunk_002afd54(void)
{
    return c2_thunk_target_002afd48();
}
