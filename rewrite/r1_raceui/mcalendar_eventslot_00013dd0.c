/* GT PSP EBOOT 0x00013dd0 - resolve the 0x94-byte calendar event slot for a validated signed index. */
#include "r1_raceui.h"

R1RaceGarageEvent *mcalendar_eventslot_00013dd0(R1CalendarEventTable *calendar, s32 index)
{
    s32 count = (s32)calendar->header.field_10;
    u32 wrapped;

    if (index < 0 || count <= index)
        return 0;

    wrapped = (u32)index + (u32)calendar->header.field_0c;
    if (wrapped >= 100u)
        wrapped -= 100u;

    return &calendar->events[(s32) wrapped];
}
