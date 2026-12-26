/* GT PSP EBOOT 0x00013934 - return the localized event-name string for the kind byte at self+4. */
#include "r1_raceui.h"

extern GT_PTR32(const char) const r1_calendar_event_names_004d85fc[];

const char *mcalendar_eventname_00013934(const u8 *self)
{
    u8 kind = self[4];

    if (kind >= 4u)
        return 0;
    return GT_LOAD_P(const char, r1_calendar_event_names_004d85fc[kind]);
}
