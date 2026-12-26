/* GT PSP EBOOT 0x0019f2b4 - jump thunk to 0x0019e74c */
#include "c1_core.h"

extern u32 ext_0019e74c(void *, void *);

u32 core_thunks_0019f2b4(void *object1, void *object2)
{
    return ext_0019e74c(object1, object2);
}
