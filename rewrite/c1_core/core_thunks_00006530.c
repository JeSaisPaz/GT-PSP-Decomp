/* GT PSP EBOOT 0x00006530 - jump thunk to 0x000064f4 */
#include "c1_core.h"

extern u32 ext_000064f4(void);

u32 core_thunks_00006530(void)
{
    return ext_000064f4();
}
