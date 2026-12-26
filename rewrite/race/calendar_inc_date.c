/* GT PSP EBOOT 0x00013A0C - calendar_inc_date. */
#include "race.h"

void calendar_inc_date(CalendarData *data)
{
    data->today = data->today + 1;
}
