/* GT PSP EBOOT 0x0001429C - mcalendar_put_run_license_event. */
#include "race.h"

void mcalendar_put_run_license_event(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    CalendarData *cal;
    u32 value0;
    u32 value1;
    u32 value2 = 0;
    u32 value3;

    (void)out;
    if (argc <= 3)
        return;
    adhoc_as_class_00013fcc(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MCalendar_00494d6c);
    cal = core_accessors_00013a54((MCalendar *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);

    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    value0 = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_44, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->slot_44)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    value1 = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_44, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->slot_44)(GT_LOAD_P(GtHObject, argv[1]));
    if (GT_LOAD_P(GtHObject, argv[2]) != 0)
        value2 = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_44, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[2])->vtbl)->slot_44)(GT_LOAD_P(GtHObject, argv[2]));
    if (GT_LOAD_P(GtHObject, argv[3]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    value3 = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[3])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[3]));
    calendar_event_init_license_00014264(cal, cal->today, value0, value1, value2, value3);
}
