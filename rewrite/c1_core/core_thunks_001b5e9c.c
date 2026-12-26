/* GT PSP EBOOT 0x001b5e9c - jump thunk to 0x001b5e60 */
#include "c1_core.h"

extern u32 ext_001b5e60(void);

u32 core_thunks_001b5e9c(void)
{
    return ext_001b5e60();
}
