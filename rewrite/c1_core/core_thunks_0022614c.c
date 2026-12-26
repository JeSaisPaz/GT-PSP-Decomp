/* GT PSP EBOOT 0x0022614c - jump thunk to 0x00226110 */
#include "c1_core.h"

extern u32 ext_00226110(void);

u32 core_thunks_0022614c(void)
{
    return ext_00226110();
}
