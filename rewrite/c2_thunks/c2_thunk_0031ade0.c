/* GT PSP EBOOT 0x0031ade0 - jump thunk to 0x0031ad7c. */
#include "c2_thunks.h"

void c2_thunk_0031ade0(void * p0, u32 p1)
{
    c2_thunk_target_0031ad7c(p0, p1);
    return;
}
