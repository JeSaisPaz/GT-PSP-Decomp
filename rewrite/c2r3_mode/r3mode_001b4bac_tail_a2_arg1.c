/* GT PSP EBOOT 0x001b4bac - tail call with the third argument copied from the second. */
#include "c2r3_mode.h"
void r3mode_001b4bac_tail_a2_arg1(R3ModeObj *obj, u32 arg)
{
    fn_001b4a6c(obj, arg, arg);
    return;
}
