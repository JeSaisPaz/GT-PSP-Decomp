/* GT PSP EBOOT 0x001bf62c - jump thunk to 0x001bf5f0 */
#include "c1_core.h"

extern u32 ext_001bf5f0(void);

u32 core_thunks_001bf62c(void)
{
    return ext_001bf5f0();
}
