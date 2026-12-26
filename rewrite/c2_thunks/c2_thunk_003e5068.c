/* GT PSP EBOOT 0x003e5068 - jump thunk to 0x0029ea30. */
#include "c2_thunks.h"

u32 c2_thunk_003e5068(void * p0)
{
    return c2_thunk_target_0029ea30(p0);
}
