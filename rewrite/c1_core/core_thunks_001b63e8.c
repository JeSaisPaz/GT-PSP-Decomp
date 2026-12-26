/* GT PSP EBOOT 0x001b63e8 - jump thunk to 0x001b63dc */
#include "c1_core.h"

extern u32 ext_001b63dc(void);

u32 core_thunks_001b63e8(void)
{
    return ext_001b63dc();
}
