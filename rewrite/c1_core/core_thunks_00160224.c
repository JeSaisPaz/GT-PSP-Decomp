/* GT PSP EBOOT 0x00160224 - jump thunk to 0x001601f4 */
#include "c1_core.h"

extern u32 ext_001601f4(void *, u32);

u32 core_thunks_00160224(void *object1, u32 value2)
{
    return ext_001601f4(object1, value2);
}
