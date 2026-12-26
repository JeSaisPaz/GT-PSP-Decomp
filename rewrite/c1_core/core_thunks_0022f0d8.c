/* GT PSP EBOOT 0x0022f0d8 - jump thunk to 0x0022f09c */
#include "c1_core.h"

extern u32 ext_0022f09c(void);

u32 core_thunks_0022f0d8(void)
{
    return ext_0022f09c();
}
