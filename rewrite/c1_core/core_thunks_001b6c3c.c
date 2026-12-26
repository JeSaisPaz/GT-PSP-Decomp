/* GT PSP EBOOT 0x001b6c3c - jump thunk to 0x002780d8 */
#include "c1_core.h"

extern u32 ext_002780d8(void *, void *);

u32 core_thunks_001b6c3c(void *object1, void *object2)
{
    return ext_002780d8(object1, object2);
}
