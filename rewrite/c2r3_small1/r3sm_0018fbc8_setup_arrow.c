/* GT PSP EBOOT 0x0018fbc8 - set the event bit, then apply the helper with zero flag. */
#include "c2r3_small1.h"

void r3sm_0018fbc8_setup_arrow(R3EventObject *obj, void *object2)
{
    r3_small_setup_001fe218(obj, object2);
    r3_small_apply_0018f9d4(obj, 0u);
}
