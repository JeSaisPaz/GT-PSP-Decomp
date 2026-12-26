/* GT PSP EBOOT 0x00020668 - jump thunk to 0x0002062c */
#include "c1_core.h"

extern u32 ext_0002062c(void);

u32 core_thunks_00020668(void)
{
    return ext_0002062c();
}
