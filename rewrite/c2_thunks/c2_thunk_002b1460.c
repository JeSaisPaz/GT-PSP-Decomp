/* GT PSP EBOOT 0x002b1460 - jump thunk to 0x002b1454. */
#include "c2_thunks.h"

u32 c2_thunk_002b1460(void)
{
    return c2_thunk_target_002b1454();
}
