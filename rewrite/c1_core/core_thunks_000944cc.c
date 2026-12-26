/* GT PSP EBOOT 0x000944cc - jump thunk to 0x000f4d0c */
#include "c1_core.h"

extern u32 ext_000f4d0c(void *, u32, s32);

u32 core_thunks_000944cc(void *object1, u32 value2, u32 value3)
{
    return ext_000f4d0c(object1, value2, value3);
}
