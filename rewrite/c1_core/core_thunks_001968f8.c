/* GT PSP EBOOT 0x001968f8 - jump thunk to 0x001968ec */
#include "c1_core.h"

extern u32 ext_001968ec(void);

u32 core_thunks_001968f8(void)
{
    return ext_001968ec();
}
