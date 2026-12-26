/* GT PSP EBOOT 0x001b9660 - jump thunk to 0x001b9608 */
#include "c1_core.h"

extern u32 ext_001b9608(void *);

u32 core_thunks_001b9660(void *object1)
{
    return ext_001b9608(object1);
}
