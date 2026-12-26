/* GT PSP EBOOT 0x0002EE2C - morganizer_get_race_display_state. */
#include "race.h"

u32 morganizer_get_race_display_state(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue class_value;
    GtHValue result;
    OrganizerHandle *h;
    RaceDisplayData *display;
    RaceDisplayRecord *record;
    u8 *buffer;
    const u8 *src;
    s32 index = 0;
    u32 i;

    if (argc > 0) {
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        index = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    }
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    display = organizer_race_display_0005ae58(h);
    buffer = (u8 *)gt_guest_alloc_0035e344(0x14c);
    gt_guest_memset_00332018(buffer, 0, 0x14c);
    record = race_display_record_0008f6f8(display, index);
    src = (const u8 *)record;
    for (i = 0; i < 0x14c; i++)
        buffer[i] = src[i];
    gt_hvalue_global_0001e1f4(&class_value);
    if (GT_LOAD_P(GtHObject, class_value.object) == 0)
        gt_hvalue_throw(s_STStructure_004971d4);
    st_structure_new_0024eab8(&result, GT_LOAD_P(GtHObject, class_value.object), buffer, -1,
                              race_display_state_release_00025350, 0);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    return gt_hvalue_release(&class_value);
}
