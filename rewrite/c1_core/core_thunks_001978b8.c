/* GT PSP EBOOT 0x001978b8 - jump thunk to 0x001978ac */
#include "c1_core.h"

extern u32 ext_001978ac(void);

u32 core_thunks_001978b8(void)
{
    return ext_001978ac();
}
