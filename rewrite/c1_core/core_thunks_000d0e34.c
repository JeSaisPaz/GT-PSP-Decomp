/* GT PSP EBOOT 0x000d0e34 - jump thunk to 0x000d0e24 */
#include "c1_core.h"

extern u32 ext_000d0e24(void *, u32);

u32 core_thunks_000d0e34(void *object1, u32 value2)
{
    return ext_000d0e24(object1, value2);
}
