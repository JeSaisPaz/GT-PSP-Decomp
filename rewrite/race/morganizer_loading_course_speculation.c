/* GT PSP EBOOT 0x0002731C - morganizer_loading_course_speculation. */
#include "race.h"

void morganizer_loading_course_speculation(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;
    u64 value;

    (void)out;
    if (argc <= 0)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    value = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_long)(GT_LOAD_P(GtHObject, argv[0]));
    organizer_loading_course_speculation_0005a83c(h, ctx, (u32)value, (u32)(value >> 32));
}
