/* GT PSP EBOOT 0x003236b4 - jump thunk to 0x00323684. */
#include "c2_thunks.h"

void c2_thunk_003236b4(u32 p0)
{
    c2_thunk_target_00323684(p0);
    return;
}
