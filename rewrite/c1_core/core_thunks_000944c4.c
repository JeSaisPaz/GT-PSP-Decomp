/* GT PSP EBOOT 0x000944c4 - jump thunk to 0x000f4cc0 */
#include "c1_core.h"

extern u32 ext_000f4cc0(void *, u32, s32);

u32 core_thunks_000944c4(void *object1, u32 value2, u32 value3)
{
    return ext_000f4cc0(object1, value2, value3);
}
