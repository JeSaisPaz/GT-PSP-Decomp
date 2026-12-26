/* GT PSP EBOOT 0x0018fb9c - set the event bit, then apply the helper with zero flag. */
#include "c2r3_small1.h"

void r3sm_0018fb9c_setup_arrow(R3EventObject *obj)
{
    r3_small_setup_001fc9bc(obj);
    r3_small_apply_0018f9d4(obj, 0u);
}
