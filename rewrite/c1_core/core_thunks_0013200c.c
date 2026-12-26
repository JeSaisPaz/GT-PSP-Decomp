/* GT PSP EBOOT 0x0013200c - jump thunk to 0x0012e2cc */
#include "c1_core.h"

extern u32 ext_0012e2cc(void *);

u32 core_thunks_0013200c(void *object1)
{
    return ext_0012e2cc(object1);
}
