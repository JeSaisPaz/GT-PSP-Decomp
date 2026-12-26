/* GT PSP EBOOT 0x00385dac - advance the high ring counter and subtract from total */
#include "r7_script.h"

void script_ring_add_high_00385dac(R7ScriptCounter *counter, s32 delta)
{
    u32 next;

    next = counter->high + (u32)delta;
    if (99u < next)
        next -= 100u;
    counter->high = next;
    counter->total = counter->total - delta;
}
