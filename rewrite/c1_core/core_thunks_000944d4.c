/* GT PSP EBOOT 0x000944d4 - jump thunk to 0x000f4d58 */
#include "c1_core.h"

extern u32 ext_000f4d58(void *, u32);

u32 core_thunks_000944d4(void *object1, u32 value2)
{
    return ext_000f4d58(object1, value2);
}
