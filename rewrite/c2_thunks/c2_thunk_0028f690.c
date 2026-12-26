/* GT PSP EBOOT 0x0028f690 - jump thunk to 0x0028f654. */
#include "c2_thunks.h"

u32 c2_thunk_0028f690(void)
{
    return c2_thunk_target_0028f654();
}
