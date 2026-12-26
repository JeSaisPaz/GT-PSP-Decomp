/* GT PSP EBOOT 0x000262D8 - morganizer_set_force_camera. */
#include "race.h"

void morganizer_set_force_camera(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;

    (void)out;
    (void)argv;
    if (argc <= 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    gt_hvalue_release(&self);
}
