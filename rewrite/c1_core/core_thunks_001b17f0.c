/* GT PSP EBOOT 0x001b17f0 - jump thunk to 0x001b17e4 */
#include "c1_core.h"

extern u32 ext_001b17e4(void);

u32 core_thunks_001b17f0(void)
{
    return ext_001b17e4();
}
