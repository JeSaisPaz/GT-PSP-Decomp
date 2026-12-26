/* GT PSP EBOOT 0x00165180 - jump thunk to 0x001b6c34 */
#include "c1_core.h"

extern u32 ext_001b6c34(void *, void *);

u32 core_thunks_00165180(void *object1, void *object2)
{
    return ext_001b6c34(object1, object2);
}
