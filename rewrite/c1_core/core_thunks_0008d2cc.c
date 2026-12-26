/* GT PSP EBOOT 0x0008d2cc - jump thunk to 0x0008c52c */
#include "c1_core.h"

extern u32 ext_0008c52c(void *);

u32 core_thunks_0008d2cc(void *object1)
{
    return ext_0008c52c(object1);
}
