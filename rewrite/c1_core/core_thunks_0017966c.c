/* GT PSP EBOOT 0x0017966c - jump thunk to 0x003ea9bc */
#include "c1_core.h"

extern u32 ext_003ea9bc(void);

u32 core_thunks_0017966c(void)
{
    return ext_003ea9bc();
}
