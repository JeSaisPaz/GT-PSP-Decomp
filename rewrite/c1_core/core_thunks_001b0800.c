/* GT PSP EBOOT 0x001b0800 - jump thunk to 0x001b07f4 */
#include "c1_core.h"

extern u32 ext_001b07f4(void);

u32 core_thunks_001b0800(void)
{
    return ext_001b07f4();
}
