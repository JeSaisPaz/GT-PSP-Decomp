/* GT PSP EBOOT 0x00013960 - fetch the calendar value into the slot and return it. */
#include "r1_raceui.h"

extern u32 fn_00013924(void);

u32 fn_str_mcalendar_000_callee(u32 *slot)
{
    u32 value = fn_00013924();

    *slot = value;
    return value;
}
