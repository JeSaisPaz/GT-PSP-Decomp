/* GT PSP EBOOT 0x003304d8 - jump thunk to 0x00476a38. */
#include "c2_thunks.h"

u32 c2_thunk_003304d8(void *mutex)
{
    return c2_thunk_target_00476a38(mutex);
}
