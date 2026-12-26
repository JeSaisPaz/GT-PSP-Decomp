/* GT PSP EBOOT 0x0001400C - mcalendar_inc_date. */
#include "race.h"

void mcalendar_inc_date(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    CalendarData *data;

    (void)out;
    (void)argc;
    (void)argv;
    adhoc_as_class_00013fcc(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MCalendar_00494d6c);
    data = core_accessors_00013a54((MCalendar *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    calendar_inc_date(data);
}
