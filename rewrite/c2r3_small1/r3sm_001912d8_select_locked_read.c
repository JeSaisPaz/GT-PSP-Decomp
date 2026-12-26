/* GT PSP EBOOT 0x001912d8 - choose the +0x118 or +0x11c locked word reader from the +0x120 handle. */
#include "c2r3_small1.h"

u32 r3sm_001912d8_select_locked_read(R3BranchFieldObj *obj)
{
    if (obj->handle_120 == 0)
        return r3_small_locked_00190810(obj);
    return r3_small_locked_001908a8(obj);
}
