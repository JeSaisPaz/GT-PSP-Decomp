/* GT PSP EBOOT 0x00034da0 - jump thunk to 0x00034d64 */
#include "c1_core.h"

extern u32 ext_00034d64(void);

u32 core_thunks_00034da0(void)
{
    return ext_00034d64();
}
