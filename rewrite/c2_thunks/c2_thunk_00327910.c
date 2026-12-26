/* GT PSP EBOOT 0x00327910 - jump thunk to 0x00324dc4. */
#include "c2_thunks.h"

u32 c2_thunk_00327910(void *mutex)
{
    return c2_thunk_target_00324dc4(mutex);
}
