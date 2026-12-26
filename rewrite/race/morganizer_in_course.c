/* GT PSP EBOOT 0x0002B52C - morganizer_in_course. */
#include "race.h"

u32 morganizer_in_course(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    u8 in_course;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    in_course = organizer_in_course_0005a9b8(h);
    gt_hvalue_new_bool_00293a6c(&result, in_course);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
