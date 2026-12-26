/* GT PSP EBOOT 0x00324dc4 - jump thunk to 0x003304d8. */
#include "c2_thunks.h"

u32 c2_thunk_00324dc4(void *mutex)
{
    return c2_thunk_target_003304d8(mutex);
}
