/* GT PSP EBOOT 0x00233d18 - jump thunk to 0x00233d0c */
#include "c1_core.h"

extern u32 ext_00233d0c(void);

u32 core_thunks_00233d18(void)
{
    return ext_00233d0c();
}
