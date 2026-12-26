/* GT PSP EBOOT 0x001912f4 - choose the +0x118 or +0x11c locked word writer from the +0x120 handle. */
#include "c2r3_small1.h"

void r3sm_001912f4_select_locked_writer(R3BranchFieldObj *obj, u32 value2)
{
    if (obj->handle_120 == 0)
    {
        r3_small_locked_00190c00(obj, value2);
        return;
    }
    r3_small_locked_00190574(obj, value2);
    return;
}
