/* GT PSP EBOOT 0x0019824c - jump thunk to 0x00198210 */
#include "c1_core.h"

extern u32 ext_00198210(void);

u32 core_thunks_0019824c(void)
{
    return ext_00198210();
}
