/* GT PSP EBOOT 0x00165188 - jump thunk to 0x001b6c44 */
#include "c1_core.h"

extern u32 ext_001b6c44(void *, void *);

u32 core_thunks_00165188(void *object1, void *object2)
{
    return ext_001b6c44(object1, object2);
}
