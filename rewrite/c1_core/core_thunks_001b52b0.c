/* GT PSP EBOOT 0x001b52b0 - jump thunk to 0x001b52a4 */
#include "c1_core.h"

extern u32 ext_001b52a4(void);

u32 core_thunks_001b52b0(void)
{
    return ext_001b52a4();
}
