/* GT PSP EBOOT 0x001a48f4 - jump thunk to 0x001a48b8 */
#include "c1_core.h"

extern u32 ext_001a48b8(void);

u32 core_thunks_001a48f4(void)
{
    return ext_001a48b8();
}
