/* GT PSP EBOOT 0x001bd6f4 - jump thunk to 0x001bd6e8 */
#include "c1_core.h"

extern u32 ext_001bd6e8(void);

u32 core_thunks_001bd6f4(void)
{
    return ext_001bd6e8();
}
