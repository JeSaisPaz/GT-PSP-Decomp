/* GT PSP EBOOT 0x0023ab18 - jump thunk to 0x0023a98c */
#include "c1_core.h"

extern u32 ext_0023a98c(void);

u32 core_thunks_0023ab18(void)
{
    return ext_0023a98c();
}
