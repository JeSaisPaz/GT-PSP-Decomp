/* GT PSP EBOOT 0x00283690 - jump thunk to 0x00283684. */
#include "c2_thunks.h"

u32 c2_thunk_00283690(void)
{
    return c2_thunk_target_00283684();
}
