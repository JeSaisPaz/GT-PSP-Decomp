/* GT PSP EBOOT 0x001908f4 - jump thunk to 0x001fd3d0 */
#include "c1_core.h"

extern u32 ext_001fd3d0(void *, void *);

u32 core_thunks_001908f4(void *object1, void *object2)
{
    return ext_001fd3d0(object1, object2);
}
