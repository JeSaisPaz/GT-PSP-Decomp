/* GT PSP EBOOT 0x0002FC24 - morganizer_get_race_sound. */
#include "race.h"

u32 morganizer_get_race_sound(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue *holder;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    holder = organizer_race_sound_holder_00025314((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_harray_copy_elem_00257a78(&result, holder);
    gt_hvalue_release(&self);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
