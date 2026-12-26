/* GT PSP EBOOT 0x000257E8 - morganizer_set_race_sound. */
#include "race.h"

void morganizer_set_race_sound(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue value;
    GtHValue self;

    (void)out;
    if (argc <= 0)
        return;
    gt_hvalue_from_sound_00031bd8(&value, argv);
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    organizer_set_race_sound_value_00025538((MOrganizer *)GT_LOAD_P(GtHObject, self.object), &value);
    gt_hvalue_release(&self);
    gt_hvalue_release(&value);
}
