/* GT PSP EBOOT 0x00195f94 - set the event bit and apply the dec-arrow helper with zero flag. */
#include "c2r3_small2.h"

void r3s2_00195f94_setup_arrow(R3SmallEventObject *obj, void *object2)
{
    r3_small2_setup_001fe218(obj, object2);
    r3_small2_dec_arrow_00195cb4(obj, 0u);
}
