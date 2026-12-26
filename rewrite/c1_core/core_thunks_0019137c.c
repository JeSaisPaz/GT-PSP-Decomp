/* GT PSP EBOOT 0x0019137c - jump thunk to 0x001908f4 */
#include "c1_core.h"

extern u32 ext_001908f4(void *, void *);

u32 core_thunks_0019137c(void *object1, void *object2)
{
    return ext_001908f4(object1, object2);
}
