/* GT PSP EBOOT 0x002aeab0 - jump thunk to 0x002aeaa4. */
#include "c2_thunks.h"

u32 c2_thunk_002aeab0(void)
{
    return c2_thunk_target_002aeaa4();
}
