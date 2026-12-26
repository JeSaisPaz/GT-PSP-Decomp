/* GT PSP EBOOT 0x000fc0c4 - jump thunk to 0x0010a41c */
#include "c1_core.h"

extern u32 ext_0010a41c(void *, void *, void *);

u32 core_thunks_000fc0c4(void *object1, void *object2, void *object3)
{
    return ext_0010a41c(object1, object2, object3);
}
