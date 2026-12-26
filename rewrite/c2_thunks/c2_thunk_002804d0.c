/* GT PSP EBOOT 0x002804d0 - jump thunk to 0x002804c4. */
#include "c2_thunks.h"

u32 c2_thunk_002804d0(void)
{
    return c2_thunk_target_002804c4();
}
