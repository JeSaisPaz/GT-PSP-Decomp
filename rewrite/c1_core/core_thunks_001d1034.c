/* GT PSP EBOOT 0x001d1034 - jump thunk to 0x001d0ff8 */
#include "c1_core.h"

extern u32 ext_001d0ff8(void);

u32 core_thunks_001d1034(void)
{
    return ext_001d0ff8();
}
