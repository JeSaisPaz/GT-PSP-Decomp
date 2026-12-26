/* GT PSP EBOOT 0x00013a0c - increment the calendar counter and return the new value. */
#include "r1_raceui.h"

u32 mcalendar_incdate_callee(u32 *value)
{
    *value = *value + 1u;
    return *value;
}
