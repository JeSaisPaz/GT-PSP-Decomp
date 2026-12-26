/* GT PSP EBOOT 0x001c00dc - jump thunk to 0x001c00a0 */
#include "c1_core.h"

extern u32 ext_001c00a0(void);

u32 core_thunks_001c00dc(void)
{
    return ext_001c00a0();
}
