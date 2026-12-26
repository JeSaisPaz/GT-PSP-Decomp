/* GT PSP EBOOT 0x001b6c2c - jump thunk to 0x002780e8 */
#include "c1_core.h"

extern u32 ext_002780e8(void *, void *);

u32 core_thunks_001b6c2c(void *object1, void *object2)
{
    return ext_002780e8(object1, object2);
}
