/* GT PSP EBOOT 0x00015170 - mcalendar_put_garage_event. */
#include "race.h"

void mcalendar_put_garage_event(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue str;
    GtHValue text;
    GtHValue cell;
    CalendarData *cal;
    u32 named;
    u64 pair;
    u32 flags = 0;
    u32 extra = 0;
    u8 tag0[4] = {0, 0, 0, 0};
    u8 tag1[4] = {0, 0, 0, 0};
    u8 tag2[4] = {0, 0, 0, 0};
    volatile u8 frame_pad[0x20];   /* shortcut: matches the original 0x70 frame so the callee's uninitialised event padding copies the same stack bytes, upgrade if the callee is rewritten */
    /* gt-stack8: frame_pad reproduces those stale stack bytes only with psp-gcc's default 8-byte frame alignment (G3 native risk, note 65). */
    frame_pad[0] = 0;
    (void)frame_pad[0];

    (void)out;
    if (argc < 3)
        return;
    adhoc_as_class_00013fcc(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MCalendar_00494d6c);
    cal = core_accessors_00013a54((MCalendar *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);

    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_string)(&str, GT_LOAD_P(GtHObject, argv[0]));
    named = calendar_day_from_text_0031ca54(&DAT_004deaa4, GT_LOAD_P(GtHObject, str.object), 0);
    gt_hstring_release_object(GT_LOAD_P(GtHObject, str.object), tag0);

    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    pair = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_long)(GT_LOAD_P(GtHObject, argv[1]));

    if (GT_LOAD_P(GtHObject, argv[2]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    flags = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_4c, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[2])->vtbl)->slot_4c)(GT_LOAD_P(GtHObject, argv[2]));

    if (argc != 3 && GT_LOAD_P(GtHObject, argv[3]) != 0)
        extra = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_4c, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[3])->vtbl)->slot_4c)(GT_LOAD_P(GtHObject, argv[3]));

    GT_STORE_P(cell.object , &DAT_00570fdc);
    if (argc > 4) {
        if (GT_LOAD_P(GtHObject, argv[4]) == 0)
            gt_hvalue_throw(s_HObject_00494d34);
        GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[4])->vtbl)->to_string)(&text, GT_LOAD_P(GtHObject, argv[4]));
        gt_string_cell_append_003815e0(&cell, &text);
        gt_hstring_release_object(GT_LOAD_P(GtHObject, text.object), tag1);
    }
    calendar_event_build_000143d4(cal, cal->today, named, 0, (u32)pair,
                                  (u32)(pair >> 32), (u8)flags, extra, &cell);
    gt_hstring_release_object(GT_LOAD_P(GtHObject, cell.object), tag2);
}
