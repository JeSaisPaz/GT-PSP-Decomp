/* GT PSP EBOOT 0x0018530c - tail call the state setter with state one. */
#include "c2r3_mode.h"
void r3mode_0018530c_tail_a1_one(R3StateSetterObj *obj)
{
    fn_001852ec(obj, 1u);
    return;
}
