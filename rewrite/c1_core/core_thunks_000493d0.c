/* GT PSP EBOOT 0x000493d0 - jump thunk to 0x00049394 */
#include "c1_core.h"

extern u32 ext_00049394(void);

u32 core_thunks_000493d0(void)
{
    return ext_00049394();
}
