/* GT PSP EBOOT 0x00042e48 - jump thunk to 0x00042e0c */
#include "c1_core.h"

extern u32 ext_00042e0c(void);

u32 core_thunks_00042e48(void)
{
    return ext_00042e0c();
}
