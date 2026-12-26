/* GT PSP EBOOT 0x00014F28 - mcalendar_put_run_course_event. */
#include "race.h"

void mcalendar_put_run_course_event(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv,
                                    s32 unused5, s32 engine_arg6)
{
    GtHValue self;
    GtHValue text;
    CalendarData *cal;
    u64 pair0;
    u64 pair1;
    u32 flags;
    u32 class_id;
    u32 extra = 0;
    u32 lap_limit;
    u32 day_code;
    u8 tag = 0;

    (void)out;
    (void)unused5;
    if (argc <= 6)
        return;
    adhoc_as_class_00013fcc(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MCalendar_00494d6c);
    cal = core_accessors_00013a54((MCalendar *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);

    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    pair0 = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_long)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    flags = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_4c, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->slot_4c)(GT_LOAD_P(GtHObject, argv[1]));
    if (GT_LOAD_P(GtHObject, argv[2]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    pair1 = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[2])->vtbl)->to_long)(GT_LOAD_P(GtHObject, argv[2]));
    if (GT_LOAD_P(GtHObject, argv[3]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[3])->vtbl)->to_string)(&text, GT_LOAD_P(GtHObject, argv[3]));
    day_code = calendar_day_from_text_0031ca54(&DAT_004dea9c, GT_LOAD_P(GtHObject, text.object), 0);
    gt_hstring_release_object(GT_LOAD_P(GtHObject, text.object), &tag);

    if (GT_LOAD_P(GtHObject, argv[4]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    class_id = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_44, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[4])->vtbl)->slot_44)(GT_LOAD_P(GtHObject, argv[4]));
    if (GT_LOAD_P(GtHObject, argv[5]) != 0)
        extra = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_44, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[5])->vtbl)->slot_44)(GT_LOAD_P(GtHObject, argv[5]));
    if (GT_LOAD_P(GtHObject, argv[6]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    lap_limit = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[6])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[6]));

    calendar_event_init_course_00014210(cal, cal->today,
                                        (u32)pair0, (u32)(pair0 >> 32),
                                        (u8)flags, (u32)engine_arg6,
                                        (u32)pair1, (u32)(pair1 >> 32),
                                        (u8)day_code, class_id, extra, lap_limit);
}
