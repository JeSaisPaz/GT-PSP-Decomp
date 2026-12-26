/* GT PSP EBOOT 0x001727b8 - jump thunk to 0x001727ac */
#include "c1_core.h"

extern u32 ext_001727ac(void);

u32 core_thunks_001727b8(void)
{
    return ext_001727ac();
}
