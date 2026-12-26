/* GT PSP EBOOT 0x003f5ecc - jump thunk to 0x003f5f3c. */
#include "c2_thunks.h"

u32 c2_thunk_003f5ecc(void * p0, void * p1, void * p2, void * p3, void * p4)
{
    return c2_thunk_target_003f5f3c(p0, p1, p2, p3, p4);
}
