/* GT PSP EBOOT 0x0019eb5c - jump thunk to 0x0019eb50 */
#include "c1_core.h"

extern u32 ext_0019eb50(void);

u32 core_thunks_0019eb5c(void)
{
    return ext_0019eb50();
}
