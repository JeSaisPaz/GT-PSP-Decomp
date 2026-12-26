/* GT PSP EBOOT 0x0002EC48 - morganizer_get_race_display_report. */
#include "race.h"

u32 morganizer_get_race_display_report(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue class_value;
    GtHValue result;
    OrganizerHandle *h;
    RaceDisplayData *display;
    RaceDisplayState *snapshot;
    const RaceDisplayState *source;
    u8 *dst;
    const u8 *src;
    s32 entry;
    s32 a;
    s32 b;
    u32 i;

    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    display = organizer_race_display_0005ae58(h);
    snapshot = (RaceDisplayState *)gt_guest_alloc_0035e344(0x26d0);
    gt_guest_memset_00332018(snapshot, 0, 0x26d0);
    source = race_display_state_0008f768(display);
    dst = (u8 *)snapshot;
    src = (const u8 *)source;
    for (i = 0; i < 0x26d0; i++)
        dst[i] = src[i];
    if (argc > 0) {
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
        if (entry != 0) {
            if (GT_LOAD_P(GtHObject, argv[1]) == 0)
                gt_hvalue_throw(s_HObject_004962b4);
            a = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
            if (GT_LOAD_P(GtHObject, argv[2]) == 0)
                gt_hvalue_throw(s_HObject_004962b4);
            b = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[2])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[2]));
            race_display_state_copy_0008ec28(snapshot, a, b);
        }
    }
    gt_hvalue_global_0001e1bc(&class_value);
    if (GT_LOAD_P(GtHObject, class_value.object) == 0)
        gt_hvalue_throw(s_STStructure_004971d4);
    st_structure_new_0024eab8(&result, GT_LOAD_P(GtHObject, class_value.object), snapshot, -1,
                              race_display_report_release_00025348, 0);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    return gt_hvalue_release(&class_value);
}
