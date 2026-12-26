/* GT PSP EBOOT 0x0026e63c - jump thunk to 0x0025940c. */
#include "c2_thunks.h"

u32 c2_thunk_0026e63c(void * p0, void * p1)
{
    return c2_thunk_target_0025940c(p0, p1);
}
