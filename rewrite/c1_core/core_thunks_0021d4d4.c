/* GT PSP EBOOT 0x0021d4d4 - jump thunk to 0x0021d4c8 */
#include "c1_core.h"

extern u32 ext_0021d4c8(void);

u32 core_thunks_0021d4d4(void)
{
    return ext_0021d4c8();
}
