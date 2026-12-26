/* GT PSP EBOOT 0x00050670 - jump thunk to 0x00050634 */
#include "c1_core.h"

extern u32 ext_00050634(void);

u32 core_thunks_00050670(void)
{
    return ext_00050634();
}
