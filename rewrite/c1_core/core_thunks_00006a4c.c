/* GT PSP EBOOT 0x00006a4c - jump thunk to 0x00006a10 */
#include "c1_core.h"

extern u32 ext_00006a10(void);

u32 core_thunks_00006a4c(void)
{
    return ext_00006a10();
}
