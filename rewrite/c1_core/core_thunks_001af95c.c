/* GT PSP EBOOT 0x001af95c - jump thunk to 0x001fd3d0 */
#include "c1_core.h"

extern u32 ext_001fd3d0(void *, void *);

u32 core_thunks_001af95c(void *object1, void *object2)
{
    return ext_001fd3d0(object1, object2);
}
