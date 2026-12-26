/* GT PSP EBOOT 0x0019900c - jump thunk to 0x00199000 */
#include "c1_core.h"

extern u32 ext_00199000(void);

u32 core_thunks_0019900c(void)
{
    return ext_00199000();
}
