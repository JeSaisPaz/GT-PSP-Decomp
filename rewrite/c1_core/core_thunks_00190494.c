/* GT PSP EBOOT 0x00190494 - jump thunk to 0x00190488 */
#include "c1_core.h"

extern u32 ext_00190488(void);

u32 core_thunks_00190494(void)
{
    return ext_00190488();
}
