/* GT PSP EBOOT 0x001a292c - jump thunk to 0x001a2920 */
#include "c1_core.h"

extern u32 ext_001a2920(void);

u32 core_thunks_001a292c(void)
{
    return ext_001a2920();
}
