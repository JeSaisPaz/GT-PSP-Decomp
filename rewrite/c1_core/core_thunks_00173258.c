/* GT PSP EBOOT 0x00173258 - jump thunk to 0x0017321c */
#include "c1_core.h"

extern u32 ext_0017321c(void);

u32 core_thunks_00173258(void)
{
    return ext_0017321c();
}
