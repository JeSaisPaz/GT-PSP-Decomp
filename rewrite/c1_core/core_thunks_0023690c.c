/* GT PSP EBOOT 0x0023690c - jump thunk to 0x00272ab4 */
#include "c1_core.h"

extern u32 ext_00272ab4(void *, void *);

u32 core_thunks_0023690c(void *object1, void *object2)
{
    return ext_00272ab4(object1, object2);
}
