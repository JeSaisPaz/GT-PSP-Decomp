/* GT PSP EBOOT 0x001b0fd0 - jump thunk to 0x001b0fc4 */
#include "c1_core.h"

extern u32 ext_001b0fc4(void);

u32 core_thunks_001b0fd0(void)
{
    return ext_001b0fc4();
}
