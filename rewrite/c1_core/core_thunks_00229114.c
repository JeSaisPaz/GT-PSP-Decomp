/* GT PSP EBOOT 0x00229114 - jump thunk to 0x00229108 */
#include "c1_core.h"

extern u32 ext_00229108(void);

u32 core_thunks_00229114(void)
{
    return ext_00229108();
}
