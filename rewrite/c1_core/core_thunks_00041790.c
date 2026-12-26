/* GT PSP EBOOT 0x00041790 - jump thunk to 0x00041754 */
#include "c1_core.h"

extern u32 ext_00041754(void);

u32 core_thunks_00041790(void)
{
    return ext_00041754();
}
