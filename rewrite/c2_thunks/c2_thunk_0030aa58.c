/* GT PSP EBOOT 0x0030aa58 - jump thunk to 0x0030c29c. */
#include "c2_thunks.h"

void c2_thunk_0030aa58(u32 p0)
{
    c2_thunk_target_0030c29c(p0);
    return;
}
