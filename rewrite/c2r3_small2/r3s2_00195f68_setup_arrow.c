/* GT PSP EBOOT 0x00195f68 - set the event bit and apply the dec-arrow helper with zero flag. */
#include "c2r3_small2.h"

void r3s2_00195f68_setup_arrow(R3SmallEventObject *obj)
{
    r3_small2_setup_001fc9bc(obj);
    r3_small2_dec_arrow_00195cb4(obj, 0u);
}
