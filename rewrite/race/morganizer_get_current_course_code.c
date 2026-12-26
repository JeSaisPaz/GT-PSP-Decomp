/* GT PSP EBOOT 0x0002B5C0 - morganizer_get_current_course_code. */
#include "race.h"

void morganizer_get_current_course_code(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    u64 code;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    code = organizer_current_course_code_0005a9d8(h);
    if (code != (u64)-1) {
        code = organizer_current_course_code_0005a9d8(h);
        gt_hvalue_new_long_00259ee8(&result, gt_ptr_from_u32(0), (u32) code, (u32) (code >> 32));
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    }
}
