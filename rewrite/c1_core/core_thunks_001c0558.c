/* GT PSP EBOOT 0x001c0558 - jump thunk to 0x003559e0 */
#include "c1_core.h"

extern u32 ext_003559e0(s32);

u32 core_thunks_001c0558(u32 value1)
{
    return ext_003559e0(value1);
}
