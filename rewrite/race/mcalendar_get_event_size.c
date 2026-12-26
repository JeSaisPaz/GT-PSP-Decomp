/* GT PSP EBOOT 0x000145F4 - mcalendar_get_event_size. */
#include "race.h"

u32 mcalendar_get_event_size(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    CalendarData *data;

    (void)argc;
    (void)argv;
    adhoc_as_class_00013fcc(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MCalendar_00494d6c);
    data = core_accessors_00013a54((MCalendar *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    gt_hvalue_new_int(&result, data->count);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
