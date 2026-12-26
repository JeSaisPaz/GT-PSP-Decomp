/* GT PSP EBOOT 0x00232d38 - jump thunk to 0x00232d2c */
#include "c1_core.h"

extern u32 ext_00232d2c(void);

u32 core_thunks_00232d38(void)
{
    return ext_00232d2c();
}
