/* GT PSP EBOOT 0x00186188 - call first helper, then run the state-one handler when state equals one. */
#include "c2r3_mode.h"
u32 r3mode_00186188_when_state1(R3ModeObj *obj)
{
    (void)fn_001b65d4(obj);
    if (obj->state_1e8 == 1u)
        return fn_001860cc(obj, table_004880c4);
    return 1u;
}
