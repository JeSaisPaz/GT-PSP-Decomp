/* GT PSP EBOOT 0x0008c52c - jump thunk to 0x0008c4a8 */
#include "c1_core.h"

extern u32 ext_0008c4a8(void *);

u32 core_thunks_0008c52c(void *object1)
{
    return ext_0008c4a8(object1);
}
