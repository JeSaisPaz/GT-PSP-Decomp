/* GT PSP EBOOT 0x001b6130 - jump thunk to 0x001f9ab0 */
#include "c1_core.h"

extern u32 ext_001f9ab0(void *, void *);

u32 core_thunks_001b6130(void *object1, void *object2)
{
    return ext_001f9ab0(object1, object2);
}
