/* GT PSP EBOOT 0x00385dd4 - advance the low ring counter and add to total */
#include "r7_script.h"

void script_ring_add_low_00385dd4(R7ScriptCounter *counter, s32 delta)
{
    u32 next;

    next = counter->low + (u32)delta;
    if (99u < next)
        next -= 100u;
    counter->low = next;
    counter->total = counter->total + delta;
}
