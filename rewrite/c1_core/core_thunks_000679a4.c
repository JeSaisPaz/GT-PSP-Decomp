/* GT PSP EBOOT 0x000679a4 - jump thunk to 0x00067920 */
#include "c1_core.h"

extern u32 ext_00067920(void *, s32, s32);

u32 core_thunks_000679a4(void *object1, u32 value2, u32 value3)
{
    return ext_00067920(object1, value2, value3);
}
