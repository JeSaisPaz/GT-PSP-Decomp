/* GT PSP EBOOT 0x0002A98C - morganizer_get_camear_type. */
#include "race.h"

u32 morganizer_get_camear_type(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    OrganizerCamera *camera;
    u32 camera_type;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    camera = organizer_camera_0005a710(h);
    camera_type = camera_type_00113918(camera, 1);
    gt_hvalue_new_int(&result, (s32)camera_type);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
