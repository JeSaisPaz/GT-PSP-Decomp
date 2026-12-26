/* GT PSP EBOOT 0x0018ea4c - set the event bit, then apply the helper with zero flag. */
#include "c2r3_small1.h"

void r3sm_0018ea4c_setup_apply(R3EventObject *obj)
{
    r3_small_setup_001fc9bc(obj);
    r3_small_apply_0018e8a0(obj, 0u);
}
