/* GT PSP EBOOT 0x00161854 - jump thunk to 0x001b6130 */
#include "c1_core.h"

extern u32 ext_001b6130(void *, void *);

u32 core_thunks_00161854(void *object1, void *object2)
{
    return ext_001b6130(object1, object2);
}
