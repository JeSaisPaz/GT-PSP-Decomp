/* GT PSP EBOOT 0x001861d4 - call first helper, then run the state-two handler when state equals two. */
#include "c2r3_mode.h"
u32 r3mode_001861d4_when_state2(R3ModeObj *obj)
{
    (void)fn_00165b48(obj);
    if (obj->state_1e8 == 2u)
        return fn_001860cc(obj, table_004880c4);
    return 2u;
}
